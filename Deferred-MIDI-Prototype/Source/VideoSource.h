#pragma once
#include <juce_gui_extra/juce_gui_extra.h>
#if JUCE_WINDOWS
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <propvarutil.h>
#undef near
#undef far
#endif
// Worker-thread decoder. Never accessed by processBlock. Video audio is intentionally ignored.
class VideoSource {
#if JUCE_WINDOWS
 template<class T>struct Ptr{T*p=nullptr;~Ptr(){reset();}void reset(){if(p)p->Release();p=nullptr;}T**put(){reset();return &p;}T*operator->()const{return p;}operator bool()const{return p!=nullptr;}};
 struct Runtime{HRESULT com=CoInitializeEx(nullptr,COINIT_MULTITHREADED),mf=MFStartup(MF_VERSION);~Runtime(){if(SUCCEEDED(mf))MFShutdown();if(SUCCEEDED(com))CoUninitialize();}};
 Ptr<IMFSourceReader>reader;int width=0,height=0;LONG stride=0;double frameDuration=1./30;
 bool dimensions(){Ptr<IMFMediaType>type;if(FAILED(reader->GetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM,type.put())))return false;UINT32 w=0,h=0,pitch=0;MFGetAttributeSize(type.p,MF_MT_FRAME_SIZE,&w,&h);if(!w||!h||w>8192||h>8192)return false;width=int(w);height=int(h);stride=LONG(width*4);if(SUCCEEDED(type->GetUINT32(MF_MT_DEFAULT_STRIDE,&pitch)))stride=LONG(pitch);UINT32 n=0,d=0;if(SUCCEEDED(MFGetAttributeRatio(type.p,MF_MT_FRAME_RATE,&n,&d))&&n&&d)frameDuration=double(d)/n;return true;}
#else
 static juce::MemoryBlock command(const juce::StringArray&args){juce::ChildProcess child;juce::MemoryBlock bytes;if(!child.start(args,juce::ChildProcess::wantStdOut))return bytes;auto deadline=juce::Time::getMillisecondCounterHiRes()+15000;char chunk[65536];while(juce::Time::getMillisecondCounterHiRes()<deadline){int n=child.readProcessOutput(chunk,sizeof(chunk));if(n>0){bytes.append(chunk,size_t(n));if(bytes.getSize()>40*1024*1024){child.kill();return {};}}else if(!child.isRunning())break;else juce::Thread::sleep(1);}if(child.isRunning()){child.kill();return {};}if(child.getExitCode()!=0)return {};return bytes;}
#endif
 juce::String path;juce::Image cached;double stamp=-1,end=-1;bool eof=false;
public:
 void close(){
#if JUCE_WINDOWS
 reader.reset();
#endif
 cached={};path.clear();duration=0;
 }
 juce::String error;double duration=0;
 bool open(const juce::String&file){if(file==path)return error.isEmpty()&&duration>0;path=file;cached={};stamp=end=-1;eof=false;duration=0;error.clear();if(file.isEmpty())return false;if(!juce::File::isAbsolutePath(file)||!juce::File(file).existsAsFile()){error="Video missing. Use Import / relink video.";return false;}
#if JUCE_WINDOWS
 static thread_local Runtime runtime;if(FAILED(runtime.mf)){error="Windows media components unavailable.";return false;}reader.reset();Ptr<IMFAttributes>attrs;MFCreateAttributes(attrs.put(),2);attrs->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING,TRUE);HRESULT hr=MFCreateSourceReaderFromURL(file.toWideCharPointer(),attrs.p,reader.put());if(SUCCEEDED(hr)){reader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS,FALSE);reader->SetStreamSelection(MF_SOURCE_READER_FIRST_VIDEO_STREAM,TRUE);Ptr<IMFMediaType>type;MFCreateMediaType(type.put());type->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Video);type->SetGUID(MF_MT_SUBTYPE,MFVideoFormat_RGB32);hr=reader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM,nullptr,type.p);}if(FAILED(hr)||!dimensions()){error="Unsupported video. Try an H.264 MP4.";reader.reset();return false;}PROPVARIANT value;PropVariantInit(&value);if(SUCCEEDED(reader->GetPresentationAttribute(MF_SOURCE_READER_MEDIASOURCE,MF_PD_DURATION,&value))&&value.vt==VT_UI8)duration=value.uhVal.QuadPart/10000000.;PropVariantClear(&value);
