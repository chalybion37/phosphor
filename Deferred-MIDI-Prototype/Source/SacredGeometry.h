#pragma once
#include <array>
#include <algorithm>
#include <vector>
#include <cmath>
namespace sacred {
struct Segment{float x1,y1,x2,y2;bool ornament=false;float inkWidth=0,inkAlpha=1;int ring=-1;float z1=0,z2=0,nx=0,ny=0,nz=1,inkHue=-1,inkGlow=1,inkShade=0;float inkR=-1,inkG=0,inkB=0;bool centerLocked=false;};
using Shape=std::vector<Segment>;
inline constexpr const char* names[]={"Ring","Flower of Life","Metatron's Cube","Sri Yantra","Seed of Life","Vesica Piscis","Hexagram","Torus lattice"};
inline const std::array<std::array<double,3>,9> sriTriangles{{
 { .773913351354317,-.074,.519695918770962},{.538385500691561,-.67,.648513311067921},
 {.336,-1,.941861985643332},{.207757872192256,-.470306314111976,.324884668718473},
 {.102465257053083,-.204,.227688862254922},{-.074,.538385500691561,.319859790749954},
 {-.204,1,.978970888229063},{-.470306314111976,.773913351354317,.713987426963179},
 {-.67,.336,.465911603481281}}};
// Nine triangles solved independently from Chiodo (2021), doi:10.5802/crmath.163,
// conditions (i)-(iii), fixing Huet's four base levels. Coordinates are y-up.
inline Shape build(int id){Shape out;auto line=[&](float a,float b,float c,float d,bool ornament=false){out.push_back({a,b,c,d,ornament});};auto circle=[&](float x,float y,float r,bool ornament=false){for(int j=0;j<96;++j){float a=j*6.283185307f/96,b=(j+1)*6.283185307f/96;line(x+r*std::cos(a),y+r*std::sin(a),x+r*std::cos(b),y+r*std::sin(b),ornament);}};auto triangle=[&](float y,float apex,float width){line(-width,-y,width,-y);line(width,-y,0,-apex);line(0,-apex,-width,-y);};
 if(id==0)circle(0,0,1);
 if(id==1||id==4){int rings=id==1?2:1;float scale=id==1?1.f/3:.5f;for(int q=-rings;q<=rings;++q)for(int r=-rings;r<=rings;++r)if(std::abs(q+r)<=rings)circle((q+r*.5f)*scale,r*.866025404f*scale,scale);circle(0,0,1,true);}
 if(id==2){std::vector<std::array<float,2>>points{{0,0}};for(float radius:{.4f,.8f})for(int i=0;i<6;++i){float a=i*6.283185307f/6-1.570796327f;points.push_back({radius*std::cos(a),radius*std::sin(a)});}for(auto p:points)circle(p[0],p[1],.2f);for(size_t i=0;i<points.size();++i)for(size_t j=i+1;j<points.size();++j)line(points[i][0],points[i][1],points[j][0],points[j][1]);}
 if(id==3){for(auto t:sriTriangles)triangle(float(t[0])*.68f,float(t[1])*.68f,float(t[2])*.68f);circle(0,0,.68f);circle(0,0,.025f);for(int petals:{8,16}){float base=petals==8?.71f:.85f,depth=petals==8?.12f:.1f;for(int i=0;i<petals;++i)for(int j=0;j<24;++j){auto p=[&](float u){float a=(i+u)*6.283185307f/petals,r=base+depth*std::sin(u*3.14159265f);return std::array<float,2>{r*std::cos(a),r*std::sin(a)};};auto a=p(j/24.f),b=p((j+1)/24.f);line(a[0],a[1],b[0],b[1],true);}}circle(0,0,.85f,true);circle(0,0,.97f,true);}
 if(id==5){circle(-.3f,0,.6f);circle(.3f,0,.6f);circle(0,0,1,true);}
 if(id==6){triangle(-.5f,1,.8660254f);triangle(.5f,-1,.8660254f);circle(0,0,1,true);}
 if(id==7)for(int i=0;i<18;++i){float a=i*6.283185307f/18;circle(.42f*std::cos(a),.42f*std::sin(a),.58f);}
 circle(0,0,1.08f,true);return out;
}
inline const Shape& shape(int id){static const std::array<Shape,8> shapes{build(0),build(1),build(2),build(3),build(4),build(5),build(6),build(7)};return shapes[std::clamp(id,0,7)];}
}
