#pragma once
#include "Surface3D.h"
namespace connectors {
inline constexpr const char*names[]={"Plain lines","Dashed","Diamond chain","Beads","Zigzag","Braided","Star charms"};
inline constexpr int styleCount=7,segmentBudget=4096;
inline int density(float amount){return amount<=.001f?0:std::clamp(int(std::ceil(std::clamp(amount,0.f,1.f)*64)),1,64);}
// Every point is constructed in the connector's world-space frame, so ornaments
// follow both endpoint rings through depth, camera motion and linked orbit.
template<class Draw>void draw(surface3d::Vec a,surface3d::Vec b,int style,int repeats,float width,int&budget,Draw emit){using namespace surface3d;style=std::clamp(style,0,styleCount-1);repeats=std::clamp(repeats,1,8);if(style==0){emit(a,b);return;}Vec delta=b-a;float length=std::sqrt(dot(delta,delta));if(length<1.e-6f){emit(a,b);return;}int needed=style==1?repeats:style==2?repeats*4:style==3?1+repeats*12:style==4?repeats*2:style==5?repeats*16:1+repeats*5;if(needed>budget){emit(a,b);return;}budget-=needed;auto along=delta*(1/length),reference=std::abs(along.y)<.9f?Vec{0,1,0}:Vec{1,0,0},side=normal(cross(along,reference));float size=length/float(repeats)*(.06f+std::clamp(width,0.f,1.f)*.22f);auto at=[&](float t,float offset){return a+delta*t+side*(offset*size);};constexpr float pi=3.14159265359f;
 if(style==1){for(int i=0;i<repeats;++i)emit(at((i+.12f)/repeats,0),at((i+.75f)/repeats,0));return;}
 if(style==2){for(int i=0;i<repeats;++i){float lo=float(i)/repeats,hi=float(i+1)/repeats,mid=(lo+hi)*.5f;emit(at(lo,0),at(mid,1));emit(at(mid,1),at(hi,0));emit(at(hi,0),at(mid,-1));emit(at(mid,-1),at(lo,0));}return;}
 if(style==4){auto previous=a;for(int i=1;i<=repeats*2;++i){auto p=at(float(i)/(repeats*2),i==repeats*2?0.f:i%2?1.f:-1.f);emit(previous,p);previous=p;}return;}
 if(style==5){for(int strand=0;strand<2;++strand){auto previous=a;for(int i=1;i<=repeats*8;++i){float t=float(i)/(repeats*8);auto p=at(t,std::sin(t*repeats*2*pi)*(strand?-1:1));emit(previous,p);previous=p;}}return;}
 emit(a,b);for(int i=0;i<repeats;++i){auto center=at((i+.5f)/repeats,0);int count=style==3?12:5;for(int j=0;j<count;++j){float p=2*pi*j/count,q=2*pi*(j+(style==3?1:2))/count;emit(center+along*(std::cos(p)*size)+side*(std::sin(p)*size),center+along*(std::cos(q)*size)+side*(std::sin(q)*size));}}
}
}
