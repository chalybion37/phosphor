#pragma once
// Development backend: private offscreen GL context; no host/shared GL state.
#include <SDL_opengl.h>
#include <SDL_opengl_glext.h>
#include <algorithm>
#include <cstring>
#include <string>
#include <thread>
#include <vector>
#include <mutex>
#include <unordered_map>
#include <cstdint>
#include "WinGpuWindow.h"
#if defined(_WIN32)
#include <windows.h>
#else
#include <dlfcn.h>
#endif
namespace gpudevice {
#ifndef _WIN32
inline std::mutex eglLifetimeLock;inline std::unordered_map<void*,unsigned>eglReferences;
#endif
class Device {
 void*display=nullptr,*context=nullptr,*surface=nullptr,*library=nullptr;
 std::thread::id owner;
#ifdef _WIN32
 HWND window=nullptr;HDC dc=nullptr;
#else
 void*glLibrary=nullptr;bool displayCounted=false;
 using GetProc=void*(*)(const char*);GetProc getProc=nullptr;
#endif
 void*resolve(const char*name){
#ifdef _WIN32
  using GetProc=PROC(WINAPI*)(LPCSTR);auto get=reinterpret_cast<GetProc>(GetProcAddress(HMODULE(library),"wglGetProcAddress"));auto p=get?get(name):nullptr;
  auto n=reinterpret_cast<intptr_t>(p);if(n==0||n==1||n==2||n==3||n==-1)p=GetProcAddress(HMODULE(library),name);return reinterpret_cast<void*>(p);
#else
  auto p=getProc?getProc(name):nullptr;return p?p:(glLibrary?dlsym(glLibrary,name):nullptr);
#endif
 }
 bool fail(const std::string&message){error=message;close();return false;}
public:
 void*optionalEntry(const char*name){return resolve(name);}
 std::string error,renderer;bool ready=false;
#define GPU_PROC(ret,name,...) using name##Fn=ret(APIENTRY*)(__VA_ARGS__);name##Fn name=nullptr;
 GPU_PROC(const GLubyte*,glGetString,GLenum)
 GPU_PROC(void,glGetIntegerv,GLenum,GLint*)
 GPU_PROC(GLenum,glGetError,void)
 GPU_PROC(void,glDrawBuffers,GLsizei,const GLenum*)
 GPU_PROC(void,glDrawArraysInstanced,GLenum,GLint,GLsizei,GLsizei)
 GPU_PROC(void,glVertexAttribDivisor,GLuint,GLuint)
 GPU_PROC(void,glViewport,GLint,GLint,GLsizei,GLsizei)
 GPU_PROC(void,glDisable,GLenum)
 GPU_PROC(void,glEnable,GLenum)
 GPU_PROC(void,glBlendFunc,GLenum,GLenum)
 GPU_PROC(void,glBlendFuncSeparate,GLenum,GLenum,GLenum,GLenum)
 GPU_PROC(void,glClearColor,GLfloat,GLfloat,GLfloat,GLfloat)
 GPU_PROC(void,glClear,GLbitfield)
 GPU_PROC(void,glGenTextures,GLsizei,GLuint*)
 GPU_PROC(void,glDeleteTextures,GLsizei,const GLuint*)
 GPU_PROC(void,glBindTexture,GLenum,GLuint)
 GPU_PROC(void,glActiveTexture,GLenum)
 GPU_PROC(void,glTexParameteri,GLenum,GLenum,GLint)
 GPU_PROC(void,glTexImage2D,GLenum,GLint,GLint,GLsizei,GLsizei,GLint,GLenum,GLenum,const void*)
 GPU_PROC(void,glTexSubImage2D,GLenum,GLint,GLint,GLint,GLsizei,GLsizei,GLenum,GLenum,const void*)
 GPU_PROC(void,glPixelStorei,GLenum,GLint)
 GPU_PROC(void,glReadPixels,GLint,GLint,GLsizei,GLsizei,GLenum,GLenum,void*)
 GPU_PROC(void,glGenFramebuffers,GLsizei,GLuint*)
 GPU_PROC(void,glDeleteFramebuffers,GLsizei,const GLuint*)
 GPU_PROC(void,glBindFramebuffer,GLenum,GLuint)
 GPU_PROC(void,glFramebufferTexture2D,GLenum,GLenum,GLenum,GLuint,GLint)
 GPU_PROC(GLenum,glCheckFramebufferStatus,GLenum)
 GPU_PROC(GLuint,glCreateShader,GLenum)
 GPU_PROC(void,glShaderSource,GLuint,GLsizei,const GLchar*const*,const GLint*)
 GPU_PROC(void,glCompileShader,GLuint)
 GPU_PROC(void,glGetShaderiv,GLuint,GLenum,GLint*)
 GPU_PROC(void,glGetShaderInfoLog,GLuint,GLsizei,GLsizei*,GLchar*)
 GPU_PROC(void,glDeleteShader,GLuint)
 GPU_PROC(GLuint,glCreateProgram,void)
 GPU_PROC(void,glAttachShader,GLuint,GLuint)
 GPU_PROC(void,glBindAttribLocation,GLuint,GLuint,const GLchar*)
 GPU_PROC(void,glLinkProgram,GLuint)
 GPU_PROC(void,glGetProgramiv,GLuint,GLenum,GLint*)
 GPU_PROC(void,glGetProgramInfoLog,GLuint,GLsizei,GLsizei*,GLchar*)
 GPU_PROC(void,glUseProgram,GLuint)
 GPU_PROC(void,glDeleteProgram,GLuint)
 GPU_PROC(GLint,glGetUniformLocation,GLuint,const GLchar*)
 GPU_PROC(void,glUniform1i,GLint,GLint)
 GPU_PROC(void,glUniform1f,GLint,GLfloat)
 GPU_PROC(void,glUniform2f,GLint,GLfloat,GLfloat)
 GPU_PROC(void,glUniform3f,GLint,GLfloat,GLfloat,GLfloat)
 GPU_PROC(void,glUniform4f,GLint,GLfloat,GLfloat,GLfloat,GLfloat)
 GPU_PROC(void,glGenBuffers,GLsizei,GLuint*)
 GPU_PROC(void,glDeleteBuffers,GLsizei,const GLuint*)
 GPU_PROC(void,glBindBuffer,GLenum,GLuint)
 GPU_PROC(void,glBufferData,GLenum,GLsizeiptr,const void*,GLenum)
 GPU_PROC(void,glEnableVertexAttribArray,GLuint)
 GPU_PROC(void,glDisableVertexAttribArray,GLuint)
 GPU_PROC(void,glVertexAttribPointer,GLuint,GLint,GLenum,GLboolean,GLsizei,const void*)
 GPU_PROC(void,glDrawArrays,GLenum,GLint,GLsizei)
 GPU_PROC(void,glFinish,void)
#undef GPU_PROC
 Device()=default;Device(const Device&)=delete;Device&operator=(const Device&)=delete;
 ~Device(){close();}
 bool initialise(){
  if(ready)return owner==std::this_thread::get_id();owner=std::this_thread::get_id();error.clear();
#ifdef _WIN32
  library=LoadLibraryW(L"opengl32.dll");if(!library)return fail("OpenGL runtime unavailable");
  const wchar_t*klass=L"PhosphorPrivateRenderContext";WNDCLASSW wc{};wc.style=CS_OWNDC;wc.lpfnWndProc=DefWindowProcW;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=klass;
  if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return fail("Offscreen context class failed");
  window=CreateWindowExW(0,klass,L"",WS_POPUP,0,0,1,1,nullptr,nullptr,wc.hInstance,nullptr);if(!window)return fail("Offscreen context window failed");dc=GetDC(window);if(!dc)return fail("Offscreen device context failed");
  if(!wingpuwindow::prepare(dc))return fail("OpenGL pixel format failed");
  using Create=HGLRC(WINAPI*)(HDC);using Current=BOOL(WINAPI*)(HDC,HGLRC);auto create=reinterpret_cast<Create>(GetProcAddress(HMODULE(library),"wglCreateContext"));auto current=reinterpret_cast<Current>(GetProcAddress(HMODULE(library),"wglMakeCurrent"));context=create?create(dc):nullptr;if(!context||!current||!current(dc,HGLRC(context)))return fail("OpenGL context creation failed");
#else
  library=dlopen("libEGL.so.1",RTLD_NOW|RTLD_LOCAL);glLibrary=dlopen("libGL.so.1",RTLD_NOW|RTLD_LOCAL);if(!library)return fail("EGL unavailable");
  getProc=reinterpret_cast<GetProc>(dlsym(library,"eglGetProcAddress"));if(!getProc)return fail("EGL entry points unavailable");
  using Platform=void*(*)(unsigned,void*,const int*);auto platform=reinterpret_cast<Platform>(getProc("eglGetPlatformDisplayEXT"));if(platform)display=platform(0x31DD,nullptr,nullptr);
  using GetDisplay=void*(*)(void*);if(!display){auto get=reinterpret_cast<GetDisplay>(dlsym(library,"eglGetDisplay"));if(get)display=get(nullptr);}
  using Init=unsigned(*)(void*,int*,int*);auto init=reinterpret_cast<Init>(dlsym(library,"eglInitialize"));int major=0,minor=0;if(!display||!init||!init(display,&major,&minor))return fail("Surfaceless EGL initialisation failed");{std::lock_guard<std::mutex>lock(eglLifetimeLock);++eglReferences[display];displayCounted=true;}
  using Bind=unsigned(*)(unsigned);auto bind=reinterpret_cast<Bind>(dlsym(library,"eglBindAPI"));if(!bind||!bind(0x30A2))return fail("Desktop GL API unavailable");
  int attributes[]={0x3033,1,0x3040,8,0x3024,8,0x3023,8,0x3022,8,0x3021,8,0x3038};void*config=nullptr;int count=0;using Choose=unsigned(*)(void*,const int*,void**,int,int*);auto choose=reinterpret_cast<Choose>(dlsym(library,"eglChooseConfig"));if(!choose||!choose(display,attributes,&config,1,&count)||count<1)return fail("EGL framebuffer config unavailable");
  int size[]={0x3057,1,0x3056,1,0x3038};using Surface=void*(*)(void*,void*,const int*);auto makeSurface=reinterpret_cast<Surface>(dlsym(library,"eglCreatePbufferSurface"));surface=makeSurface?makeSurface(display,config,size):nullptr;
  using Create=void*(*)(void*,void*,void*,const int*);auto create=reinterpret_cast<Create>(dlsym(library,"eglCreateContext"));int none[]={0x3038};context=create?create(display,config,nullptr,none):nullptr;
  using Current=unsigned(*)(void*,void*,void*,void*);auto current=reinterpret_cast<Current>(dlsym(library,"eglMakeCurrent"));if(!surface||!context||!current||!current(display,surface,surface,context))return fail("EGL context creation failed");
#endif
#define GPU_LOAD(name) name=reinterpret_cast<name##Fn>(resolve(#name));if(!name)return fail(std::string("Missing GL entry point: ")+#name);
  GPU_LOAD(glGetString) GPU_LOAD(glGetIntegerv) GPU_LOAD(glGetError) GPU_LOAD(glDrawBuffers) GPU_LOAD(glViewport) GPU_LOAD(glDisable) GPU_LOAD(glEnable) GPU_LOAD(glBlendFunc) GPU_LOAD(glBlendFuncSeparate) GPU_LOAD(glClearColor) GPU_LOAD(glClear)
  GPU_LOAD(glGenTextures) GPU_LOAD(glDeleteTextures) GPU_LOAD(glBindTexture) GPU_LOAD(glActiveTexture) GPU_LOAD(glTexParameteri) GPU_LOAD(glTexImage2D) GPU_LOAD(glTexSubImage2D) GPU_LOAD(glPixelStorei) GPU_LOAD(glReadPixels)
  GPU_LOAD(glGenFramebuffers) GPU_LOAD(glDeleteFramebuffers) GPU_LOAD(glBindFramebuffer) GPU_LOAD(glFramebufferTexture2D) GPU_LOAD(glCheckFramebufferStatus)
  GPU_LOAD(glCreateShader) GPU_LOAD(glShaderSource) GPU_LOAD(glCompileShader) GPU_LOAD(glGetShaderiv) GPU_LOAD(glGetShaderInfoLog) GPU_LOAD(glDeleteShader) GPU_LOAD(glCreateProgram) GPU_LOAD(glAttachShader) GPU_LOAD(glBindAttribLocation) GPU_LOAD(glLinkProgram) GPU_LOAD(glGetProgramiv) GPU_LOAD(glGetProgramInfoLog) GPU_LOAD(glUseProgram) GPU_LOAD(glDeleteProgram) GPU_LOAD(glGetUniformLocation) GPU_LOAD(glUniform1i) GPU_LOAD(glUniform1f) GPU_LOAD(glUniform2f) GPU_LOAD(glUniform3f) GPU_LOAD(glUniform4f)
  GPU_LOAD(glGenBuffers) GPU_LOAD(glDeleteBuffers) GPU_LOAD(glBindBuffer) GPU_LOAD(glBufferData) GPU_LOAD(glEnableVertexAttribArray) GPU_LOAD(glDisableVertexAttribArray) GPU_LOAD(glVertexAttribPointer) GPU_LOAD(glDrawArrays) GPU_LOAD(glFinish)
#undef GPU_LOAD
  glDrawArraysInstanced=reinterpret_cast<glDrawArraysInstancedFn>(resolve("glDrawArraysInstanced"));glVertexAttribDivisor=reinterpret_cast<glVertexAttribDivisorFn>(resolve("glVertexAttribDivisor"));auto version=reinterpret_cast<const char*>(glGetString(GL_VERSION));if(!version||std::strlen(version)<3||!(version[0]>='4'||(version[0]=='3'&&version[2]>='3'))){glDrawArraysInstanced=nullptr;glVertexAttribDivisor=nullptr;}
  auto text=glGetString(GL_RENDERER);renderer=text?reinterpret_cast<const char*>(text):"unknown";glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDisable(GL_DITHER);ready=true;return true;
 }
 bool isOwner()const{return ready&&owner==std::this_thread::get_id();}
 bool activate(){if(!isOwner())return false;
#ifdef _WIN32
  MSG message{};while(window&&PeekMessageW(&message,window,0,0,PM_REMOVE)){TranslateMessage(&message);DispatchMessageW(&message);}if(!window||!IsWindow(window)){error="Offscreen GL window closed";return false;}using Current=BOOL(WINAPI*)(HDC,HGLRC);auto current=reinterpret_cast<Current>(GetProcAddress(HMODULE(library),"wglMakeCurrent"));if(!current||!current(dc,HGLRC(context))){error="Could not activate private GL context";return false;}
#else
  using Current=unsigned(*)(void*,void*,void*,void*);auto current=reinterpret_cast<Current>(dlsym(library,"eglMakeCurrent"));if(!current||!current(display,surface,surface,context)){error="Could not activate EGL context";return false;}
#endif
 return true;}

