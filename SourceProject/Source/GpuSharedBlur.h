#pragma once
#include "GpuDevice.h"
namespace gpudevice {
// Optional wide-radius path. Each strip keeps three logical box passes in
// shared memory, including half-float rounding and zero borders between passes.
// The original fragment kernel handles small radii and pre-4.3 drivers.
class SharedBlur {
 Device&d;GLuint id=0;GLint radius=-1,vertical=-1;using Dispatch=void(APIENTRY*)(GLuint,GLuint,GLuint);using Bind=void(APIENTRY*)(GLuint,GLuint,GLint,GLboolean,GLint,GLenum,GLenum);using Barrier=void(APIENTRY*)(GLbitfield);Dispatch dispatch=nullptr;Bind bind=nullptr;Barrier barrier=nullptr;
public:
 explicit SharedBlur(Device&v):d(v){}~SharedBlur(){close();}
 bool ready()const{return id!=0;}
 bool create(){auto version=reinterpret_cast<const char*>(d.glGetString(GL_VERSION));if(!version||!(version[0]>'4'||(version[0]=='4'&&version[2]>='3')))return false;dispatch=reinterpret_cast<Dispatch>(d.optionalEntry("glDispatchCompute"));bind=reinterpret_cast<Bind>(d.optionalEntry("glBindImageTexture"));barrier=reinterpret_cast<Barrier>(d.optionalEntry("glMemoryBarrier"));if(!dispatch||!bind||!barrier)return false;
 const char*code=R"GLSL(#version 430
layout(local_size_x=64) in;
layout(rgba16f,binding=0) readonly uniform image2D inputImage;
layout(rgba16f,binding=1) writeonly uniform image2D outputImage;
uniform int radius,vertical;
shared vec4 tile[512],other[512];
// XOR the low vector-address bits to spread strided per-thread windows.
int sharedSlot(int p){return (p&~7)|((p^(p>>3))&7);}
vec4 readPixel(int along,int across){ivec2 p=vertical!=0?ivec2(across,along):ivec2(along,across);ivec2 size=imageSize(inputImage);return p.x>=0&&p.y>=0&&p.x<size.x&&p.y<size.y?imageLoad(inputImage,p):vec4(0.);}
vec4 halfRound(vec4 x){return vec4(unpackHalf2x16(packHalf2x16(x.xy)),unpackHalf2x16(packHalf2x16(x.zw)));}
bool inside(int along,int across){ivec2 size=imageSize(inputImage);return along>=0&&along<(vertical!=0?size.y:size.x)&&across>=0&&across<(vertical!=0?size.x:size.y);}
void main(){int t=int(gl_LocalInvocationID.x),base=int(gl_WorkGroupID.x)*256,across=int(gl_WorkGroupID.y),n=256+radius*6;for(int i=t;i<n;i+=64)tile[sharedSlot(i)]=readPixel(base+i-radius*3,across);barrier();int at=radius+t*8,limit=n-radius;if(at<limit){vec4 sum=vec4(0.);for(int j=0;j<radius*2;j+=2)sum+=tile[sharedSlot(at-radius+j)]+tile[sharedSlot(at-radius+j+1)];sum+=tile[sharedSlot(at+radius)];for(int k=0;k<8&&at+k<limit;++k){other[sharedSlot(at+k)]=inside(base+at+k-radius*3,across)?halfRound(sum/float(radius*2+1)):vec4(0.);if(k<7&&at+k+1<limit)sum+=tile[sharedSlot(at+k+radius+1)]-tile[sharedSlot(at+k-radius)];}}barrier();
at=radius*2+t*8;limit=n-radius*2;if(at<limit){vec4 sum=vec4(0.);for(int j=0;j<radius*2;j+=2)sum+=other[sharedSlot(at-radius+j)]+other[sharedSlot(at-radius+j+1)];sum+=other[sharedSlot(at+radius)];for(int k=0;k<8&&at+k<limit;++k){tile[sharedSlot(at+k)]=inside(base+at+k-radius*3,across)?halfRound(sum/float(radius*2+1)):vec4(0.);if(k<7&&at+k+1<limit)sum+=other[sharedSlot(at+k+radius+1)]-other[sharedSlot(at+k-radius)];}}barrier();
at=radius*3+t*8;limit=n-radius*3;if(at<limit){vec4 sum=vec4(0.);for(int j=0;j<radius*2;j+=2)sum+=tile[sharedSlot(at-radius+j)]+tile[sharedSlot(at-radius+j+1)];sum+=tile[sharedSlot(at+radius)];for(int k=0;k<8&&at+k<limit;++k){int along=base+at+k-radius*3;ivec2 p=vertical!=0?ivec2(across,along):ivec2(along,across);if(inside(along,across))imageStore(outputImage,p,sum/float(radius*2+1));if(k<7&&at+k+1<limit)sum+=tile[sharedSlot(at+k+radius+1)]-tile[sharedSlot(at+k-radius)];}}}

)GLSL";
 auto shader=d.glCreateShader(0x91b9);d.glShaderSource(shader,1,&code,nullptr);d.glCompileShader(shader);GLint ok=0;d.glGetShaderiv(shader,GL_COMPILE_STATUS,&ok);if(!ok){d.glDeleteShader(shader);return false;}id=d.glCreateProgram();d.glAttachShader(id,shader);d.glLinkProgram(id);d.glDeleteShader(shader);d.glGetProgramiv(id,GL_LINK_STATUS,&ok);if(!ok){close();return false;}radius=d.glGetUniformLocation(id,"radius");vertical=d.glGetUniformLocation(id,"vertical");return true;}
 bool draw(const Device::Target&source,const Device::Target&dest,int r,bool axis){if(!id||r<8||r>32||!source.floating||!dest.floating)return false;barrier(0x20|0x400);d.glUseProgram(id);d.glUniform1i(radius,r);d.glUniform1i(vertical,axis?1:0);bind(0,source.texture,0,GL_FALSE,0,0x88b8,GL_RGBA16F);bind(1,dest.texture,0,GL_FALSE,0,0x88b9,GL_RGBA16F);dispatch(GLuint(((axis?dest.height:dest.width)+255)/256),GLuint(axis?dest.width:dest.height),1);barrier(0x20|0x8|0x400);bind(0,0,0,GL_FALSE,0,0x88b8,GL_RGBA16F);bind(1,0,0,GL_FALSE,0,0x88b9,GL_RGBA16F);return true;}
 void close(){if(id&&d.isOwner())d.glDeleteProgram(id);id=0;}
};
}
