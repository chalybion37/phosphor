#pragma once
#include "CpuRenderPool.h"
#include <cmath>
#include <algorithm>
#include <vector>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
namespace sourceraster {
// Replay captured strokes in their original accumulation order. Each worker owns
// disjoint rows, so crossings and negative ink need no atomics or extra image copies.
template<class Strokes>void draw(const Strokes&strokes,std::vector<float>&pixels,int w,int h){
 cpurender::rows(h,[&](int first,int last){
  for(const auto&s:strokes){float vx=s.xx-s.x,vy=s.yy-s.y,radius=s.width*.5f,length=std::max(.00001f,std::hypot(vx,vy)),nx=-vy/length,ny=vx/length;int steps=std::max(1,int(std::ceil(length))),reach=int(std::ceil(radius));
   float extent=std::abs(ny)*reach+2.f;
   if(std::max(s.y,s.yy)+extent<first||std::min(s.y,s.yy)-extent>=last)continue;
   int begin=0,end=steps;
   if(std::abs(vy)>1.e-6f){float a=(first-extent-s.y)/vy,b=(last+extent-s.y)/vy;if(a>b)std::swap(a,b);begin=std::clamp(int(std::floor(std::clamp(a,0.f,1.f)*steps))-2,0,steps);end=std::clamp(int(std::ceil(std::clamp(b,0.f,1.f)*steps))+2,0,steps);}
   for(int k=begin;k<end;++k){float f=float(k)/steps;for(int j=-reach;j<=reach;++j){float coverage=s.width<1.f?(j==0?std::max(0.f,s.width):0.f):std::clamp(radius+.5f-std::abs(float(j)),0.f,1.f);if(coverage<=0)continue;float px=s.x+vx*f+nx*j,py=s.y+vy*f+ny*j;int ix=int(px)-(float(int(px))>px),iy=int(py)-(float(int(py))>py);float dx=px-ix,dy=py-iy;for(int oy=0;oy<2;++oy){int b=iy+oy;if(b<first||b>=last)continue;for(int ox=0;ox<2;++ox){int a=ix+ox;if(a<0||a>=w)continue;float weight=(ox?dx:1-dx)*(oy?dy:1-dy)*coverage;size_t i=(size_t(b)*w+a)*3;for(int c=0;c<3;++c)pixels[i+c]+=s.color[c]*weight;}}}}
  }
 });
}
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
