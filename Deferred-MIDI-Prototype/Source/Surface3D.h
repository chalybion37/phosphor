#pragma once
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>
#include <limits>
namespace surface3d {
struct Vec{float x=0,y=0,z=0;Vec operator+(Vec b)const{return {x+b.x,y+b.y,z+b.z};}Vec operator-(Vec b)const{return {x-b.x,y-b.y,z-b.z};}Vec operator*(float s)const{return {x*s,y*s,z*s};}};
inline float dot(Vec a,Vec b){return a.x*b.x+a.y*b.y+a.z*b.z;}inline Vec cross(Vec a,Vec b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}inline Vec normal(Vec a){return a*(1/std::sqrt(std::max(1.e-12f,dot(a,a))));}
inline float sat(float v){return std::clamp(v,0.f,1.f);}inline float smooth(float a,float b,float v){v=sat((v-a)/(b-a));return v*v*(3-2*v);}
struct View{double orbitSeconds=-1;bool enabled=false,orbitClockProvided=false;float x=.5f,y=.5f,z=.5f,yaw=.5f,pitch=.58f,roll=.5f,distance=.4f,depth=.45f,fov=.45f,spin=.5f,light=.28f,ambient=.35f;};
struct Camera{
 Vec eye,right,up,forward;float focal=1,cx=0,cy=0,scale=1;
 Camera(int w,int h,const View&v,float time,float zoom){float yaw=(v.yaw-.5f)*6.283185307f+(v.spin-.5f)*time*.6f,pitch=v.enabled?(10+v.pitch*72)*.01745329252f:1.5706963f,distance=2.8f+v.distance*4.4f;eye={std::sin(yaw)*std::cos(pitch)*distance,std::sin(pitch)*distance+.15f,std::cos(yaw)*std::cos(pitch)*distance};forward=normal(Vec{0,.15f,0}-eye);right=normal(cross(forward,{0,1,0}));up=normal(cross(right,forward));float roll=(v.roll-.5f)*6.283185307f;Vec a=right;right=a*std::cos(roll)+up*std::sin(roll);up=up*std::cos(roll)-a*std::sin(roll);focal=h*.5f/std::tan((35+v.fov*45)*.00872664626f);cx=w*.5f;cy=h*.52f;scale=zoom;}
 Vec camera(Vec p)const{Vec q=p*scale-eye;return {dot(q,right),dot(q,up),dot(q,forward)};}
};
struct Vertex{Vec p,n;std::array<float,3>color{};float alpha=1;};
class Raster{
 int w=0,h=0;std::vector<float>depth;
 static Vertex lerp(const Vertex&a,const Vertex&b,float t){Vertex v;v.p=a.p+(b.p-a.p)*t;v.n=a.n+(b.n-a.n)*t;v.alpha=a.alpha+(b.alpha-a.alpha)*t;for(int c=0;c<3;++c)v.color[c]=a.color[c]+(b.color[c]-a.color[c])*t;return v;}
public:
 void begin(int width,int height,std::vector<float>&target){w=width;h=height;target.assign(size_t(w)*h*3,0);depth.assign(size_t(w)*h,std::numeric_limits<float>::infinity());}
 template<class Shade>void triangle(Vertex a,Vertex b,Vertex c,const Camera&cam,std::vector<float>&target,Shade shade){std::array<Vertex,5>poly{},clipped{};poly[0]=a;poly[1]=b;poly[2]=c;int count=3,out=0;for(int i=0;i<count;++i){const auto&v=poly[i];const auto&next=poly[(i+1)%count];float z=cam.camera(v.p).z,nz=cam.camera(next.p).z;bool inside=z>=.08f,nextInside=nz>=.08f;if(inside)clipped[out++]=v;if(inside!=nextInside)clipped[out++]=lerp(v,next,(.08f-z)/(nz-z));}if(out<3)return;
  auto draw=[&](const Vertex&v0,const Vertex&v1,const Vertex&v2){auto p0=cam.camera(v0.p),p1=cam.camera(v1.p),p2=cam.camera(v2.p);std::array<Vec,3>q{p0,p1,p2};for(auto&p:q){p.x=cam.cx+p.x*cam.focal/p.z;p.y=cam.cy-p.y*cam.focal/p.z;}float denominator=(q[1].y-q[2].y)*(q[0].x-q[2].x)+(q[2].x-q[1].x)*(q[0].y-q[2].y);if(!std::isfinite(denominator)||std::abs(denominator)<1e-6f)return;float minX=std::max(0.f,std::min({q[0].x,q[1].x,q[2].x})),maxX=std::min(float(w-1),std::max({q[0].x,q[1].x,q[2].x})),minY=std::max(0.f,std::min({q[0].y,q[1].y,q[2].y})),maxY=std::min(float(h-1),std::max({q[0].y,q[1].y,q[2].y}));if(minX>maxX||minY>maxY)return;
   for(int y=int(minY);y<=int(maxY);++y)for(int x=int(minX);x<=int(maxX);++x){float px=x+.5f,py=y+.5f,b0=((q[1].y-q[2].y)*(px-q[2].x)+(q[2].x-q[1].x)*(py-q[2].y))/denominator,b1=((q[2].y-q[0].y)*(px-q[2].x)+(q[0].x-q[2].x)*(py-q[2].y))/denominator,b2=1-b0-b1;if(b0<-.00001f||b1<-.00001f||b2<-.00001f)continue;float inv=b0/p0.z+b1/p1.z+b2/p2.z;if(inv<=0)continue;float z=1/inv;size_t k=size_t(y)*w+x;if(z>=depth[k])continue;b0=b0/p0.z*z;b1=b1/p1.z*z;b2=b2/p2.z*z;float alpha=v0.alpha*b0+v1.alpha*b1+v2.alpha*b2;if(alpha<.001f)continue;Vec pos=v0.p*b0+v1.p*b1+v2.p*b2,n=normal(v0.n*b0+v1.n*b1+v2.n*b2);std::array<float,3>color{};for(int ch=0;ch<3;++ch)color[ch]=v0.color[ch]*b0+v1.color[ch]*b1+v2.color[ch]*b2;auto lit=shade(pos,n,color);for(int ch=0;ch<3;++ch)target[k*3+ch]=std::max(0.f,lit[ch])*sat(alpha);depth[k]=z;}
  };for(int i=1;i+1<out;++i)draw(clipped[0],clipped[i],clipped[i+1]);
 }
};
class SceneView{
 Raster raster;std::vector<Vertex>vertices;std::vector<float>result,heights,smoothed;
public:
 void render(std::vector<float>&image,int w,int h,const View&view,float time,float zoom){if(!view.enabled)return;Camera camera(w,h,view,time,zoom);int nx=std::clamp(w/5,48,144),ny=std::clamp(h/5,64,224);vertices.resize(size_t(nx+1)*(ny+1));float width=2.4f,length=width*h/w;auto sample=[&](float u,float v,int c){float x=sat(u)*(w-1),y=sat(v)*(h-1);int ix=int(x),iy=int(y),xx=std::min(w-1,ix+1),yy=std::min(h-1,iy+1);float fx=x-ix,fy=y-iy;return image[(size_t(iy)*w+ix)*3+c]*(1-fx)*(1-fy)+image[(size_t(iy)*w+xx)*3+c]*fx*(1-fy)+image[(size_t(yy)*w+ix)*3+c]*(1-fx)*fy+image[(size_t(yy)*w+xx)*3+c]*fx*fy;};
  heights.resize(vertices.size());smoothed.resize(vertices.size());for(int y=0;y<=ny;++y)for(int x=0;x<=nx;++x){float u=x/float(nx),v=y/float(ny);heights[size_t(y)*(nx+1)+x]=(sample(u,v,0)*.2126f+sample(u,v,1)*.7152f+sample(u,v,2)*.0722f)*view.depth*1.3f;}
  for(int pass=0;pass<2;++pass){for(int y=0;y<=ny;++y)for(int x=0;x<=nx;++x){float sum=0;for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx)sum+=heights[size_t(std::clamp(y+dy,0,ny))*(nx+1)+std::clamp(x+dx,0,nx)]*(dx==0?2:1)*(dy==0?2:1);smoothed[size_t(y)*(nx+1)+x]=sum/16;}heights.swap(smoothed);}
  for(int y=0;y<=ny;++y)for(int x=0;x<=nx;++x){float u=x/float(nx),v=y/float(ny);int xl=std::max(0,x-1),xr=std::min(nx,x+1),yl=std::max(0,y-1),yr=std::min(ny,y+1);auto&i=vertices[size_t(y)*(nx+1)+x];i.p={(u-.5f)*width,heights[size_t(y)*(nx+1)+x],(v-.5f)*length};i.n=normal({-(heights[size_t(y)*(nx+1)+xr]-heights[size_t(y)*(nx+1)+xl])/((xr-xl)*width/nx),1,-(heights[size_t(yr)*(nx+1)+x]-heights[size_t(yl)*(nx+1)+x])/((yr-yl)*length/ny)});i.color={u,v,0};i.alpha=1;}
  raster.begin(w,h,result);Vec light=normal({std::cos(view.light*6.2831853f),1,std::sin(view.light*6.2831853f)});auto shade=[&](Vec,Vec n,std::array<float,3>uv){std::array<float,3>color{sample(uv[0],uv[1],0),sample(uv[0],uv[1],1),sample(uv[0],uv[1],2)};float diffuse=.8f+view.ambient*.4f+.25f*std::max(0.f,dot(n,light));for(auto&v:color)v*=diffuse;return color;};for(int y=0;y<ny;++y)for(int x=0;x<nx;++x){int i=y*(nx+1)+x;raster.triangle(vertices[i],vertices[i+1],vertices[i+nx+2],camera,result,shade);raster.triangle(vertices[i],vertices[i+nx+2],vertices[i+nx+1],camera,result,shade);}image.swap(result);
 }
};
}
