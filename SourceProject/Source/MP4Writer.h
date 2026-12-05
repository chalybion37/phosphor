#pragma once
#include "Canvas.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <vector>
#include "FFmpegStream.h"
#include "BuiltinVideo.h"
#include <stdexcept>
#if JUCE_WINDOWS
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#endif
namespace videoexport {
inline canvas::Dimensions fullHD(bool portrait){return portrait?canvas::Dimensions{1080,1920}:canvas::Dimensions{1920,1080};}
// Explicit, top-down BT.709 limited-range NV12 avoids RGB stride/orientation ambiguity.
inline std::vector<juce::uint8> nv12(const juce::Image&image){int w=image.getWidth(),h=image.getHeight();if(w%2||h%2)throw std::runtime_error("Video dimensions must be even.");std::vector<juce::uint8>bytes(size_t(w)*h*3/2);juce::Image::BitmapData data(image,juce::Image::BitmapData::readOnly);auto byte=[](float x){return juce::uint8(juce::jlimit(0,255,int(std::lround(x))));};for(int y=0;y<h;y+=2)for(int x=0;x<w;x+=2){float red=0,green=0,blue=0;for(int yy=0;yy<2;++yy)for(int xx=0;xx<2;++xx){auto c=data.getPixelColour(x+xx,y+yy);float r=c.getRed(),g=c.getGreen(),b=c.getBlue();bytes[size_t(y+yy)*w+x+xx]=byte(16+.182586f*r+.614231f*g+.062007f*b);red+=r*.25f;green+=g*.25f;blue+=b*.25f;}size_t uv=size_t(w)*h+size_t(y/2)*w+x;bytes[uv]=byte(128-.100644f*red-.338572f*green+.439216f*blue);bytes[uv+1]=byte(128+.439216f*red-.398942f*green-.040274f*blue);}return bytes;}
class Writer {
 juce::File target,partial;int width=0,height=0,fps=30;bool committed=false;std::unique_ptr<FFmpegStream>external;std::unique_ptr<BuiltinVideo>builtin;bool writingStarted=false;
#if JUCE_WINDOWS
 template<class T>struct Ptr{T*p=nullptr;~Ptr(){reset();}void reset(){if(p)p->Release();p=nullptr;}T**put(){reset();return &p;}T*operator->()const{return p;}};
 struct Runtime{HRESULT com=CoInitializeEx(nullptr,COINIT_MULTITHREADED),mf=MFStartup(MF_VERSION);~Runtime(){if(SUCCEEDED(mf))MFShutdown();if(SUCCEEDED(com))CoUninitialize();}};
 std::unique_ptr<Runtime>runtime;Ptr<IMFSinkWriter>sink;DWORD videoStream=0,audioStream=0;
 static void require(HRESULT hr,const char*step){if(FAILED(hr))throw std::runtime_error((juce::String(step)+" (Windows media error 0x"+juce::String::toHexString(juce::uint32(hr))+").").toStdString());}
 static void videoType(IMFMediaType*t,int w,int h,const GUID&format,int rate){require(t->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Video),"Video type");require(t->SetGUID(MF_MT_SUBTYPE,format),"Video format");require(t->SetUINT32(MF_MT_INTERLACE_MODE,MFVideoInterlace_Progressive),"Progressive video");require(MFSetAttributeSize(t,MF_MT_FRAME_SIZE,w,h),"Video dimensions");require(MFSetAttributeRatio(t,MF_MT_FRAME_RATE,rate,1),"Video frame rate");require(MFSetAttributeRatio(t,MF_MT_PIXEL_ASPECT_RATIO,1,1),"Pixel aspect");require(t->SetUINT32(MF_MT_VIDEO_PRIMARIES,MFVideoPrimaries_BT709),"Video primaries");require(t->SetUINT32(MF_MT_YUV_MATRIX,MFVideoTransferMatrix_BT709),"Video matrix");require(t->SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE,MFNominalRange_16_235),"Video range");}
 static void audioType(IMFMediaType*t,const GUID&format){require(t->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Audio),"Audio type");require(t->SetGUID(MF_MT_SUBTYPE,format),"Audio format");require(t->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND,48000),"Audio sample rate");require(t->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS,2),"Stereo audio");require(t->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE,16),"Audio bit depth");}
 void sample(DWORD stream,const void*data,size_t size,juce::int64 timestamp,juce::int64 duration,bool key=false){Ptr<IMFMediaBuffer>buffer;require(MFCreateMemoryBuffer(DWORD(size),buffer.put()),"Allocate encoder buffer");BYTE*bytes=nullptr;require(buffer->Lock(&bytes,nullptr,nullptr),"Lock encoder buffer");std::memcpy(bytes,data,size);require(buffer->Unlock(),"Unlock encoder buffer");require(buffer->SetCurrentLength(DWORD(size)),"Set encoder buffer size");Ptr<IMFSample>sample;require(MFCreateSample(sample.put()),"Create encoder sample");require(sample->AddBuffer(buffer.p),"Set sample buffer");require(sample->SetSampleTime(timestamp),"Set sample time");require(sample->SetSampleDuration(duration),"Set sample duration");if(key)require(sample->SetUINT32(MFSampleExtension_CleanPoint,TRUE),"Keyframe flag");require(sink->WriteSample(stream,sample.p),"Encode MP4 sample");}

 void configureNative(const std::vector<juce::uint8>&headers={}){
 Ptr<IMFAttributes>attributes;require(MFCreateAttributes(attributes.put(),3),"Encoder options");require(attributes->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING,TRUE),"Offline encoder");require(attributes->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS,TRUE),"Native hardware encoders");require(MFCreateSinkWriterFromURL(partial.getFullPathName().toWideCharPointer(),nullptr,attributes.p,sink.put()),"Create MP4 writer");
 Ptr<IMFMediaType>vout,vin,aout,ain;require(MFCreateMediaType(vout.put()),"Output video type");videoType(vout.p,width,height,MFVideoFormat_H264,fps);require(vout->SetUINT32(MF_MT_AVG_BITRATE,UINT32(std::min(400000000LL,20000000LL*fps/30*std::max(1920LL*1080,1LL*width*height)/(1920LL*1080)))),"Video bitrate");require(vout->SetUINT32(MF_MT_MPEG2_PROFILE,builtin?66:100),"H264 profile");
 if(builtin){if(headers.empty())throw std::runtime_error("Built-in H264 sequence header is missing.");require(vout->SetBlob(MF_MT_MPEG_SEQUENCE_HEADER,headers.data(),UINT32(headers.size())),"Built-in H264 sequence header");}
 require(sink->AddStream(vout.p,&videoStream),"Add H264 video");
 if(builtin){require(sink->SetInputMediaType(videoStream,vout.p,nullptr),"Configure compressed H264 MP4 stream");}else{require(MFCreateMediaType(vin.put()),"Input video type");videoType(vin.p,width,height,MFVideoFormat_NV12,fps);require(vin->SetUINT32(MF_MT_DEFAULT_STRIDE,width),"Video stride");require(vin->SetUINT32(MF_MT_SAMPLE_SIZE,UINT32(width*height*3/2)),"Video sample size");require(sink->SetInputMediaType(videoStream,vin.p,nullptr),"Configure native H264 encoder");}
 require(MFCreateMediaType(aout.put()),"Output audio type");audioType(aout.p,MFAudioFormat_AAC);require(aout->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND,24000),"AAC bitrate");require(aout->SetUINT32(MF_MT_AAC_PAYLOAD_TYPE,0),"AAC payload");require(aout->SetUINT32(MF_MT_AAC_AUDIO_PROFILE_LEVEL_INDICATION,0x29),"AAC profile");require(sink->AddStream(aout.p,&audioStream),"Add AAC soundtrack");require(MFCreateMediaType(ain.put()),"Input audio type");audioType(ain.p,MFAudioFormat_PCM);require(ain->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT,4),"PCM alignment");require(ain->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND,192000),"PCM bitrate");require(sink->SetInputMediaType(audioStream,ain.p,nullptr),"Configure AAC encoder");require(sink->BeginWriting(),"Start MP4 writing");writingStarted=true;
 }

