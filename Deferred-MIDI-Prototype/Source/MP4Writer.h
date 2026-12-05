#pragma once
#include "Canvas.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <vector>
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
 juce::File target,partial;int width=0,height=0,fps=30;bool committed=false;
#if JUCE_WINDOWS
 template<class T>struct Ptr{T*p=nullptr;~Ptr(){reset();}void reset(){if(p)p->Release();p=nullptr;}T**put(){reset();return &p;}T*operator->()const{return p;}};
 struct Runtime{HRESULT com=CoInitializeEx(nullptr,COINIT_MULTITHREADED),mf=MFStartup(MF_VERSION);~Runtime(){if(SUCCEEDED(mf))MFShutdown();if(SUCCEEDED(com))CoUninitialize();}};
 std::unique_ptr<Runtime>runtime;Ptr<IMFSinkWriter>sink;DWORD videoStream=0,audioStream=0;
 static void require(HRESULT hr,const char*step){if(FAILED(hr))throw std::runtime_error((juce::String(step)+" (Windows media error 0x"+juce::String::toHexString(juce::uint32(hr))+").").toStdString());}
 static void videoType(IMFMediaType*t,int w,int h,const GUID&format,int rate){require(t->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Video),"Video type");require(t->SetGUID(MF_MT_SUBTYPE,format),"Video format");require(t->SetUINT32(MF_MT_INTERLACE_MODE,MFVideoInterlace_Progressive),"Progressive video");require(MFSetAttributeSize(t,MF_MT_FRAME_SIZE,w,h),"Video dimensions");require(MFSetAttributeRatio(t,MF_MT_FRAME_RATE,rate,1),"Video frame rate");require(MFSetAttributeRatio(t,MF_MT_PIXEL_ASPECT_RATIO,1,1),"Pixel aspect");require(t->SetUINT32(MF_MT_VIDEO_PRIMARIES,MFVideoPrimaries_BT709),"Video primaries");require(t->SetUINT32(MF_MT_YUV_MATRIX,MFVideoTransferMatrix_BT709),"Video matrix");require(t->SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE,MFNominalRange_16_235),"Video range");}
 static void audioType(IMFMediaType*t,const GUID&format){require(t->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Audio),"Audio type");require(t->SetGUID(MF_MT_SUBTYPE,format),"Audio format");require(t->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND,48000),"Audio sample rate");require(t->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS,2),"Stereo audio");require(t->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE,16),"Audio bit depth");}
 void sample(DWORD stream,const void*data,size_t size,juce::int64 timestamp,juce::int64 duration){Ptr<IMFMediaBuffer>buffer;require(MFCreateMemoryBuffer(DWORD(size),buffer.put()),"Allocate encoder buffer");BYTE*bytes=nullptr;require(buffer->Lock(&bytes,nullptr,nullptr),"Lock encoder buffer");std::memcpy(bytes,data,size);require(buffer->Unlock(),"Unlock encoder buffer");require(buffer->SetCurrentLength(DWORD(size)),"Set encoder buffer size");Ptr<IMFSample>sample;require(MFCreateSample(sample.put()),"Create encoder sample");require(sample->AddBuffer(buffer.p),"Set sample buffer");require(sample->SetSampleTime(timestamp),"Set sample time");require(sample->SetSampleDuration(duration),"Set sample duration");require(sink->WriteSample(stream,sample.p),"Encode MP4 sample");}
#else
 // Development harness only. Windows uses the native streaming encoder above.
 juce::File rawVideo,rawAudio;std::unique_ptr<juce::FileOutputStream>videoOut,audioOut;
#endif
public:
 juce::String error;
 ~Writer(){
#if JUCE_WINDOWS
 sink.reset();runtime.reset();
#else
 videoOut.reset();audioOut.reset();rawVideo.deleteFile();rawAudio.deleteFile();
#endif
 if(!committed&&partial!=juce::File())partial.deleteFile();}
 bool open(juce::File output,int w,int h,int rate=30){try{if(rate<15||rate>60)throw std::runtime_error("Choose 15–60 fps.");fps=rate;if(output.exists())throw std::runtime_error("Choose a new MP4 filename; existing files are preserved.");if(w<=0||h<=0||w%2||h%2)throw std::runtime_error("Invalid video dimensions.");target=output;width=w;height=h;partial=output.getSiblingFile(output.getFileNameWithoutExtension()+"-rendering.mp4").getNonexistentSibling();
#if JUCE_WINDOWS
 runtime=std::make_unique<Runtime>();require(runtime->com,"Initialize video export");require(runtime->mf,"Windows media components unavailable");Ptr<IMFAttributes>attributes;require(MFCreateAttributes(attributes.put(),1),"Encoder options");require(attributes->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING,TRUE),"Offline encoder");require(MFCreateSinkWriterFromURL(partial.getFullPathName().toWideCharPointer(),nullptr,attributes.p,sink.put()),"Create MP4 encoder");
 Ptr<IMFMediaType>vout,vin,aout,ain;require(MFCreateMediaType(vout.put()),"Output video type");videoType(vout.p,w,h,MFVideoFormat_H264,fps);require(vout->SetUINT32(MF_MT_AVG_BITRATE,UINT32(std::min(400000000LL,20000000LL*fps/30*std::max(1920LL*1080,1LL*w*h)/(1920LL*1080)))),"Video bitrate");require(vout->SetUINT32(MF_MT_MPEG2_PROFILE,77),"H264 profile");require(sink->AddStream(vout.p,&videoStream),"Add H264 video");require(MFCreateMediaType(vin.put()),"Input video type");videoType(vin.p,w,h,MFVideoFormat_NV12,fps);require(vin->SetUINT32(MF_MT_DEFAULT_STRIDE,w),"Video stride");require(vin->SetUINT32(MF_MT_SAMPLE_SIZE,UINT32(w*h*3/2)),"Video sample size");require(sink->SetInputMediaType(videoStream,vin.p,nullptr),"Configure H264 encoder");
 require(MFCreateMediaType(aout.put()),"Output audio type");audioType(aout.p,MFAudioFormat_AAC);require(aout->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND,24000),"AAC bitrate");require(aout->SetUINT32(MF_MT_AAC_PAYLOAD_TYPE,0),"AAC payload");require(aout->SetUINT32(MF_MT_AAC_AUDIO_PROFILE_LEVEL_INDICATION,0x29),"AAC profile");require(sink->AddStream(aout.p,&audioStream),"Add AAC soundtrack");require(MFCreateMediaType(ain.put()),"Input audio type");audioType(ain.p,MFAudioFormat_PCM);require(ain->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT,4),"PCM alignment");require(ain->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND,192000),"PCM bitrate");require(sink->SetInputMediaType(audioStream,ain.p,nullptr),"Configure AAC encoder");require(sink->BeginWriting(),"Start MP4 encoding");
