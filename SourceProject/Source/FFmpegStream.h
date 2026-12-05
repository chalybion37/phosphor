#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <stdexcept>
#if !JUCE_WINDOWS
#include <spawn.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
extern char** environ;
#endif
namespace videoexport {
// A private stdin stream: no shell, no raw-frame file and no inherited host input.
class EncoderPipe {
#if JUCE_WINDOWS
 HANDLE input=nullptr,process=nullptr;
 static void close(HANDLE&h){if(h&&h!=INVALID_HANDLE_VALUE)CloseHandle(h);h=nullptr;}
 static juce::String quote(const juce::String&s){juce::String out="\"";int slashes=0;for(auto c:s){if(c=='\\'){++slashes;continue;}if(c=='\"')out+=juce::String::repeatedString("\\",slashes*2+1);else out+=juce::String::repeatedString("\\",slashes);slashes=0;out+=juce::String::charToString(c);}return out+juce::String::repeatedString("\\",slashes*2)+"\"";}
#else
 int input=-1;pid_t process=-1;
#endif
public:
 ~EncoderPipe(){abort();}
 void start(const juce::StringArray&args,const juce::File&log){
#if JUCE_WINDOWS
 SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};HANDLE read=nullptr,err=nullptr; if(!CreatePipe(&read,&input,&sa,65536))throw std::runtime_error("Cannot create FFmpeg input pipe.");SetHandleInformation(input,HANDLE_FLAG_INHERIT,0);
 err=CreateFileW(log.getFullPathName().toWideCharPointer(),GENERIC_WRITE,FILE_SHARE_READ,&sa,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);if(err==INVALID_HANDLE_VALUE){close(read);throw std::runtime_error("Cannot create FFmpeg diagnostic log.");}
 SIZE_T bytes=0;InitializeProcThreadAttributeList(nullptr,1,0,&bytes);std::vector<unsigned char>storage(bytes);auto*attrs=reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(storage.data());if(!InitializeProcThreadAttributeList(attrs,1,0,&bytes)){close(read);close(err);throw std::runtime_error("Cannot initialize encoder process.");}
 HANDLE handles[]={read,err};bool valid=UpdateProcThreadAttribute(attrs,0,PROC_THREAD_ATTRIBUTE_HANDLE_LIST,handles,sizeof(handles),nullptr,nullptr)!=0;
 STARTUPINFOEXW si{};si.StartupInfo.cb=sizeof(si);si.StartupInfo.dwFlags=STARTF_USESTDHANDLES;si.StartupInfo.hStdInput=read;si.StartupInfo.hStdOutput=err;si.StartupInfo.hStdError=err;si.lpAttributeList=attrs;PROCESS_INFORMATION pi{};juce::String command;for(auto&a:args){if(command.isNotEmpty())command+=" ";command+=quote(a);}auto wide=command.toWideCharPointer();std::vector<wchar_t>buffer(wide,wide+wcslen(wide)+1);
 bool ok=valid&&CreateProcessW(nullptr,buffer.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW|EXTENDED_STARTUPINFO_PRESENT,nullptr,nullptr,&si.StartupInfo,&pi);DeleteProcThreadAttributeList(attrs);close(read);close(err);if(!ok)throw std::runtime_error("Cannot start FFmpeg. Choose an ffmpeg.exe executable in Export MP4.");process=pi.hProcess;CloseHandle(pi.hThread);
#else
 int sockets[2];if(socketpair(AF_UNIX,SOCK_STREAM,0,sockets))throw std::runtime_error("Cannot create FFmpeg input stream.");fcntl(sockets[0],F_SETFD,FD_CLOEXEC);fcntl(sockets[1],F_SETFD,FD_CLOEXEC);int fd=::open(log.getFullPathName().toRawUTF8(),O_CREAT|O_EXCL|O_WRONLY,0600);if(fd<0){::close(sockets[0]);::close(sockets[1]);throw std::runtime_error("Cannot create FFmpeg diagnostic log.");}
 posix_spawn_file_actions_t actions;posix_spawn_file_actions_init(&actions);posix_spawn_file_actions_adddup2(&actions,sockets[1],0);posix_spawn_file_actions_adddup2(&actions,fd,1);posix_spawn_file_actions_adddup2(&actions,fd,2);posix_spawn_file_actions_addclose(&actions,sockets[0]);posix_spawn_file_actions_addclose(&actions,sockets[1]);posix_spawn_file_actions_addclose(&actions,fd);std::vector<std::string>strings;for(auto&a:args)strings.push_back(a.toStdString());std::vector<char*>argv;for(auto&a:strings)argv.push_back(a.data());argv.push_back(nullptr);int result=posix_spawnp(&process,argv[0],&actions,nullptr,argv.data(),environ);posix_spawn_file_actions_destroy(&actions);::close(fd);::close(sockets[1]);if(result){::close(sockets[0]);process=-1;throw std::runtime_error("Cannot start FFmpeg. Choose its executable in Export MP4.");}input=sockets[0];
#endif
 }
 void write(const void*bytes,size_t count,juce::Thread*thread){auto*p=static_cast<const unsigned char*>(bytes);while(count){if(thread&&thread->threadShouldExit())throw std::runtime_error("Video export cancelled.");size_t chunk=std::min(count,size_t(65536));
#if JUCE_WINDOWS
 DWORD written=0;if(!WriteFile(input,p,DWORD(chunk),&written,nullptr)||written==0)throw std::runtime_error("FFmpeg stopped accepting video frames.");
#else
 auto written=send(input,p,chunk,MSG_NOSIGNAL);if(written<0&&errno==EINTR)continue;if(written<=0)throw std::runtime_error("FFmpeg stopped accepting video frames.");
#endif
 p+=written;count-=size_t(written);}}
 int finish(juce::Thread*thread){
#if JUCE_WINDOWS
 close(input);while(WaitForSingleObject(process,20)==WAIT_TIMEOUT){if(thread&&thread->threadShouldExit()){abort();throw std::runtime_error("Video export cancelled.");}}DWORD code=1;GetExitCodeProcess(process,&code);close(process);return int(code);
#else
 if(input>=0){::close(input);input=-1;}int status=0;while(waitpid(process,&status,WNOHANG)==0){if(thread&&thread->threadShouldExit()){abort();throw std::runtime_error("Video export cancelled.");}juce::Thread::sleep(20);}process=-1;return WIFEXITED(status)?WEXITSTATUS(status):1;
#endif
 }
 void abort(){
#if JUCE_WINDOWS
 close(input);if(process){TerminateProcess(process,1);WaitForSingleObject(process,5000);close(process);}
#else
 if(input>=0){::close(input);input=-1;}if(process>0){kill(process,SIGKILL);int status;while(waitpid(process,&status,0)<0&&errno==EINTR){}process=-1;}
#endif
 }
};
class FFmpegStream {
 EncoderPipe pipe;juce::File folder,video,audio,log;std::unique_ptr<juce::FileOutputStream>pcm;juce::String executable;juce::Thread*owner=nullptr;
 static juce::String run(const juce::StringArray&args,juce::Thread*thread){juce::ChildProcess child;if(!child.start(args,juce::ChildProcess::wantStdOut|juce::ChildProcess::wantStdErr))throw std::runtime_error("Cannot start FFmpeg. Select its executable in Export MP4.");juce::String text;char chunk[2048];while(child.isRunning()){if(thread&&thread->threadShouldExit()){child.kill();throw std::runtime_error("Video export cancelled.");}int n=child.readProcessOutput(chunk,sizeof(chunk));if(n>0&&text.length()<16000)text+=juce::String::fromUTF8(chunk,n);else juce::Thread::sleep(5);}int n=0;while((n=child.readProcessOutput(chunk,sizeof(chunk)))>0)if(text.length()<16000)text+=juce::String::fromUTF8(chunk,n);if(child.getExitCode()!=0)throw std::runtime_error(("FFmpeg failed: "+text.substring(0,4000)).toStdString());return text;}
public:
 ~FFmpegStream(){pipe.abort();pcm.reset();if(folder!=juce::File())folder.deleteRecursively();}
 void open(juce::File dest,int w,int h,int fps,juce::File encoder,juce::Thread*thread,bool copyVideo=false){owner=thread;executable=encoder.existsAsFile()?encoder.getFullPathName():juce::String("ffmpeg");auto encoders=run({executable,"-hide_banner","-encoders"},owner);if(!copyVideo&&!encoders.contains("libx264"))throw std::runtime_error("Choose an FFmpeg build containing the libx264 encoder for 8K MP4.");folder=dest.getSiblingFile(".phosphor-encode-"+juce::Uuid().toString());if(!folder.createDirectory())throw std::runtime_error("Cannot create encoder working folder.");video=folder.getChildFile("video.mp4");audio=folder.getChildFile("audio.pcm");log=folder.getChildFile("encoder.log");pcm=audio.createOutputStream();if(!pcm||pcm->getStatus().failed())throw std::runtime_error("Cannot write soundtrack working file.");juce::StringArray args{executable,"-hide_banner","-loglevel","error","-nostdin","-n","-f",copyVideo?"h264":"rawvideo"};if(!copyVideo)args.addArray({"-pixel_format","nv12","-video_size",juce::String(w)+"x"+juce::String(h)});args.addArray({"-framerate",juce::String(fps),"-i","pipe:0","-an","-c:v",copyVideo?"copy":"libx264"});if(!copyVideo)args.addArray({"-preset","veryfast","-crf","18","-threads","4","-pix_fmt","yuv420p","-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709"});args.add(video.getFullPathName());pipe.start(args,log);}
 void write(const std::vector<juce::uint8>&frame,const std::vector<juce::uint8>&samples){try{pipe.write(frame.data(),frame.size(),owner);}catch(const std::exception&e){throw std::runtime_error((juce::String(e.what())+" "+log.loadFileAsString().substring(0,3000)).toStdString());}if(!pcm->write(samples.data(),samples.size()))throw std::runtime_error("Soundtrack disk write failed.");}
 void finish(juce::File output,juce::Thread*thread){pcm->flush();if(pcm->getStatus().failed())throw std::runtime_error("Soundtrack disk write failed.");pcm.reset();if(pipe.finish(thread)!=0)throw std::runtime_error(("FFmpeg encode failed: "+log.loadFileAsString().substring(0,4000)).toStdString());run({executable,"-hide_banner","-loglevel","error","-nostdin","-n","-i",video.getFullPathName(),"-f","s16le","-ar","48000","-ac","2","-i",audio.getFullPathName(),"-map","0:v:0","-map","1:a:0","-c:v","copy","-c:a","aac","-b:a","192k","-movflags","+faststart",output.getFullPathName()},thread);}
};
}
