#pragma once
#include "CpuRenderPool.h"
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdint>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
struct FeedbackSettings{
 bool enabled=false,hold=false;int mirror=0,edges=1;
 float amount=.85f,decay=.93f,zoom=.58f,rotate=.56f,driftX=.54f,driftY=.52f,wander=.45f,warp=.35f,scale=.5f,swirl=.55f,hue=.56f,chroma=.25f,inject=.65f,contrast=.35f,speed=.4f;
};
class Feedback{
 int width=0,height=0;uint32_t revision=0;bool active=false;double time=0;std::vector<float> history,next;float cachedContrast=-1;std::array<float,1025> curve{};
 static float clamp(float x){return std::isfinite(x)?std::clamp(x,0.f,1.f):0.f;}
 float sample(float x,float y,int c,int edge)const{auto coordinate=[&](float v,int size){if(edge==1){v=std::fmod(v,float(size));if(v<0)v+=size;}if(edge==2){float period=float(2*(size-1));v=std::fmod(v,period);if(v<0)v+=period;if(v>size-1)v=period-v;}return v;};x=coordinate(x,width);y=coordinate(y,height);if(x<0||y<0||x>width-1||y>height-1)return 0;int ix=int(x),iy=int(y),xx=std::min(width-1,ix+1),yy=std::min(height-1,iy+1);if(edge==1){xx=(ix+1)%width;yy=(iy+1)%height;}float fx=x-ix,fy=y-iy;auto at=[&](int a,int b){return history[(size_t(b)*width+a)*3+c];};return at(ix,iy)*(1-fx)*(1-fy)+at(xx,iy)*fx*(1-fy)+at(ix,yy)*(1-fx)*fy+at(xx,yy)*fx*fy;}
public:
 void clear(){history.clear();next.clear();width=height=0;active=false;time=0;}
 const std::vector<float>&memory()const{return history;}
 void process(std::vector<float>&image,int w,int h,const FeedbackSettings&s,float dt,uint32_t reset=0){
  if(w<2||h<2||image.size()!=size_t(w)*h*3){clear();return;}
  if(reset!=revision){clear();revision=reset;}if(!s.enabled||(!s.hold&&s.amount<=.0001f)){if(active)clear();return;}
  if(!active||w!=width||h!=height){width=w;height=h;history=image;next.resize(image.size());active=true;return;}
  if(cachedContrast!=s.contrast){cachedContrast=s.contrast;for(int i=0;i<=1024;++i)curve[i]=std::pow(i/1024.f,.85f+s.contrast*.5f);}
  float step=std::clamp(dt,0.f,.1f)*30,rate=.15f+s.speed*2.5f;if(step>0)time+=dt*rate;float t=float(time),zoom=std::exp((s.zoom-.5f)*.04f*step*rate),baseAngle=(s.rotate-.5f)*.06f*step*rate,decay=s.hold?1.f:std::pow(.9f+s.decay*.106f,step),shortSide=float(std::min(w,h)),phase=(s.hue-.5f)*.025f*step*rate,co=std::cos(phase*6.283185307f),si=std::sin(phase*6.283185307f),one=(1-co)/3,sinPart=si*.577350269f;
  std::array<std::array<float,3>,3> matrix{{{co+one,one-sinPart,one+sinPart},{one+sinPart,co+one,one-sinPart},{one-sinPart,one+sinPart,co+one}}};
  float dx=((s.driftX-.5f)*.012f+std::sin(t*.39f)*s.wander*.003f)*shortSide*step*rate,dy=((s.driftY-.5f)*.012f+std::cos(t*.31f)*s.wander*.003f)*shortSide*step*rate,frequency=2+s.scale*12,chromatic=s.chroma*shortSide*.018f*step;
  cpurender::rows(h,[&](int first,int last){for(int y=first;y<last;++y)for(int x=0;x<w;++x){float u=(x-w*.5f)/shortSide,v=(y-h*.5f)/shortSide,r=std::hypot(u,v),angle=baseAngle+(s.swirl-.5f)*.12f*r*step*rate,ca=std::cos(angle),sa=std::sin(angle),px=(u*ca-v*sa)/zoom,py=(u*sa+v*ca)/zoom;
   if(step>0&&s.mirror==1)px=std::abs(px);else if(step>0&&s.mirror>=2){int sectors=s.mirror==2?4:s.mirror==3?6:8;float a=std::atan2(py,px),sector=6.283185307f/sectors;a=std::fmod(a+6.283185307f+sector*.5f,sector)-sector*.5f;a=std::abs(a);float length=std::hypot(px,py);px=std::cos(a)*length;py=std::sin(a)*length;}
   float warp=s.warp*.018f*step*rate;float wx=(std::sin(py*frequency+t*.67f)+.4f*std::sin((px+py)*frequency*.61f-t*.37f))*warp,wy=(std::cos(px*frequency-t*.53f)+.4f*std::cos((px-py)*frequency*.73f+t*.29f))*warp;
   float hx=w*.5f+(px+wx)*shortSide-dx,hy=h*.5f+(py+wy)*shortSide-dy;std::array<float,3> echo{sample(hx-chromatic,hy,0,s.edges),sample(hx,hy,1,s.edges),sample(hx+chromatic,hy,2,s.edges)},color{};for(int c=0;c<3;++c){color[c]=std::max(0.f,(matrix[c][0]*echo[0]+matrix[c][1]*echo[1]+matrix[c][2]*echo[2])*decay);}float peak=std::max({color[0],color[1],color[2]});size_t i=(size_t(y)*w+x)*3;float injection=s.hold||step<=0?0:s.inject*std::min(step,3.f)*(1-std::min(1.f,peak)*.8f);for(int c=0;c<3;++c)color[c]+=image[i+c]*injection;float pedestal=std::min({color[0],color[1],color[2]})*(s.hold?0.f:(.04f+s.contrast*.12f))*std::min(step,1.f);for(auto&channel:color)channel=std::max(0.f,channel-pedestal);peak=std::max({color[0],color[1],color[2],1.f});for(int c=0;c<3;++c){float value=clamp(color[c]/peak);next[i+c]=value;float mix=s.hold?1.f:s.amount;float position=value*1024;int low=std::min(1023,int(position));float display=curve[low]+(curve[low+1]-curve[low])*(position-low);image[i+c]=clamp(image[i+c]*(1-mix)+display*mix);}}});
  if(step>0)history.swap(next);
 }
};

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
