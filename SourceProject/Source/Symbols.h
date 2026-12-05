#pragma once
#include "SacredGeometry.h"
#include "Platonic.h"
namespace symbols {
inline constexpr const char* names[]={"Triquetra","Pentacle","Triple moon","Sun / gold","Moon / silver","Mercury","Venus / copper","Mars / iron","Jupiter / tin","Saturn / lead","Uranus","Neptune","Pluto","Sulfur","Salt","Earth","Air","Fire","Water","Hexagram","Ouroboros","Uploaded logo","Aries","Taurus","Gemini","Cancer","Leo","Virgo","Libra","Scorpio","Sagittarius","Capricorn","Aquarius","Pisces","Philosopher's stone"};
inline constexpr int count=35,browserCount=40;
inline const char*browserName(int id){return id>=35&&id<40?platonic::names[id-35]:names[std::clamp(id,0,34)];}
inline int family(int id){if(id>=22&&id<=33)return 4;if(id==34||id==13||id==14||(id>=15&&id<=18))return 3;if(id>=3&&id<=12)return 2;if(id==21)return 5;return 1;}
inline bool inFamily(int id,int group){if(id>=35)return group==0||group==6;if(!group)return true;if(group==3)return family(id)==3||(id>=3&&id<=9);return family(id)==group;}

inline sacred::Shape build(int id){sacred::Shape s;constexpr float pi=3.14159265359f;auto line=[&](float x,float y,float xx,float yy){s.push_back({x,y,xx,yy});};auto arc=[&](float x,float y,float r,float a,float b){int n=std::max(8,int(std::abs(b-a)*48));for(int i=0;i<n;++i){float u=a+(b-a)*i/n,v=a+(b-a)*(i+1)/n;line(x+r*std::cos(u),y+r*std::sin(u),x+r*std::cos(v),y+r*std::sin(v));}};auto circle=[&](float x,float y,float r){arc(x,y,r,0,2*pi);};auto cross=[&](float x,float y,float r){line(x-r,y,x+r,y);line(x,y-r,x,y+r);};auto tri=[&](float sign){line(0,sign*.85f,-.74f,-sign*.43f);line(-.74f,-sign*.43f,.74f,-sign*.43f);line(.74f,-sign*.43f,0,sign*.85f);};
 auto cubic=[&](float x,float y,float a,float b,float c,float d,float xx,float yy){float px=x,py=y;for(int i=1;i<=64;++i){float t=i/64.f,u=1-t,nx=u*u*u*x+3*u*u*t*a+3*u*t*t*c+t*t*t*xx,ny=u*u*u*y+3*u*u*t*b+3*u*t*t*d+t*t*t*yy;line(px,py,nx,ny);px=nx;py=ny;}};
 switch(id){case 0: // Three intersecting vesica arcs, one continuous triquetra.
 for(int j=0;j<3;++j){float a=j*2*pi/3+pi/2,cx=.48f*std::cos(a),cy=.48f*std::sin(a);arc(cx,cy,.72f,a+pi/3,a+5*pi/3);}break;
 case 1:circle(0,0,.92f);for(int j=0;j<5;++j){float a=pi/2+j*4*pi/5,b=a+4*pi/5;line(.88f*std::cos(a),.88f*std::sin(a),.88f*std::cos(b),.88f*std::sin(b));}break;
 case 2:circle(0,0,.38f);arc(-.6f,0,.35f,pi/2,3*pi/2);arc(-.83f,0,.42f,-pi/3,pi/3);arc(.6f,0,.35f,-pi/2,pi/2);arc(.83f,0,.42f,2*pi/3,4*pi/3);break;
 case 3:circle(0,0,.58f);circle(0,0,.07f);for(int j=0;j<12;++j){float a=j*pi/6;line(.72f*std::cos(a),.72f*std::sin(a),.9f*std::cos(a),.9f*std::sin(a));}break;
 case 4:arc(0,0,.85f,pi/3,5*pi/3);arc(.4f,0,.74f,pi/2,3*pi/2);break;
 case 5:circle(0,.12f,.4f);arc(0,.75f,.3f,pi,2*pi);line(0,-.28f,0,-.85f);line(-.24f,-.62f,.24f,-.62f);break;
 case 6:circle(0,.3f,.45f);line(0,-.15f,0,-.85f);line(-.27f,-.58f,.27f,-.58f);break;
 case 7:circle(-.2f,-.2f,.48f);line(.14f,.14f,.8f,.8f);line(.8f,.8f,.36f,.8f);line(.8f,.8f,.8f,.36f);break;
 case 8:arc(-.15f,.35f,.5f,-pi/2,pi/2);line(.35f,.8f,.35f,-.85f);line(-.55f,-.2f,.75f,-.2f);break;
 case 9:cross(-.28f,.4f,.28f);line(-.28f,.85f,-.28f,-.85f);arc(.1f,-.2f,.38f,-pi/2,pi);break;
 case 10:circle(0,-.48f,.27f);line(0,-.2f,0,.8f);line(-.55f,.8f,-.55f,-.03f);line(.55f,.8f,.55f,-.03f);line(-.55f,.35f,.55f,.35f);break;
 case 11:line(0,-.85f,0,.85f);line(-.5f,.7f,-.5f,.05f);line(.5f,.7f,.5f,.05f);arc(0,.05f,.5f,pi,2*pi);line(-.5f,.7f,-.7f,.48f);line(.5f,.7f,.7f,.48f);cross(0,-.5f,.22f);break;
 case 12:circle(0,.58f,.25f);arc(0,.25f,.52f,pi,2*pi);line(0,-.27f,0,-.85f);line(-.3f,-.6f,.3f,-.6f);break;
 case 13:line(0,.9f,-.46f,.08f);line(-.46f,.08f,.46f,.08f);line(.46f,.08f,0,.9f);line(0,.08f,0,-.85f);line(-.3f,-.56f,.3f,-.56f);break;
 case 14:circle(0,0,.8f);line(-.8f,0,.8f,0);break;
 case 15:case 18:tri(-1);if(id==15)line(-.5f,.04f,.5f,.04f);break;
 case 16:case 17:tri(1);if(id==16)line(-.5f,-.04f,.5f,-.04f);break;
 case 19:return sacred::build(6);
 case 20:arc(0,0,.8f,.18f,2*pi);line(.8f,0,.6f,.26f);line(.6f,.26f,.88f,.24f);line(.88f,.24f,.8f,0);circle(.77f,.16f,.025f);break;
 case 22: // Aries: paired ram horns.
 line(0,-.85f,0,.2f);arc(-.36f,.2f,.36f,0,pi);arc(.36f,.2f,.36f,0,pi);break;
 case 23:circle(0,-.24f,.53f);arc(0,.82f,.55f,pi,2*pi);line(-.55f,.82f,-.55f,.98f);line(.55f,.82f,.55f,.98f);break;
 case 24:line(-.42f,-.7f,-.42f,.7f);line(.42f,-.7f,.42f,.7f);arc(0,1.5f,1,1.2f*pi,1.8f*pi);arc(0,-1.5f,1,.2f*pi,.8f*pi);break;
 case 25:circle(-.44f,.28f,.2f);circle(.44f,-.28f,.2f);cubic(-.64f,.28f,-.4f,.92f,.6f,.83f,.76f,.15f);cubic(.64f,-.28f,.4f,-.92f,-.6f,-.83f,-.76f,-.15f);break;
 case 26:circle(-.53f,-.44f,.21f);cubic(-.35f,-.34f,-.03f,.06f,-.75f,.78f,-.06f,.84f);cubic(-.06f,.84f,.7f,.94f,.33f,-.12f,.32f,-.53f);cubic(.32f,-.53f,.33f,-.94f,.84f,-.77f,.86f,-.35f);break;
 case 27:case 29:
 line(-.8f,-.7f,-.8f,.58f);for(float x:{-.8f,-.3f}){cubic(x,.33f,x,.92f,x+.5f,.92f,x+.5f,.33f);line(x+.5f,.33f,x+.5f,-.7f);}if(id==27){cubic(.2f,.33f,.2f,.92f,.79f,.86f,.79f,.25f);cubic(.79f,.25f,.79f,-.38f,.26f,-.42f,.1f,-.84f);cubic(.2f,-.12f,.2f,-.67f,.75f,-.72f,.88f,-.2f);}else{cubic(.2f,-.7f,.22f,-1,.67f,-1,.79f,-.58f);line(.79f,-.58f,.57f,-.67f);line(.79f,-.58f,.86f,-.81f);}break;
 case 28:line(-.85f,-.55f,.85f,-.55f);line(-.85f,-.12f,-.48f,-.12f);arc(0,-.12f,.48f,0,pi);line(.48f,-.12f,.85f,-.12f);break;
 case 30:line(-.72f,-.72f,.72f,.72f);line(.72f,.72f,.72f,.15f);line(.72f,.72f,.15f,.72f);line(-.38f,.18f,.18f,-.38f);break;
 case 31:line(-.88f,.54f,-.61f,-.32f);cubic(-.61f,-.32f,-.38f,-.65f,-.46f,.7f,-.16f,.7f);cubic(-.16f,.7f,.13f,.7f,.02f,-.63f,.4f,-.63f);cubic(.4f,-.63f,1.06f,-.63f,.94f,.18f,.54f,.04f);cubic(.54f,.04f,.18f,-.09f,.62f,-.92f,.08f,-.94f);break;
 case 32:for(float y:{-.35f,.35f})for(int j=0;j<4;++j){float x=-.9f+j*.45f;line(x,y-.17f,x+.225f,y+.17f);line(x+.225f,y+.17f,x+.45f,y-.17f);}break;
 case 33:arc(-1.2f,0,.85f,-pi/3,pi/3);arc(1.2f,0,.85f,2*pi/3,4*pi/3);line(-.65f,0,.65f,0);break;
 case 34:circle(0,0,.95f);line(0,.88f,-.77f,-.45f);line(-.77f,-.45f,.77f,-.45f);line(.77f,-.45f,0,.88f);line(-.3f,-.42f,.3f,-.42f);line(.3f,-.42f,.3f,.18f);line(.3f,.18f,-.3f,.18f);line(-.3f,.18f,-.3f,-.42f);circle(0,-.12f,.28f);break;
 default:break;}if(!s.empty()){float left=1e6f,right=-1e6f,low=1e6f,high=-1e6f;for(auto v:s){left=std::min({left,v.x1,v.x2});right=std::max({right,v.x1,v.x2});low=std::min({low,v.y1,v.y2});high=std::max({high,v.y1,v.y2});}float cx=(left+right)*.5f,cy=(low+high)*.5f,scale=1.8f/std::max(.001f,std::max(right-left,high-low));for(auto&v:s){v.x1=(v.x1-cx)*scale;v.x2=(v.x2-cx)*scale;v.y1=(v.y1-cy)*scale;v.y2=(v.y2-cy)*scale;}}return s;}
inline sacred::Shape arrange(const sacred::Shape&base,int mode,float count,float spread){if(!mode)return base;sacred::Shape out;int n=3+int(std::round(count*9));float radius=.25f+spread*.55f,scale=.16f+(.9f-radius)*.3f;for(int j=0;j<n;++j){float a=j*6.283185307f/n;for(auto s:base){auto transform=[&](float x,float y){return std::array<float,2>{(x*std::cos(a)-y*std::sin(a))*scale+radius*std::cos(a),(x*std::sin(a)+y*std::cos(a))*scale+radius*std::sin(a)};};auto u=transform(s.x1,s.y1),v=transform(s.x2,s.y2);out.push_back({u[0],u[1],v[0],v[1],s.ornament});}}if(mode==2){for(auto s:base)out.push_back({s.x1*.3f,s.y1*.3f,s.x2*.3f,s.y2*.3f});for(auto s:sacred::shape(0))out.push_back(s);}return out;}
}
