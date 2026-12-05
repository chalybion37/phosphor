#pragma once
#include "SacredGeometry.h"
namespace lotus {
// Native vector petals, y-up. Profile 0: pointed, 1: rounded, 2: narrow.
inline sacred::Shape build(float radius,int count=16,float depth=.18f,float width=1.f,int profile=0,bool inward=false,int rows=1,float rowGap=.055f,float rowOffset=.5f){
 sacred::Shape result;constexpr float pi=3.14159265358979323846f,tau=2*pi;count=std::clamp(count,4,64);rows=std::clamp(rows,1,2);radius=std::clamp(radius,.02f,1.5f);depth=std::clamp(depth,.005f,.5f);width=std::clamp(width,.3f,1.8f);rowGap=std::clamp(rowGap,0.f,.3f);rowOffset=std::clamp(rowOffset,0.f,1.f);float direction=inward?-1.f:1.f;
 for(int row=0;row<rows;++row){float r=std::max(.02f,radius-direction*row*rowGap),d=inward?std::min(depth,r*.85f):depth,spread=tau/count*width*(profile==2?.65f:1.f),half=std::min(spread*.5f,pi*.45f),w=r*std::sin(half),base=r*std::cos(half),tip=r+direction*d;auto at=[&](float t,float x,float y){return std::array<float,2>{y*std::cos(t)-x*std::sin(t),y*std::sin(t)+x*std::cos(t)};};
  auto curve=[&](float theta,std::array<float,2>a,std::array<float,2>b,std::array<float,2>c,std::array<float,2>e){auto point=[&](float t){float u=1-t;return at(theta,u*u*u*a[0]+3*u*u*t*b[0]+3*u*t*t*c[0]+t*t*t*e[0],u*u*u*a[1]+3*u*u*t*b[1]+3*u*t*t*c[1]+t*t*t*e[1]);};for(int i=0;i<14;++i){auto p=point(i/14.f),q=point((i+1)/14.f);result.push_back({p[0],p[1],q[0],q[1]});}};
  for(int petal=0;petal<count;++petal){float angle=tau*(petal+(row?rowOffset:0))/count,shoulder=base+direction*d*.55f,control=profile==1?tip:tip-direction*d*.3f,k=profile==1?.65f:.12f;curve(angle,{-w,base},{-w*.95f,shoulder},{-w*k,control},{0,tip});curve(angle,{0,tip},{w*k,control},{w*.95f,shoulder},{w,base});}
  for(int i=0;i<160;++i){float a=tau*i/160,b=tau*(i+1)/160;result.push_back({r*std::cos(a),r*std::sin(a),r*std::cos(b),r*std::sin(b)});}
 }
 return result;
}
}