#else
 auto bytes=command({"ffprobe","-v","error","-show_entries","format=duration","-of","default=noprint_wrappers=1:nokey=1",file});duration=juce::String::fromUTF8(static_cast<const char*>(bytes.getData()),int(bytes.getSize())).getDoubleValue();
#endif
 if(!std::isfinite(duration)||duration<=0){error="Cannot read video duration / codec.";duration=0;return false;}return true;}
 juce::Image frame(double seconds,int maxSide=1920){if(duration<=0)return {};seconds=juce::jlimit(0.,std::max(0.,duration-.001),seconds);if(cached.isValid()&&seconds>=stamp&&seconds<end)return cached;
#if JUCE_WINDOWS
 if(!reader)return {};if(seconds<stamp||seconds>std::max(0.,end)+2||eof){PROPVARIANT pos;PropVariantInit(&pos);pos.vt=VT_I8;pos.hVal.QuadPart=LONGLONG(seconds*10000000);if(FAILED(reader->SetCurrentPosition(GUID_NULL,pos))){error="Video seek failed.";return cached;}eof=false;}
 for(int attempts=0;attempts<600;++attempts){DWORD flags=0;LONGLONG time=0;Ptr<IMFSample>sample;HRESULT hr=reader->ReadSample(MF_SOURCE_READER_FIRST_VIDEO_STREAM,0,nullptr,&flags,&time,sample.put());if(FAILED(hr)){error="Video decoding failed.";break;}if(flags&MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED)if(!dimensions()){error="Unsupported video dimensions.";break;}if(flags&MF_SOURCE_READERF_ENDOFSTREAM){eof=true;break;}if(!sample)continue;LONGLONG length=0;sample->GetSampleDuration(&length);double nextStamp=time/10000000.,nextEnd=nextStamp+(length>0?length/10000000.:frameDuration);if(nextEnd<=seconds&&attempts<599)continue;Ptr<IMFMediaBuffer>buffer;if(FAILED(sample->ConvertToContiguousBuffer(buffer.put())))break;Ptr<IMF2DBuffer>two;buffer->QueryInterface(IID_IMF2DBuffer,reinterpret_cast<void**>(two.put()));BYTE*data=nullptr;LONG pitch=stride;bool locked2=two&&SUCCEEDED(two->Lock2D(&data,&pitch));DWORD size=0;if(!locked2){if(FAILED(buffer->Lock(&data,nullptr,&size)))break;if(size<size_t(std::abs(pitch))*height){buffer->Unlock();error="Invalid decoded video buffer.";break;}if(pitch<0)data+=size_t(height-1)*size_t(-pitch);}juce::Image image(juce::Image::RGB,width,height,false);{juce::Image::BitmapData pixels(image,juce::Image::BitmapData::writeOnly);for(int y=0;y<height;++y){const BYTE*row=data+std::ptrdiff_t(y)*pitch;for(int x=0;x<width;++x)pixels.setPixelColour(x,y,juce::Colour(row[x*4+2],row[x*4+1],row[x*4]));}}if(locked2)two->Unlock2D();else buffer->Unlock();float scale=std::min(1.f,float(maxSide)/std::max(width,height));cached=scale<1?image.rescaled(std::max(1,int(width*scale)),std::max(1,int(height*scale)),juce::Graphics::highResamplingQuality):image;stamp=nextStamp;end=nextEnd;error.clear();break;}
#else
 int side=juce::jlimit(64,3840,maxSide);auto bytes=command({"ffmpeg","-v","error","-ss",juce::String(seconds,6),"-i",path,"-frames:v","1","-vf","scale="+juce::String(side)+":"+juce::String(side)+":force_original_aspect_ratio=decrease","-f","image2pipe","-vcodec","png","-threads","1","pipe:1"});auto image=juce::ImageFileFormat::loadFrom(bytes.getData(),bytes.getSize());if(image.isValid()){cached=image;stamp=seconds;end=seconds+1./120;error.clear();}else error="Video decoding failed (native test backend requires FFmpeg).";
#endif
 return cached;}
};