 template<class Draw>bool presentWindow(uintptr_t handle,Draw draw){
#ifdef _WIN32
  if(!isOwner())return false;HWND target=reinterpret_cast<HWND>(handle);if(!target||!IsWindow(target))return false;struct DpiScope{using Get=DPI_AWARENESS_CONTEXT(WINAPI*)(HWND);using Set=DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);Set set=nullptr;DPI_AWARENESS_CONTEXT previous=nullptr;DpiScope(HWND w){auto user=GetModuleHandleW(L"user32.dll");auto get=reinterpret_cast<Get>(GetProcAddress(user,"GetWindowDpiAwarenessContext"));set=reinterpret_cast<Set>(GetProcAddress(user,"SetThreadDpiAwarenessContext"));if(get&&set)previous=set(get(w));}~DpiScope(){if(set&&previous)set(previous);}}dpi(target);RECT rect{};if(!GetClientRect(target,&rect)||rect.right<=0||rect.bottom<=0)return false;
  HDC dest=GetDC(target);if(!dest)return false;int format=GetPixelFormat(dc);bool compatible=format>0&&GetPixelFormat(dest)==format;
  using Current=BOOL(WINAPI*)(HDC,HGLRC);auto current=reinterpret_cast<Current>(GetProcAddress(HMODULE(library),"wglMakeCurrent"));bool ok=compatible&&current&&current(dest,HGLRC(context));if(ok){using Interval=BOOL(WINAPI*)(int);auto interval=reinterpret_cast<Interval>(resolve("wglSwapIntervalEXT"));if(interval)interval(0);draw(rect.right,rect.bottom);glFinish();ok=glGetError()==GL_NO_ERROR;if(ok&&IsWindowVisible(target))ok=SwapBuffers(dest)!=0;}bool restored=current&&current(dc,HGLRC(context));ReleaseDC(target,dest);return ok&&restored;
#else
  (void)handle;(void)draw;return false;
#endif
 }

