#pragma once
#include "RingGeometry.h"
#include "SacredGeometry.h"
namespace ringdecor {
inline constexpr const char*names[]={"Off","Ticks","Dots","Spokes","Waves","Chains","Lattice","Arc segments","Rays","Small circles"};
inline sacred::Shape build(juce::ValueTree node,int ring,float radius){
 sacred::Shape out;int type=int(ringgeometry::value(node,"decoration",ring,0));if(type<1||type>9)return out;constexpr float pi=3.14159265358979323846f,tau=2*pi;int count=std::clamp(int(ringgeometry::value(node,"decorCount",ring,24)),4,128);float depth=std::clamp(ringgeometry::value(node,"decorDepth",ring,.1f),.005f,.4f),width=std::clamp(ringgeometry::value(node,"decorWidth",ring,.8f),.1f,1.5f),phase=ringgeometry::value(node,"decorPhase",ring,0)*pi/180,offset=ringgeometry::value(node,"offset",ring,0)*pi/180;
 auto at=[&](float r,float angle){auto p=ringgeometry::boundary(node,ring,std::max(.01f,r),angle);return std::array<float,2>{p[0]*std::cos(offset)-p[1]*std::sin(offset),p[0]*std::sin(offset)+p[1]*std::cos(offset)};};
 auto line=[&](std::array<float,2>a,std::array<float,2>b){out.push_back({a[0],a[1],b[0],b[1],false,0,1,ring});};
 if(type==4){for(int i=0;i<count*16;++i){float a=tau*i/(count*16),b=tau*(i+1)/(count*16);line(at(radius+depth*.5f*std::sin(a*count),a+phase),at(radius+depth*.5f*std::sin(b*count),b+phase));}return out;}
 for(int i=0;i<count;++i){float a=tau*(i+.5f)/count+phase,b=tau*(i+1.5f)/count+phase;if(type==1)line(at(radius-depth*.5f,a),at(radius+depth*.5f,a));else if(type==3)line(at(radius-depth,a),at(radius,a));else if(type==8)line(at(radius,a),at(radius+depth*(i%2?.55f:1.f),a));else if(type==6){line(at(radius-depth*.5f,a),at(radius+depth*.5f,b));line(at(radius+depth*.5f,a),at(radius-depth*.5f,b));}else if(type==7){for(int step=0;step<12;++step){float start=a-tau/count*width*.4f,span=tau/count*std::min(.95f,width*.8f);line(at(radius,start+span*step/12),at(radius,start+span*(step+1)/12));}}else{auto centre=at(radius,a);float angle=a+offset,normal=std::atan2(centre[1],centre[0]),tangent=normal+pi*.5f,rx=type==5?radius*pi/count*width:type==2?depth*.13f:depth*.4f,ry=type==5?depth*.3f:rx;auto oval=[&](float t){return std::array<float,2>{centre[0]+rx*std::cos(t)*std::cos(tangent)+ry*std::sin(t)*std::cos(normal),centre[1]+rx*std::cos(t)*std::sin(tangent)+ry*std::sin(t)*std::sin(normal)};};for(int step=0;step<20;++step)line(oval(tau*step/20),oval(tau*(step+1)/20));}}
 return out;
}
}
