#pragma once
#include "GpuDevice.h"
#include "CpuRenderPool.h"
#include <cmath>
#include <unordered_map>
namespace gpudevice {
inline const char*quadVertex=R"GLSL(#version 120
attribute vec2 position;varying vec2 uv;
void main(){uv=position*.5+.5;gl_Position=vec4(position,0.,1.);}
)GLSL";
class Pass {
 Device&d;GLuint id=0,buffer=0;std::unordered_map<std::string,GLint>locations;
 GLint location(const char*name){auto i=locations.find(name);if(i!=locations.end())return i->second;return locations.emplace(name,d.glGetUniformLocation(id,name)).first->second;}
public:
 explicit Pass(Device&device):d(device){}~Pass(){close();}
 bool create(const char*fragment,const char*vertex=quadVertex){close();id=d.program(vertex,fragment);if(!id)return false;const float quad[]={-1,-1,1,-1,1,1,-1,-1,1,1,-1,1};d.glGenBuffers(1,&buffer);d.glBindBuffer(GL_ARRAY_BUFFER,buffer);d.glBufferData(GL_ARRAY_BUFFER,sizeof(quad),quad,GL_STATIC_DRAW);return true;}
 void close(){if(d.isOwner()){if(buffer)d.glDeleteBuffers(1,&buffer);if(id)d.glDeleteProgram(id);}id=buffer=0;locations.clear();}
 void begin(const Device::Target&target){d.bind(target);d.glDisable(GL_BLEND);d.glUseProgram(id);d.glBindBuffer(GL_ARRAY_BUFFER,buffer);d.glEnableVertexAttribArray(0);for(int i=1;i<4;++i)d.glDisableVertexAttribArray(i);d.glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),nullptr);}
 void texture(const char*name,const Device::Target&t,int unit){d.glActiveTexture(GL_TEXTURE0+unit);d.glBindTexture(GL_TEXTURE_2D,t.texture);d.glUniform1i(location(name),unit);}
 void f(const char*name,float value){d.glUniform1f(location(name),value);}void i(const char*name,int value){d.glUniform1i(location(name),value);}
 void xy(const char*name,float x,float y){d.glUniform2f(location(name),x,y);}void xyz(const char*name,float x,float y,float z){d.glUniform3f(location(name),x,y,z);}void xyzw(const char*name,float x,float y,float z,float w){d.glUniform4f(location(name),x,y,z,w);}
 void draw(){d.glDrawArrays(GL_TRIANGLES,0,6);}
};
inline const char*copyShader=R"GLSL(#version 120
uniform sampler2D source;varying vec2 uv;void main(){gl_FragColor=texture2D(source,uv);}
)GLSL";
inline const char*blurShader=R"GLSL(#version 120
uniform sampler2D source;uniform vec2 step;uniform int radius;varying vec2 uv;
vec4 at(vec2 q){return q.x<0.||q.y<0.||q.x>1.||q.y>1.?vec4(0.):texture2D(source,q);}
void main(){vec4 sum=vec4(0.);for(int j=-radius;j<=radius;j+=2){if(j+1<=radius){vec2 a=uv+float(j)*step,b=a+step;if(a.x>=0.&&a.y>=0.&&b.x<=1.&&b.y<=1.)sum+=texture2D(source,(a+b)*.5)*2.;else sum+=at(a)+at(b);}else sum+=at(uv+float(j)*step);}gl_FragColor=sum/float(radius*2+1);}
)GLSL";
class Lines {
 struct Vertex {float x,y,along,across,length,radius,r,g,b,a;};
 Device&d;GLuint id=0,buffer=0,instancedId=0,quadBuffer=0;GLint canvas=-1,raw=-1,instanceCanvas=-1,instanceRaw=-1;std::vector<Vertex>vertices;
 struct Instance{float x,y,tx,ty,length,radius,r,g,b,a;};std::vector<Instance>instances;
public:
 struct Stroke {float x,y,xx,yy,width;float r,g,b,a;};
 bool allowInstancing=true;bool instanced()const{return allowInstancing&&instancedId!=0;}
 explicit Lines(Device&device):d(device){}~Lines(){close();}
 bool create(){
  close();const char*vertex=R"GLSL(#version 120
attribute vec2 position;attribute vec2 local;attribute vec2 geometry;attribute vec4 colour;uniform vec2 canvas;varying vec2 p;varying vec2 shape;varying vec4 ink;
void main(){gl_Position=vec4(position/canvas*2.-1.,0.,1.);p=local;shape=geometry;ink=colour;}
)GLSL";
  const char*fragment=R"GLSL(#version 120
uniform int raw;varying vec2 p;varying vec2 shape;varying vec4 ink;
void main(){float x=max(max(-p.x,p.x-shape.x),0.);float alpha=clamp(shape.y+.5-length(vec2(x,p.y)),0.,min(1.,shape.y*2.));if(alpha<=0.)discard;gl_FragColor=raw!=0?vec4(ink.rgb*alpha*ink.a,alpha):vec4(ink.rgb,alpha*ink.a);}
)GLSL";
  id=d.program(vertex,fragment);if(!id)return false;canvas=d.glGetUniformLocation(id,"canvas");raw=d.glGetUniformLocation(id,"raw");d.glGenBuffers(1,&buffer);
  if(d.glDrawArraysInstanced&&d.glVertexAttribDivisor){const char*instancedVertex=R"GLSL(#version 120
attribute vec2 position;attribute vec4 local;attribute vec2 geometry;attribute vec4 colour;uniform vec2 canvas;varying vec2 p;varying vec2 shape;varying vec4 ink;
void main(){float outer=geometry.y+.5;float along=mix(-outer,geometry.x+outer,position.x),across=position.y*outer;vec2 world=local.xy+local.zw*along+vec2(-local.w,local.z)*across;gl_Position=vec4(world/canvas*2.-1.,0.,1.);p=vec2(along,across);shape=geometry;ink=colour;}
)GLSL";instancedId=d.program(instancedVertex,fragment);if(instancedId){instanceCanvas=d.glGetUniformLocation(instancedId,"canvas");instanceRaw=d.glGetUniformLocation(instancedId,"raw");const float quad[]={0,-1,1,-1,1,1,0,-1,1,1,0,1};d.glGenBuffers(1,&quadBuffer);d.glBindBuffer(GL_ARRAY_BUFFER,quadBuffer);d.glBufferData(GL_ARRAY_BUFFER,sizeof(quad),quad,GL_STATIC_DRAW);}else d.error.clear();}
  return true;
 }
 void close(){if(d.isOwner()){if(buffer)d.glDeleteBuffers(1,&buffer);if(quadBuffer)d.glDeleteBuffers(1,&quadBuffer);if(id)d.glDeleteProgram(id);if(instancedId)d.glDeleteProgram(instancedId);}id=buffer=instancedId=quadBuffer=0;vertices.clear();instances.clear();}
 void draw(const Device::Target&target,const std::vector<Stroke>&strokes,bool radiance,bool clear=true){
  if(instanced()&&strokes.size()>=4096){
   instances.resize(strokes.size());cpurender::rows(int(strokes.size()),[&](int first,int last){for(int i=first;i<last;++i){const auto&s=strokes[size_t(i)];float dx=s.xx-s.x,dy=s.yy-s.y,len=std::sqrt(dx*dx+dy*dy);instances[size_t(i)]={s.x,s.y,len>1.e-8f?dx/len:1,len>1.e-8f?dy/len:0,len,std::max(.01f,s.width*.5f),s.r,s.g,s.b,s.a};}});
   if(clear)d.clear(target);else d.bind(target);if(instances.empty())return;d.glUseProgram(instancedId);d.glUniform2f(instanceCanvas,float(target.width),float(target.height));d.glUniform1i(instanceRaw,radiance?1:0);d.glEnable(GL_BLEND);if(radiance)d.glBlendFunc(GL_ONE,GL_ONE);else d.glBlendFuncSeparate(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA,GL_ONE,GL_ONE_MINUS_SRC_ALPHA);
   d.glBindBuffer(GL_ARRAY_BUFFER,quadBuffer);d.glEnableVertexAttribArray(0);d.glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),nullptr);d.glVertexAttribDivisor(0,0);d.glBindBuffer(GL_ARRAY_BUFFER,buffer);d.glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(instances.size()*sizeof(Instance)),instances.data(),GL_STREAM_DRAW);const int counts[]={4,2,4},offsets[]={0,4,6};for(int i=1;i<4;++i){d.glEnableVertexAttribArray(i);d.glVertexAttribPointer(i,counts[i-1],GL_FLOAT,GL_FALSE,sizeof(Instance),reinterpret_cast<const void*>(size_t(offsets[i-1])*sizeof(float)));d.glVertexAttribDivisor(i,1);}d.glDrawArraysInstanced(GL_TRIANGLES,0,6,GLsizei(instances.size()));for(int i=1;i<4;++i)d.glVertexAttribDivisor(i,0);d.glDisable(GL_BLEND);return;
  }
  vertices.resize(strokes.size()*6);
  cpurender::rows(int(strokes.size()),[&](int first,int last){for(int index=first;index<last;++index){const auto&s=strokes[size_t(index)];int corner=0;float dx=s.xx-s.x,dy=s.yy-s.y,len=std::sqrt(dx*dx+dy*dy),tx=len>1.e-8f?dx/len:1,ty=len>1.e-8f?dy/len:0,r=std::max(.01f,s.width*.5f),outer=r+.5f;
   auto vertex=[&](float a,float b){vertices[size_t(index)*6+size_t(corner++)]={s.x+tx*a-ty*b,s.y+ty*a+tx*b,a,b,len,r,s.r,s.g,s.b,s.a};};
   vertex(-outer,-outer);vertex(len+outer,-outer);vertex(len+outer,outer);vertex(-outer,-outer);vertex(len+outer,outer);vertex(-outer,outer);
  }});
  if(clear)d.clear(target);else d.bind(target);if(vertices.empty())return;d.glUseProgram(id);d.glUniform2f(canvas,float(target.width),float(target.height));d.glUniform1i(raw,radiance?1:0);d.glEnable(GL_BLEND);if(radiance)d.glBlendFunc(GL_ONE,GL_ONE);else d.glBlendFuncSeparate(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA,GL_ONE,GL_ONE_MINUS_SRC_ALPHA);d.glBindBuffer(GL_ARRAY_BUFFER,buffer);d.glBufferData(GL_ARRAY_BUFFER,GLsizeiptr(vertices.size()*sizeof(Vertex)),vertices.data(),GL_STREAM_DRAW);
  const int counts[]={2,2,2,4},offsets[]={0,2,4,6};for(int i=0;i<4;++i){d.glEnableVertexAttribArray(i);d.glVertexAttribPointer(i,counts[i],GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<const void*>(size_t(offsets[i])*sizeof(float)));}d.glDrawArrays(GL_TRIANGLES,0,GLsizei(vertices.size()));d.glDisable(GL_BLEND);
 }
};
}
