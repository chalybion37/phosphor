#pragma once
#include "SacredGeometry.h"
namespace symbolpacks055 {
inline void path(sacred::Shape&s,std::initializer_list<std::array<float,2>>p){auto a=*p.begin();for(auto i=p.begin()+1;i!=p.end();++i){s.push_back({a[0],a[1],(*i)[0],(*i)[1]});a=*i;}}
inline sacred::Shape pigpen(int index){sacred::Shape s;int n=index%9;if(index<18){bool top=n>=3,bottom=n<6,left=n%3!=0,right=n%3!=2; // Grid cell walls match the supplied reference.
 if(top)s.push_back({-.65f,.65f,.65f,.65f});if(bottom)s.push_back({-.65f,-.65f,.65f,-.65f});if(left)s.push_back({-.65f,-.65f,-.65f,.65f});if(right)s.push_back({.65f,-.65f,.65f,.65f});}
 else{int q=(index-18)%4;if(q==0)path(s,{{-.65f,.4f},{0,-.3f},{.65f,.4f}});if(q==1)path(s,{{-.4f,.65f},{.3f,0},{-.4f,-.65f}});if(q==2)path(s,{{.4f,.65f},{-.3f,0},{.4f,-.65f}});if(q==3)path(s,{{-.65f,-.4f},{0,.3f},{.65f,-.4f}});}
 if((index>=9&&index<18)||index>=22){float x=0,y=0;if(index>=22){int q=(index-22)%4;if(q==0)y=.12f;if(q==1)x=-.12f;if(q==2)x=.12f;if(q==3)y=-.12f;}for(int i=0;i<24;++i){float a=i*6.283185307f/24,b=(i+1)*6.283185307f/24;s.push_back({x+.095f*std::cos(a),y+.095f*std::sin(a),x+.095f*std::cos(b),y+.095f*std::sin(b)});}for(int k=-2;k<=2;++k){float yy=k*.035f,dx=std::sqrt(std::max(0.f,.095f*.095f-yy*yy));s.push_back({x-dx,y+yy,x+dx,y+yy,false,.04f});}}return s;}
inline sacred::Shape rune(int n){sacred::Shape s;auto add=[&](std::initializer_list<std::array<float,2>>p){path(s,p);};switch(n){
case 0:add({{-.5f,-.8f},{-.5f,.8f},{.45f,.55f},{.45f,-.8f}});break;
case 1:add({{0,.8f},{-.5f,.2f},{.5f,-.8f}});add({{0,.8f},{.5f,.2f},{-.5f,-.8f}});break;
case 2:add({{-.35f,-.8f},{-.35f,.8f},{.45f,.3f}});add({{-.35f,.3f},{.45f,-.1f}});break;
case 3:add({{-.55f,.8f},{.55f,-.8f}});add({{.55f,.8f},{-.55f,-.8f}});break;
case 4:add({{-.5f,-.8f},{-.5f,.8f},{.5f,0},{.5f,.8f},{.5f,-.8f}});add({{.5f,.8f},{-.5f,0}});break;
case 5:add({{0,-.8f},{0,.8f}});add({{-.55f,.7f},{0,.1f},{.55f,.7f}});break;
case 6:add({{.45f,.35f},{0,.8f},{0,-.8f},{-.45f,-.35f}});break;
case 7:add({{0,.8f},{.5f,0},{0,-.8f},{-.5f,0},{0,.8f}});break;
case 8:add({{0,-.8f},{0,.8f}});add({{-.55f,.45f},{.55f,-.3f}});break;
case 9:add({{-.45f,.8f},{-.45f,-.8f},{.45f,-.4f},{.1f,0}});add({{-.45f,.8f},{.45f,.4f},{.1f,0}});break;
case 10:add({{0,-.8f},{0,.8f}});add({{-.5f,.25f},{0,.8f},{.5f,.25f}});break;
case 11:add({{.45f,.7f},{-.45f,0},{.45f,-.7f}});break;
case 12:add({{-.5f,.2f},{-.1f,.7f},{.3f,.4f}});add({{.5f,-.2f},{.1f,-.7f},{-.3f,-.4f}});break;
case 13:add({{-.4f,-.8f},{-.4f,.8f},{.5f,.35f},{-.4f,0}});break;
case 14:add({{-.35f,-.8f},{-.35f,.8f}});add({{-.35f,.3f},{.45f,.8f}});add({{-.35f,-.1f},{.45f,.4f}});break;
case 15:add({{-.4f,-.8f},{-.4f,.8f},{.5f,.35f},{-.4f,0},{.5f,-.8f}});break;
case 16:add({{-.45f,-.8f},{-.45f,.8f}});add({{.45f,-.8f},{.45f,.8f}});add({{-.45f,.45f},{.45f,-.35f}});break;
case 17:add({{-.25f,-.8f},{-.25f,.8f},{.5f,.3f}});break;
case 18:add({{-.5f,-.8f},{-.5f,.8f},{0,.1f},{.5f,.8f},{.5f,-.8f}});break;
case 19:add({{-.4f,-.8f},{-.4f,.8f},{.5f,.4f},{-.4f,0},{.5f,-.4f},{-.4f,-.8f}});break;
case 20:add({{.45f,.8f},{-.4f,.15f},{.35f,.15f},{-.45f,-.8f}});break;
case 21:add({{0,-.8f},{0,.8f}});break;
case 22:add({{-.5f,.8f},{-.5f,-.8f},{.5f,.8f},{.5f,-.8f},{-.5f,.8f}});break;
case 23:add({{-.35f,-.8f},{-.35f,.8f}});add({{-.35f,.55f},{.5f,0},{-.35f,-.4f}});break;
}return s;}
inline sacred::Shape bindRune(int n){sacred::Shape s;auto add=[&](std::initializer_list<std::array<float,2>>p){path(s,p);};auto stem=[&](float x=0){add({{x,-.85f},{x,.85f}});};auto diamond=[&](float x,float y,float r){add({{x,y+r},{x+r,y},{x,y-r},{x-r,y},{x,y+r}});};switch(n){
case 0:stem();add({{-.6f,.3f},{0,.75f},{.6f,.2f},{0,-.15f},{.6f,-.7f}});add({{-.5f,0},{0,.35f}});break;
case 1:stem();add({{0,.85f},{.4f,.4f}});add({{0,-.85f},{-.35f,-.45f}});add({{0,0},{-.6f,.35f},{-.6f,-.35f},{0,0},{.6f,.35f},{.6f,-.35f},{0,0}});break;
case 2:stem(-.45f);stem(.45f);add({{-.45f,.8f},{.45f,-.1f},{-.45f,-.55f}});add({{-.45f,.25f},{.45f,.8f}});break;
case 3:stem();add({{-.55f,.4f},{.55f,.8f}});add({{-.55f,-.15f},{0,.35f}});add({{0,0},{.55f,-.4f},{0,-.85f}});break;
case 4:stem();add({{0,.8f},{.6f,.15f},{-.55f,-.6f}});add({{-.55f,.2f},{.55f,-.55f}});break;
case 5:stem();add({{0,.85f},{.55f,.25f}});add({{0,.15f},{-.6f,-.25f},{0,-.85f},{.55f,-.4f},{0,.15f}});break;
case 6:stem();for(float y:{.85f,.4f,-.05f})add({{-.5f,y-.45f},{0,y},{.5f,y-.45f}});diamond(0,-.45f,.45f);break;
case 7:stem();add({{-.55f,.3f},{0,.85f},{.55f,.3f}});add({{-.5f,-.3f},{0,.2f},{.5f,-.35f},{.5f,-.8f}});break;
case 8:stem();add({{-.55f,.45f},{.55f,.7f}});add({{-.55f,.1f},{.55f,.35f}});diamond(0,-.4f,.55f);break;
case 9:stem(-.35f);stem(.45f);add({{-.85f,.1f},{-.35f,.55f},{.45f,.15f},{1.f,.65f}});diamond(-.35f,-.4f,.45f);break;
case 10:stem();diamond(0,.25f,.6f);add({{-.65f,-.8f},{0,-.25f},{.65f,-.8f}});break;
case 11:stem();add({{-.75f,.55f},{.65f,-.75f}});add({{-.7f,-.65f},{.55f,.55f},{.95f,.1f}});add({{.4f,.4f},{.75f,-.1f}});break;
case 12:stem();add({{-.55f,-.25f},{.5f,.7f}});add({{0,.45f},{.45f,.9f}});add({{-.6f,-.8f},{.65f,.1f}});break;
case 13:stem();add({{-.6f,.3f},{0,.65f},{.6f,.1f},{0,-.4f}});add({{-.5f,-.15f},{0,.15f}});break;
case 14:stem();add({{0,.85f},{.65f,.2f},{0,-.2f},{.65f,-.75f}});add({{-.65f,.2f},{0,-.35f}});break;
case 15:stem(-.4f);diamond(-.4f,0,.35f);add({{-.4f,.85f},{.25f,.5f},{.8f,.9f}});add({{-.4f,-.85f},{.2f,-.6f},{.8f,-.85f}});break;
case 16:stem();add({{-.7f,.8f},{.7f,-.2f},{0,-.65f},{-.7f,-.05f},{.7f,.8f}});add({{-.7f,-.8f},{.7f,-.3f}});break;
case 17:stem();add({{-.7f,.6f},{.7f,-.65f}});add({{-.7f,-.65f},{.7f,.6f}});break;
}return s;}
}
