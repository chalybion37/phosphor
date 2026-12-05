#pragma once
#include <array>
#include <atomic>
#include <vector>
#include <memory>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <cstring>
namespace scope {
struct Settings {float time=.45f,gain=.5f,offset=.5f,trigger=.5f,persistence=0,intensity=.6f,width=.25f,smooth=.1f,spread=.55f,grid=.12f,hueSpread=.3f;int mode=0,channel=0;bool triggerOn=true,rising=true;};
inline double seconds(float v){return .002*std::pow(250.,v);}inline float gain(float v){return std::exp2((v-.5f)*8);}
inline float channel(float l,float r,int mode){switch(mode){case 1:return l;case 2:return r;case 3:return (l-r)*.5f;default:return (l+r)*.5f;}}
struct Frame {std::vector<float>left,right;double sampleRate=48000;bool triggered=false;uint64_t serial=0;size_t size()const{return std::min(left.size(),right.size());}};
// Single audio writer, independent readers; no locks or allocations in push().
// Generation stamps prevent returning a mixed stereo sample on ring overwrite.
class Capture {
 static constexpr uint64_t capacity=262144;
 struct Slot {std::atomic<uint64_t>sequence{UINT64_MAX};std::atomic<uint64_t>pair{0};};
 std::unique_ptr<Slot[]>ring{new Slot[capacity]};std::atomic<uint64_t>written{0};
 bool read(uint64_t index,float&l,float&r)const{auto&slot=ring[index%capacity];if(slot.sequence.load(std::memory_order_acquire)!=index)return false;uint64_t bits=slot.pair.load(std::memory_order_relaxed);uint32_t a=uint32_t(bits),b=uint32_t(bits>>32);std::memcpy(&l,&a,4);std::memcpy(&r,&b,4);std::atomic_thread_fence(std::memory_order_acquire);return slot.sequence.load(std::memory_order_relaxed)==index;}
public:
 void clear(){written.store(0,std::memory_order_release);}
 void push(float l,float r){uint64_t i=written.load(std::memory_order_relaxed);auto&slot=ring[i%capacity];slot.sequence.exchange(UINT64_MAX,std::memory_order_acq_rel);l=std::isfinite(l)?l:0;r=std::isfinite(r)?r:0;uint32_t a,b;std::memcpy(&a,&l,4);std::memcpy(&b,&r,4);slot.pair.store(uint64_t(a)|(uint64_t(b)<<32),std::memory_order_relaxed);slot.sequence.store(i,std::memory_order_release);written.store(i+1,std::memory_order_release);}
 Frame capture(double sr,const Settings&s)const{Frame f;f.sampleRate=std::max(1.,sr);uint64_t end=written.load(std::memory_order_acquire),available=std::min(end,capacity),count=std::clamp<uint64_t>(uint64_t(std::llround(seconds(s.time)*f.sampleRate)),2,capacity/2);f.serial=end;if(available<2)return f;count=std::min(count,available);uint64_t start=end-count;double fraction=0;float level=(s.trigger-.5f)*2;
 if(s.triggerOn&&start>0){uint64_t low=end-available,search=std::min<uint64_t>(start-low,count*2+uint64_t(sr*.05));for(uint64_t age=0;age<search;++age){uint64_t i=start-age;float a,b,c,d;if(!read(i-1,a,b)||!read(i,c,d))continue;float u=channel(a,b,s.channel),v=channel(c,d,s.channel);if((s.rising&&u<=level&&v>level)||(!s.rising&&u>=level&&v<level)){start=i-1;fraction=std::clamp(double((level-u)/(v-u)),0.,1.);f.triggered=true;break;}}}
 f.left.resize(count);f.right.resize(count);for(uint64_t j=0;j<count;++j){float a=0,b=0,c=0,d=0;bool ok=read(start+j,a,b);if(!ok)a=b=0;if(fraction>0&&read(start+j+1,c,d)){a+=float(fraction)*(c-a);b+=float(fraction)*(d-b);}f.left[j]=a;f.right[j]=b;}return f;
 }
};
// Float geometry and distance-based edge coverage. Max compositing keeps dense
// traces from becoming brighter merely because they contain more samples.
class Renderer {
 std::vector<float>history;int oldW=0,oldH=0;
 static float sat(float x){return std::clamp(x,0.f,1.f);}
 static std::array<float,3>color(float hue,float brightness){return {brightness*(.55f+.45f*std::cos(6.2831853f*hue)),brightness*(.55f+.45f*std::cos(6.2831853f*(hue-.333333f))),brightness*(.55f+.45f*std::cos(6.2831853f*(hue+.333333f)))};}
public:
 void clear(){history.clear();oldW=oldH=0;}
 void render(std::vector<float>&out,int w,int h,const Settings&s,const Frame&input,float hue,float response,float rotation,float zoom,float dt,const std::array<float,256>&legacy){
  out.assign(size_t(w)*h*3,0);float scale=float(std::min(w,h)),radius=(.45f+s.width*9)*scale/1080.f+.25f,angle=(rotation-.5f)*6.2831853f,ca=std::cos(angle),sa=std::sin(angle);
  auto pixel=[&](int x,int y,float coverage,const std::array<float,3>&c){if(x<0||y<0||x>=w||y>=h)return;size_t i=(size_t(y)*w+x)*3;for(int k=0;k<3;++k)out[i+k]=std::max(out[i+k],c[k]*coverage);};
  auto line=[&](float x,float y,float xx,float yy,float level,float hueOffset){float a=x,b=y,c=xx,d=yy;x=w*.5f+(a*ca-b*sa)*zoom;y=h*.5f+(a*sa+b*ca)*zoom;xx=w*.5f+(c*ca-d*sa)*zoom;yy=h*.5f+(c*sa+d*ca)*zoom;float vx=xx-x,vy=yy-y,near=0,far=1;
   auto clip=[&](float p,float v,float maximum){if(std::abs(v)<1e-9f)return p>=-radius-1&&p<=maximum+radius+1;float q=(-radius-1-p)/v,r=(maximum+radius+1-p)/v;if(q>r)std::swap(q,r);near=std::max(near,q);far=std::min(far,r);return far>=near;};if(!clip(x,vx,w)||!clip(y,vy,h))return;xx=x+vx*far;yy=y+vy*far;x+=vx*near;y+=vy*near;vx=xx-x;vy=yy-y;float length2=vx*vx+vy*vy;auto c3=color(hue+hueOffset,level);int loX=std::max(0,int(std::floor(std::min(x,xx)-radius-1))),hiX=std::min(w-1,int(std::ceil(std::max(x,xx)+radius+1))),loY=std::max(0,int(std::floor(std::min(y,yy)-radius-1))),hiY=std::min(h-1,int(std::ceil(std::max(y,yy)+radius+1)));auto cover=[&](int px,int py){float t=length2>1e-10f?sat(((px+.5f-x)*vx+(py+.5f-y)*vy)/length2):0,dist=std::hypot(px+.5f-x-vx*t,py+.5f-y-vy*t);pixel(px,py,sat(radius+.5f-dist),c3);};if(std::abs(vx)>=std::abs(vy)&&std::abs(vx)>1e-6f){float reach=(radius+1)*std::sqrt(1+(vy/vx)*(vy/vx));for(int px=loX;px<=hiX;++px){float yc=y+sat((px+.5f-x)/vx)*vy;for(int py=std::max(loY,int(std::floor(yc-reach)));py<=std::min(hiY,int(std::ceil(yc+reach)));++py)cover(px,py);}}else if(std::abs(vy)>1e-6f){float reach=(radius+1)*std::sqrt(1+(vx/vy)*(vx/vy));for(int py=loY;py<=hiY;++py){float xc=x+sat((py+.5f-y)/vy)*vx;for(int px=std::max(loX,int(std::floor(xc-reach)));px<=std::min(hiX,int(std::ceil(xc+reach)));++px)cover(px,py);}}else for(int py=loY;py<=hiY;++py)for(int px=loX;px<=hiX;++px)cover(px,py);};
  float grid=s.grid*.15f;for(int i=-4;i<=4;++i){line(-w*.44f,i*h*.105f,w*.44f,i*h*.105f,grid,0);line(i*w*.11f,-h*.42f,i*w*.11f,h*.42f,grid,0);}
  size_t n=input.size();bool fallback=n<2;n=fallback?256:n;std::vector<float>l(n),r(n);float mix=s.smooth*.98f,stateL=0,stateR=0;for(size_t i=0;i<n;++i){float a=fallback?legacy[i]:input.left[i],b=fallback?legacy[i]:input.right[i];if(!std::isfinite(a))a=0;if(!std::isfinite(b))b=0;a=std::clamp(a,-64.f,64.f);b=std::clamp(b,-64.f,64.f);if(i==0){stateL=a;stateR=b;}else{stateL=a*(1-mix)+stateL*mix;stateR=b*(1-mix)+stateR*mix;}l[i]=stateL;r[i]=stateR;}
  float amp=gain(s.gain)*response,intensity=.15f+s.intensity*1.6f,offset=(s.offset-.5f)*h*.75f;
  if(s.mode<=1){int channels=s.mode==1?2:1,bins=std::min<int>(std::max(2,w),int(n));for(int ch=0;ch<channels;++ch){float center=s.mode==1?(ch?1:-1)*h*.24f*s.spread:0,vertical=h*(s.mode==1?.22f:.38f);float previousX=0,previousY=0;for(int j=0;j<bins;++j){size_t begin=size_t(j)*n/bins,end=std::max(begin+1,size_t(j+1)*n/bins);float lo=1e30f,hi=-1e30f,sum=0;for(size_t k=begin;k<end;++k){float v=s.mode==1?(ch?r[k]:l[k]):channel(l[k],r[k],s.channel);lo=std::min(lo,v);hi=std::max(hi,v);sum+=v;}float x=(j/float(bins-1)-.5f)*w*.88f,y=center+offset-sum/float(end-begin)*vertical*amp,shift=s.mode==1?ch*s.hueSpread*.5f:0;if(j)line(previousX,previousY,x,y,intensity,shift);if(end-begin>1&&hi-lo>1e-6f)line(x,center+offset-hi*vertical*amp,x,center+offset-lo*vertical*amp,intensity,shift);previousX=x;previousY=y;}}}
  else {int points=std::min<int>(int(n),8192);float px=0,py=0;for(int j=0;j<points;++j){size_t k=size_t(j)*(n-1)/(points-1);float x,y,phase=j/float(points-1);if(s.mode==2){x=l[k]*amp*scale*.4f;y=-r[k]*amp*scale*.4f+offset;}else{float v=channel(l[k],r[k],s.channel),a=phase*6.2831853f,radius=scale*(.26f+v*amp*.14f);x=std::cos(a)*radius;y=std::sin(a)*radius+offset;}if(j)line(px,py,x,y,intensity,phase*s.hueSpread*.5f);px=x;py=y;}}
  if(oldW!=w||oldH!=h){history.clear();oldW=w;oldH=h;}float decay=dt>0?std::pow(s.persistence*.985f,dt*30):0;if(history.size()==out.size()&&decay>0)for(size_t i=0;i<out.size();++i)out[i]=std::max(out[i],history[i]*decay);history=out;
 }
};
}
