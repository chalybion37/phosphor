#pragma once
#include "SacredGeometry.h"
namespace sacredadditions {
inline sacred::Shape spiral(float turns=3,float inner=.04f,bool clockwise=false){sacred::Shape out;int count=std::clamp(int(std::ceil(turns*128)),32,2048);for(int i=0;i<count;++i){auto point=[&](int k){float u=float(k)/count,r=.9f*(inner+(1-inner)*u),a=(clockwise?-1:1)*6.28318530718f*turns*u;return std::array<float,2>{r*std::cos(a),r*std::sin(a)};};auto a=point(i),b=point(i+1);out.push_back({a[0],a[1],b[0],b[1]});}return out;}
inline sacred::Shape yinYang(){sacred::Shape out;auto arc=[&](float x,float y,float r,float start,float end,int n){for(int i=0;i<n;++i){float a=start+(end-start)*i/n,b=start+(end-start)*(i+1)/n;out.push_back({x+r*std::cos(a),y+r*std::sin(a),x+r*std::cos(b),y+r*std::sin(b)});}};constexpr float pi=3.14159265359f;arc(0,0,.9f,0,2*pi,256);arc(0,.45f,.45f,-pi*.5f,pi*.5f,80);arc(0,-.45f,.45f,pi*.5f,pi*1.5f,80);arc(0,.45f,.105f,0,2*pi,48);arc(0,-.45f,.105f,0,2*pi,48);return out;}
// Vector outlines adapted from AnonMoos's public-domain nine-crossing knot.
// Source and dedication are recorded in Assets/Sacred-symbols-NOTICE.txt.
inline sacred::Shape eternalKnot(){sacred::Shape out;auto line=[&](float x,float y,float xx,float yy){out.push_back({(x-18)*.05f,(y-18)*.05f,(xx-18)*.05f,(yy-18)*.05f});};auto polygon=[&](std::initializer_list<std::array<float,2>>p){auto a=*p.begin(),first=a;for(auto i=p.begin()+1;i!=p.end();++i){line(a[0],a[1],(*i)[0],(*i)[1]);a=*i;}line(a[0],a[1],first[0],first[1]);};
 polygon({{27,12},{25,12},{25,24},{27,24}});polygon({{24,17},{12,17},{12,19},{24,19}});
 polygon({{16,25},{3,25},{3,19},{8,19},{8,17},{1,17},{1,27},{16,27}});
 polygon({{27,1},{17,1},{17,16},{19,16},{19,3},{25,3},{25,8},{27,8}});
 polygon({{11,12},{9,12},{9,24},{11,24}});
 polygon({{16,9},{3,9},{3,3},{9,3},{9,8},{11,8},{11,1},{1,1},{1,11},{16,11}});
 polygon({{35,25},{20,25},{20,27},{33,27},{33,33},{27,33},{27,28},{25,28},{25,35},{35,35}});
 polygon({{19,20},{17,20},{17,33},{11,33},{11,28},{9,28},{9,35},{19,35}});
 polygon({{35,9},{20,9},{20,11},{33,11},{33,17},{28,17},{28,19},{35,19}});
 const float horizontal[][2]={{7.75,7.75},{7.75,12.25},{7.75,23.75},{7.75,28.25},{15.75,15.75},{15.75,20.25},{23.75,7.75},{23.75,12.25},{23.75,23.75},{23.75,28.25}};for(auto&p:horizontal)line(p[0],p[1],p[0]+4.5f,p[1]);const float vertical[][2]={{7.75,15.75},{12.25,15.75},{15.75,7.75},{20.25,7.75},{15.75,23.75},{20.25,23.75},{23.75,15.75},{28.25,15.75}};for(auto&p:vertical)line(p[0],p[1],p[0],p[1]+4.5f);return out;}
}