 void close(){
  // The rendering owner must close before its thread exits.
  if(owner!=std::thread::id{}&&owner!=std::this_thread::get_id())return;
#ifdef _WIN32
  if(library){using Current=BOOL(WINAPI*)(HDC,HGLRC);using Delete=BOOL(WINAPI*)(HGLRC);auto current=reinterpret_cast<Current>(GetProcAddress(HMODULE(library),"wglMakeCurrent"));auto destroy=reinterpret_cast<Delete>(GetProcAddress(HMODULE(library),"wglDeleteContext"));if(context&&current)current(nullptr,nullptr);if(context&&destroy)destroy(HGLRC(context));}
  if(dc&&window)ReleaseDC(window,dc);if(window)DestroyWindow(window);dc=nullptr;window=nullptr;if(library)FreeLibrary(HMODULE(library));
#else
  if(library){using Current=unsigned(*)(void*,void*,void*,void*);using Destroy=unsigned(*)(void*,void*);using Terminate=unsigned(*)(void*);auto current=reinterpret_cast<Current>(dlsym(library,"eglMakeCurrent"));auto destroyContext=reinterpret_cast<Destroy>(dlsym(library,"eglDestroyContext"));auto destroySurface=reinterpret_cast<Destroy>(dlsym(library,"eglDestroySurface"));auto terminate=reinterpret_cast<Terminate>(dlsym(library,"eglTerminate"));if(display&&current)current(display,nullptr,nullptr,nullptr);if(context&&destroyContext)destroyContext(display,context);if(surface&&destroySurface)destroySurface(display,surface);if(display&&displayCounted){std::lock_guard<std::mutex>lock(eglLifetimeLock);auto i=eglReferences.find(display);if(i!=eglReferences.end()&&--i->second==0){if(terminate)terminate(display);eglReferences.erase(i);}displayCounted=false;}dlclose(library);}if(glLibrary)dlclose(glLibrary);glLibrary=nullptr;getProc=nullptr;
#endif
  display=context=surface=library=nullptr;ready=false;owner={};
 }
 GLuint program(const char*vertex,const char*fragment){
  if(!isOwner())return 0;GLuint shaders[2]{};const char*texts[]={vertex,fragment};for(int i=0;i<2;++i){shaders[i]=glCreateShader(i?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);glShaderSource(shaders[i],1,&texts[i],nullptr);glCompileShader(shaders[i]);GLint ok=0;glGetShaderiv(shaders[i],GL_COMPILE_STATUS,&ok);if(!ok){char log[4096]{};glGetShaderInfoLog(shaders[i],4095,nullptr,log);error=log;for(auto shader:shaders)if(shader)glDeleteShader(shader);return 0;}}
  auto p=glCreateProgram();for(auto shader:shaders)glAttachShader(p,shader);glBindAttribLocation(p,0,"position");glBindAttribLocation(p,1,"local");glBindAttribLocation(p,2,"geometry");glBindAttribLocation(p,3,"colour");glLinkProgram(p);for(auto shader:shaders)glDeleteShader(shader);GLint ok=0;glGetProgramiv(p,GL_LINK_STATUS,&ok);if(!ok){char log[4096]{};glGetProgramInfoLog(p,4095,nullptr,log);error=log;glDeleteProgram(p);return 0;}return p;
 }
 struct Target {GLuint texture=0,fbo=0;int width=0,height=0;bool floating=false;};
 void destroy(Target&t){if(isOwner()){if(t.fbo)glDeleteFramebuffers(1,&t.fbo);if(t.texture)glDeleteTextures(1,&t.texture);}t={};}
 bool target(Target&t,int w,int h,bool floating=false){
  if(!isOwner()||w<=0||h<=0)return false;if(t.texture&&t.width==w&&t.height==h&&t.floating==floating)return true;GLint limit=0;glGetIntegerv(GL_MAX_TEXTURE_SIZE,&limit);if(w>limit||h>limit){error="Canvas exceeds GPU texture limit";return false;}destroy(t);t.width=w;t.height=h;t.floating=floating;
  glGenTextures(1,&t.texture);glBindTexture(GL_TEXTURE_2D,t.texture);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);glTexImage2D(GL_TEXTURE_2D,0,floating?GL_RGBA16F:GL_RGBA8,w,h,0,GL_RGBA,floating?GL_FLOAT:GL_UNSIGNED_BYTE,nullptr);glGenFramebuffers(1,&t.fbo);glBindFramebuffer(GL_FRAMEBUFFER,t.fbo);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,t.texture,0);if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){error="GPU framebuffer format unsupported";destroy(t);return false;}return true;
 }
 void bind(const Target&t){glBindFramebuffer(GL_FRAMEBUFFER,t.fbo);glViewport(0,0,t.width,t.height);}
 void clear(const Target&t){bind(t);glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);}
};
}
