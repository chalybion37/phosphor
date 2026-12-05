#pragma once
#include "Symbols.h"
// A bounded, vector-native casting-circle design. Coordinates use y-up.
namespace sigil {
struct Ring {int family=0,symbol=0,orientation=0,border=2;float count=.4f,radius=.8f,size=.5f,angle=.5f,spin=.5f;};
struct Settings {bool enabled=false;int center=1;float centerSize=.5f,weight=.45f,detail=.45f;std::array<Ring,3>rings;};
inline int count(const Ring&r){return 3+int(std::round(std::clamp(r.count,0.f,1.f)*21));}
inline int glyph(const Ring&r,int i){static constexpr int planet[]={3,4,5,6,7,8,9,10,11,12},alchemy[]={13,14,15,16,17,18,34,3,4,5,6,9},sacred[]={0,1,2,19,20};switch(r.family){case 0:return 22+i%12;case 1:return planet[i%10];case 2:return alchemy[i%12];case 3:return sacred[i%5];case 4:return std::clamp(r.symbol,0,34)==21?1:std::clamp(r.symbol,0,34);default:return -1;}}
inline sacred::Shape build(const Settings&s,const std::array<double,3>&phases={}){sacred::Shape out;constexpr float tau=6.283185307f;auto line=[&](float x,float y,float xx,float yy,bool ornament=false){out.push_back({x,y,xx,yy,ornament});};auto circle=[&](float radius){int steps=360;for(int i=0;i<steps;++i){float a=i*tau/steps,b=(i+1)*tau/steps;line(radius*std::cos(a),radius*std::sin(a),radius*std::cos(b),radius*std::sin(b),true);}};auto append=[&](const sacred::Shape&shape,float cx,float cy,float size,float angle){float ca=std::cos(angle),sa=std::sin(angle);for(auto v:shape){auto x=[&](float a,float b){return cx+size*(ca*a-sa*b);};auto y=[&](float a,float b){return cy+size*(sa*a+ca*b);};line(x(v.x1,v.y1),y(v.x1,v.y1),x(v.x2,v.y2),y(v.x2,v.y2),v.ornament);}};
 sacred::Shape center;switch(s.center){case 1:center=symbols::build(1);break;case 2:center=symbols::build(0);break;case 3:center=symbols::build(19);break;case 4:center=sacred::build(1);break;case 5:center=sacred::build(2);break;case 6:center=symbols::build(34);break;default:break;}append(center,0,0,.07f+.24f*s.centerSize,0);
 for(int k=0;k<3;++k){const auto&r=s.rings[k];if(r.family==5)continue;int n=count(r);float radius=.18f+.7f*r.radius,space=radius*std::sin(3.141592654f/n),size=std::min(.025f+r.size*.15f,space*.88f),phase=(r.angle-.5f)*tau+float(phases[k])*tau;
 // Trace border before its inscriptions, ring by ring.
 if(r.border){circle(radius+size*1.12f);circle(std::max(.04f,radius-size*1.12f));if(r.border==2){circle(radius+size*1.12f+.014f);circle(std::max(.03f,radius-size*1.12f-.014f));}}
 for(int i=0;i<n;++i){float angle=1.570796327f-i*tau/n+phase,cx=radius*std::cos(angle),cy=radius*std::sin(angle),rotation=r.orientation==1?angle-1.570796327f:r.orientation==2?angle:0;append(symbols::build(glyph(r,i)),cx,cy,size,rotation);if(s.detail>.02f){float a=angle-tau/(2*n),inner=radius+size*1.12f+.019f,outer=std::min(1.f,inner+.01f+.025f*s.detail);line(inner*std::cos(a),inner*std::sin(a),outer*std::cos(a),outer*std::sin(a));if(s.detail>.6f){float x=radius*std::cos(a),y=radius*std::sin(a),d=.009f;line(x-d,y,x,y+d);line(x,y+d,x+d,y);line(x+d,y,x,y-d);line(x,y-d,x-d,y);}}}
 }return out;}
}