#else
 rawVideo=partial.withFileExtension("nv12");rawAudio=partial.withFileExtension("pcm");videoOut=rawVideo.createOutputStream();audioOut=rawAudio.createOutputStream();if(!videoOut||!audioOut)throw std::runtime_error("Cannot open test encoder streams.");
#endif
 return true;}catch(const std::exception&e){error=e.what();return false;}}
 bool write(const juce::Image&image,const juce::AudioBuffer<float>&audio,juce::int64 frame,juce::int64 audioFrom){try{if(image.getWidth()!=width||image.getHeight()!=height)throw std::runtime_error("Encoder frame dimensions changed.");auto bytes=nv12(image);std::vector<juce::uint8>pcm(size_t(audio.getNumSamples())*4);for(int i=0;i<audio.getNumSamples();++i)for(int ch=0;ch<2;++ch){float f=audio.getSample(ch,i);if(!std::isfinite(f))f=0;auto v=juce::int16(std::lround(juce::jlimit(-1.f,1.f,f)*32767));size_t at=size_t(i)*4+ch*2;pcm[at]=juce::uint8(v&255);pcm[at+1]=juce::uint8((juce::uint16(v)>>8)&255);}
#if JUCE_WINDOWS
 auto stamp=[](juce::int64 index,juce::int64 rate){return index*10000000/rate;};auto start=stamp(frame,fps);sample(videoStream,bytes.data(),bytes.size(),start,stamp(frame+1,fps)-start);if(!pcm.empty())sample(audioStream,pcm.data(),pcm.size(),stamp(audioFrom,48000),stamp(audioFrom+audio.getNumSamples(),48000)-stamp(audioFrom,48000));
#else
 if(!videoOut->write(bytes.data(),bytes.size())||!audioOut->write(pcm.data(),pcm.size()))throw std::runtime_error("Cannot write test encoder streams.");
#endif
 return true;}catch(const std::exception&e){error=e.what();return false;}}
 bool finish(juce::Thread*thread=nullptr){try{
#if JUCE_WINDOWS
 require(sink->Finalize(),"Finish MP4");sink.reset();runtime.reset();
#else
 videoOut->flush();audioOut->flush();if(videoOut->getStatus().failed()||audioOut->getStatus().failed())throw std::runtime_error("Test encoder disk write failed.");videoOut.reset();audioOut.reset();juce::ChildProcess child;juce::StringArray args{"ffmpeg","-v","error","-nostdin","-n","-f","rawvideo","-pixel_format","nv12","-video_size",juce::String(width)+"x"+juce::String(height),"-framerate",juce::String(fps),"-i",rawVideo.getFullPathName(),"-f","s16le","-ar","48000","-ac","2","-i",rawAudio.getFullPathName(),"-c:v","libx264","-preset","fast","-crf","18","-pix_fmt","yuv420p","-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709","-c:a","aac","-b:a","192k","-movflags","+faststart",partial.getFullPathName()};if(!child.start(args,juce::ChildProcess::wantStdOut|juce::ChildProcess::wantStdErr))throw std::runtime_error("Native test backend requires FFmpeg.");juce::String log;char chunk[4096];while(child.isRunning()){if(thread&&thread->threadShouldExit()){child.kill();throw std::runtime_error("Video export cancelled.");}int n=child.readProcessOutput(chunk,sizeof(chunk));if(n>0&&log.length()<8192)log+=juce::String::fromUTF8(chunk,n);else juce::Thread::sleep(5);}if(child.getExitCode()!=0)throw std::runtime_error(("MP4 encoder failed: "+log).toStdString());
#endif
 if(thread&&thread->threadShouldExit())throw std::runtime_error("Video export cancelled.");if(target.exists())throw std::runtime_error("Output filename already exists; choose a new name.");
#if JUCE_WINDOWS
 if(!MoveFileW(partial.getFullPathName().toWideCharPointer(),target.getFullPathName().toWideCharPointer()))throw std::runtime_error("Cannot save the finished MP4.");
#else
 if(!partial.moveFileTo(target))throw std::runtime_error("Cannot save the finished MP4.");
#endif
 committed=true;return true;}catch(const std::exception&e){error=e.what();return false;}}
};
}
