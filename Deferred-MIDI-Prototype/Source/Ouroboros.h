#pragma once
#include "SacredGeometry.h"
namespace ouroboros {
// A vector serpent: continuous coiled body, tapered tail entering the mouth,
// curved head/jaw, eye and restrained scale marks. Model coordinates use y-up.
inline sacred::Shape build(float radius=.9f,float gap=.14f){sacred::Shape out;constexpr float pi=3.14159265358979323846f;float half=std::clamp(gap*.5f,radius*.04f,radius*.14f),start=-1.25f,end=4.41f;auto line=[&](float x,float y,float xx,float yy){out.push_back({x,y,xx,yy});};auto arc=[&](float r,float a,float b,int steps){for(int i=0;i<steps;++i){float x=a+(b-a)*i/steps,y=a+(b-a)*(i+1)/steps;line(r*std::cos(x),r*std::sin(x),r*std::cos(y),r*std::sin(y));}};auto curve=[&](std::array<float,2>a,std::array<float,2>b,std::array<float,2>c,std::array<float,2>d){auto point=[&](float t){float u=1-t;return std::array<float,2>{(u*u*u*a[0]+3*u*u*t*b[0]+3*u*t*t*c[0]+t*t*t*d[0])*radius,(u*u*u*a[1]+3*u*u*t*b[1]+3*u*t*t*c[1]+t*t*t*d[1])*radius};};for(int i=0;i<18;++i){auto p=point(i/18.f),q=point((i+1)/18.f);line(p[0],p[1],q[0],q[1]);}};
 arc(radius+half,start,end,220);float outer=(radius+half)/radius,inner=(radius-half)/radius;std::array<float,2>outerNeck{outer*std::cos(end),outer*std::sin(end)},innerNeck{inner*std::cos(end),inner*std::sin(end)};
 curve(outerNeck,{-.21f,-1.12f},{.10f,-1.11f},{.29f,-.975f});curve({.29f,-.975f},{.31f,-.945f},{.25f,-.914f},{.17f,-.920f});curve({.17f,-.920f},{.04f,-.870f},{-.13f,-.915f},innerNeck);
 arc(radius-half,end,start,220);float ox=(radius+half)*std::cos(start),oy=(radius+half)*std::sin(start),ix=(radius-half)*std::cos(start),iy=(radius-half)*std::sin(start);line(ix,iy,.235f*radius,-.965f*radius);line(.235f*radius,-.965f*radius,ox,oy);
 curve({-.035f,-1.010f},{.055f,-1.018f},{.16f,-.973f},{.265f,-.964f});curve({-.08f,-1.054f},{.00f,-1.069f},{.11f,-1.028f},{.17f,-1.004f});for(int i=0;i<20;++i){float a=i*2*pi/20,b=(i+1)*2*pi/20;line((.073f+.016f*std::cos(a))*radius,(-.941f+.012f*std::sin(a))*radius,(.073f+.016f*std::cos(b))*radius,(-.941f+.012f*std::sin(b))*radius);}line(.073f*radius,-.950f*radius,.073f*radius,-.933f*radius);line(.222f*radius,-.947f*radius,.235f*radius,-.948f*radius);
 for(int i=0;i<17;++i){float a=start+.28f+(end-start-.55f)*i/16.f,r=radius+half*.18f,d=half*.23f;line((r-d)*std::cos(a-.012f),(r-d)*std::sin(a-.012f),(r+d)*std::cos(a+.012f),(r+d)*std::sin(a+.012f));}
 return out;}
}
