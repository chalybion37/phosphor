#pragma once
#include "MagneticField.h"
namespace magnetic {
// Diagnostic gizmos, deliberately drawn in front of the fluid and outside feedback.
inline void overlay(std::vector<float>&pixels,int w,int h,const Settings&s,const surface3d::View&view,float time,float zoom){if(!s.enabled||!s.overlay)return;Rig rig(s);surface3d::Camera camera(w,h,view,time,zoom);
 auto project=[&](Vec p){auto q=camera.camera(p);if(q.z<=.08f)return std::array<float,3>{0,0,0};return std::array<float,3>{camera.cx+q.x*camera.focal/q.z,camera.cy-q.y*camera.focal/q.z,1};};
 auto point=[&](int x,int y,std::array<float,3>color){if(x<0||y<0||x>=w||y>=h)return;for(int c=0;c<3;++c){auto&i=pixels[(size_t(y)*w+x)*3+c];i=i*.2f+color[c]*.8f;}};
 auto line=[&](auto a,auto b,std::array<float,3>color){if(!a[2]||!b[2])return;float dx=b[0]-a[0],dy=b[1]-a[1];int n=std::min(w+h,int(std::max(std::abs(dx),std::abs(dy)))+1);for(int i=0;i<=n;++i){float t=i/float(std::max(1,n));point(int(a[0]+dx*t),int(a[1]+dy*t),color);}};
 for(int j=-5;j<=5;++j)for(int i=-3;i<=3;++i){Vec p{i*.36f,.1f,j*.36f};auto b=rig.sample(p).b;float length=std::sqrt(dot(b,b));if(length<1e-7f)continue;Vec direction=b*(1/length),end=p+direction*.19f;auto a=project(p),e=project(end);std::array<float,3>color{.1f,.65f,.7f};line(a,e,color);if(a[2]&&e[2]){float dx=e[0]-a[0],dy=e[1]-a[1],d=std::hypot(dx,dy);if(d>1){dx/=d;dy/=d;float size=std::max(3.f,w/160.f);line(e,std::array<float,3>{e[0]-size*dx+size*.5f*dy,e[1]-size*dy-size*.5f*dx,1},color);line(e,std::array<float,3>{e[0]-size*dx-size*.5f*dy,e[1]-size*dy+size*.5f*dx,1},color);}}}
 const unsigned glyphs[]={0x5f6f,0x7bae,0x7247,0x6b6e,0x5b6d,0x73e7}; // compact labels use explicit 3x5 rows below
 (void)glyphs;const char*letters[]={"010101111101101","110101110101110","011100100100011","110101101101110","101111111111101","011100010001110"};
 auto label=[&](auto p,int letter,std::array<float,3>c,int offset){if(!p[2])return;int scale=std::max(1,w/400);const char*bits=letters[letter];for(int y=0;y<5;++y)for(int x=0;x<3;++x)if(bits[y*3+x]=='1')for(int yy=0;yy<scale;++yy)for(int xx=0;xx<scale;++xx)point(int(p[0])+offset+x*scale+xx,int(p[1])-2*scale+y*scale+yy,c);};
 for(int i=0;i<4;++i){auto&d=rig.magnets[i];if(!d.enabled)continue;float sign=s.poles[i].strength>=.5f?1.f:-1.f;auto n=project(d.center+d.axis*(d.length*.5f*sign)),south=project(d.center-d.axis*(d.length*.5f*sign));line(n,south,{.55f,.6f,.65f});for(int side=0;side<2;++side){auto p=side?south:n;std::array<float,3>c=side?std::array<float,3>{.25f,.55f,1}:std::array<float,3>{1,.25f,.25f};if(!p[2])continue;int radius=std::max(3,w/180);for(int y=-radius;y<=radius;++y)for(int x=-radius;x<=radius;++x)if(x*x+y*y<=radius*radius)point(int(p[0])+x,int(p[1])+y,c);label(p,i,c,radius+3);label(p,side?5:4,c,radius+7+std::max(1,w/400)*3);}}
}
}