#endif
public:
 bool usesBuiltinVideo()const{return bool(builtin);}
 juce::String error;
 ~Writer(){
#if JUCE_WINDOWS
 sink.reset();runtime.reset();

#endif
 external.reset();if(!committed&&partial!=juce::File())partial.deleteFile();}
 bool open(juce::File output,int w,int h,int rate=30,juce::File executable={},juce::Thread*thread=nullptr){try{if(rate<15||rate>60)throw std::runtime_error("Choose 15–60 fps.");fps=rate;if(output.exists())throw std::runtime_error("Choose a new MP4 filename; existing files are preserved.");if(w<=0||h<=0||w%2||h%2)throw std::runtime_error("Invalid video dimensions.");target=output;width=w;height=h;partial=output.getSiblingFile(output.getFileNameWithoutExtension()+"-rendering.mp4").getNonexistentSibling();
if(executable!=juce::File()){external=std::make_unique<FFmpegStream>();external->open(partial,w,h,rate,executable,thread);return true;}
 bool large=std::max(w,h)>4096||int64_t(w)*h>4096LL*2304;
#if JUCE_WINDOWS
 runtime=std::make_unique<Runtime>();if(runtime->com!=RPC_E_CHANGED_MODE)require(runtime->com,"Initialize video export");require(runtime->mf,"Windows media components unavailable");
 if(!large){try{configureNative();return true;}catch(const std::exception&){sink.reset();partial.deleteFile();}}
 builtin=std::make_unique<BuiltinVideo>();builtin->open(w,h,rate);
#else
 // Native validation harness: encode large frames in-process, then only mux with FFmpeg.
 if(large){builtin=std::make_unique<BuiltinVideo>();builtin->open(w,h,rate);}
 external=std::make_unique<FFmpegStream>();external->open(partial,w,h,rate,{},thread,bool(builtin));
#endif

 return true;}catch(const std::exception&e){error=e.what();return false;}}
 bool write(const juce::Image&image,const juce::AudioBuffer<float>&audio,juce::int64 frame,juce::int64 audioFrom){try{if(image.getWidth()!=width||image.getHeight()!=height)throw std::runtime_error("Encoder frame dimensions changed.");auto bytes=nv12(image);std::vector<juce::uint8>pcm(size_t(audio.getNumSamples())*4);for(int i=0;i<audio.getNumSamples();++i)for(int ch=0;ch<2;++ch){float f=audio.getSample(ch,i);if(!std::isfinite(f))f=0;auto v=juce::int16(std::lround(juce::jlimit(-1.f,1.f,f)*32767));size_t at=size_t(i)*4+ch*2;pcm[at]=juce::uint8(v&255);pcm[at+1]=juce::uint8((juce::uint16(v)>>8)&255);}
if(builtin)bytes=builtin->encode(bytes);
if(external){external->write(bytes,pcm);return true;}
#if JUCE_WINDOWS
 if(builtin&&!writingStarted)configureNative(BuiltinVideo::headers(bytes));
 auto stamp=[](juce::int64 index,juce::int64 rate){return index*10000000/rate;};auto start=stamp(frame,fps);sample(videoStream,bytes.data(),bytes.size(),start,stamp(frame+1,fps)-start,builtin&&BuiltinVideo::keyFrame(bytes));if(!pcm.empty())sample(audioStream,pcm.data(),pcm.size(),stamp(audioFrom,48000),stamp(audioFrom+audio.getNumSamples(),48000)-stamp(audioFrom,48000));
#endif
 return true;}catch(const std::exception&e){error=e.what();return false;}}
 bool finish(juce::Thread*thread=nullptr){try{
 if(external){external->finish(partial,thread);}else {
#if JUCE_WINDOWS
 if(!writingStarted)throw std::runtime_error("No video frames were written.");require(sink->Finalize(),"Finish MP4");sink.reset();runtime.reset();
#endif
 }
 if(thread&&thread->threadShouldExit())throw std::runtime_error("Video export cancelled.");if(target.exists())throw std::runtime_error("Output filename already exists; choose a new name.");
#if JUCE_WINDOWS
 if(!MoveFileW(partial.getFullPathName().toWideCharPointer(),target.getFullPathName().toWideCharPointer()))throw std::runtime_error("Cannot save the finished MP4.");
#else
 if(!partial.moveFileTo(target))throw std::runtime_error("Cannot save the finished MP4.");
#endif
 committed=true;return true;}catch(const std::exception&e){error=e.what();return false;}}
};
}
