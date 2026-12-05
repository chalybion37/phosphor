#pragma once
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdint>
// Gray-Scott reaction/diffusion with flow advection. This is an evolving
// pattern simulation, not a magnetohydrodynamic model of physical ferrofluid.
class LiquidField {
public:
 int w=192,h=320;bool ready=false;float age=0;
 std::vector<float> u,v,nu,nv;
 LiquidField():u(w*h),v(w*h),nu(w*h),nv(w*h){}
 void reset(){ready=false;age=0;}
 static float clamp(float x){return std::clamp(x,0.f,1.f);}
 void step(float feed,float kill,int count){
  for(int k=0;k<count;++k){
   for(int y=0;y<h;++y){int top=(y+h-1)%h*w,bottom=(y+1)%h*w,row=y*w;for(int x=0;x<w;++x){int left=(x+w-1)%w,right=(x+1)%w,i=row+x;
    float lu=-u[i]+.2f*(u[row+left]+u[row+right]+u[top+x]+u[bottom+x])+.05f*(u[top+left]+u[top+right]+u[bottom+left]+u[bottom+right]);
    float lv=-v[i]+.2f*(v[row+left]+v[row+right]+v[top+x]+v[bottom+x])+.05f*(v[top+left]+v[top+right]+v[bottom+left]+v[bottom+right]);
    float reaction=u[i]*v[i]*v[i];nu[i]=clamp(u[i]+.9f*lu-reaction+feed*(1-u[i]));nv[i]=clamp(v[i]+.45f*lv+reaction-(feed+kill)*v[i]);
   }}u.swap(nu);v.swap(nv);
  }
 }
 void prepare(float feed,float kill){
  uint32_t seed=0x25bc7721;
  auto random=[&](){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return float(seed&65535)/65535;};
  std::fill(u.begin(),u.end(),1);std::fill(v.begin(),v.end(),0);
  for(int n=0;n<95;++n){int cx=int(random()*w),cy=int(random()*h),radius=3+int(random()*5);for(int y=-radius;y<=radius;++y)for(int x=-radius;x<=radius;++x)if(x*x+y*y<radius*radius){int i=((cy+y+h)%h)*w+(cx+x+w)%w;u[i]=.5f;v[i]=.25f+random()*.05f;}}
  step(feed,kill,1150);ready=true;
 }
 static float cubic(float a,float b,float c,float d,float t){return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));}
 static float derivative(float a,float b,float c,float d,float t){return .5f*(c-a+2*t*(2*a-5*b+4*c-d)+3*t*t*(3*(b-c)+d-a));}
 std::array<float,3> evaluate(float x,float y)const{
  x=(x-std::floor(x))*w;y=(y-std::floor(y))*h;int ix=int(x),iy=int(y);float dx=x-ix,dy=y-iy;std::array<float,4> rows{},derivatives{};
  for(int j=0;j<4;++j){int row=((iy+j-1+h)%h)*w;float a=v[row+(ix-1+w)%w],b=v[row+ix],c=v[row+(ix+1)%w],d=v[row+(ix+2)%w];rows[j]=cubic(a,b,c,d,dx);derivatives[j]=derivative(a,b,c,d,dx);}
  return {cubic(rows[0],rows[1],rows[2],rows[3],dy),cubic(derivatives[0],derivatives[1],derivatives[2],derivatives[3],dy)*w,derivative(rows[0],rows[1],rows[2],rows[3],dy)*h};
 }
 float sample(float x,float y)const{return evaluate(x,y)[0];}
 void advance(float feed,float kill,float speed,float dt){if(!ready)prepare(feed,kill);age+=dt;if(dt<=0)return;step(feed,kill,std::max(1,int((2+speed*10)*dt*30)));}
};
