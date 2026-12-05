#pragma once
#include "CpuRenderPool.h"
#include "Scanlines.h"
#include <vector>
#include <array>
#include <algorithm>
#include <cmath>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
#if defined(__GNUC__) && !defined(__clang__)
#define PHOSPHOR_PIXEL_LOOP __attribute__((optimize("O3")))
#else
#define PHOSPHOR_PIXEL_LOOP
#endif
namespace fastpixels {
// All callers use finite raster coordinates bounded by the image dimensions.
// Avoid platform libm floor calls in per-pixel loops while retaining exact floors.
inline int rasterFloor(float value){int i=int(value);return i-(float(i)>value);}
template<class State>inline void history(std::vector<float>&next,const std::vector<float>&previous,int w,int h,const State&s,float dt,float decay,float ca,float sa,float zoom){
 cpurender::rows(h,[&](int first,int last){for(int y=first;y<last;++y)for(int x=0;x<w;++x){float dx=(x-w*.5f)/zoom,dy=(y-h*.5f)/zoom,px=ca*dx-sa*dy+w*.5f,py=sa*dx+ca*dy+h*.5f;int xx=rasterFloor(px),yy=rasterFloor(py);float fx=px-xx,fy=py-yy;size_t i=(size_t(y)*w+x)*3;
 for(int k=0;k<3;++k){float prev=0;if(xx>=0&&yy>=0&&xx<w-1&&yy<h-1){size_t a=(size_t(yy)*w+xx)*3+k;prev=previous[a]*(1-fx)*(1-fy)+previous[a+3]*fx*(1-fy)+previous[a+w*3]*(1-fx)*fy+previous[a+w*3+3]*fx*fy;}next[i+k]=std::clamp((s.scene==6||s.scene==7)?next[i+k]*(1-(dt<=0?0:s.trails*.65f))+prev*(dt<=0?0:s.trails*.65f):next[i+k]+prev*decay*(1-std::clamp(next[i+k],0.f,1.f)),0.f,1.f);}
 }});
}
template<class Pixel>inline void emit(const std::vector<float>&output,int w,int h,Pixel put){for(int y=0;y<h;++y)for(int x=0;x<w;++x){size_t i=(size_t(y)*w+x)*3;put(x,y,int(output[i]*255),int(output[i+1]*255),int(output[i+2]*255));}}
inline void clampFrame(std::vector<float>&pixels){cpurender::rows(int(pixels.size()/3),[&](int first,int last){for(size_t i=size_t(first)*3;i<size_t(last)*3;++i)pixels[i]=std::clamp(pixels[i],0.f,1.f);});}
inline void boxSerial(const std::vector<float>&in,std::vector<float>&out,std::vector<float>&work,int w,int h,int radius){out.resize(in.size());work.resize(in.size());float norm=1.f/(2*radius+1);for(int y=0;y<h;++y)for(int c=0;c<3;++c){float sum=0;for(int x=0;x<=std::min(radius,w-1);++x)sum+=in[(size_t(y)*w+x)*3+c];for(int x=0;x<w;++x){work[(size_t(y)*w+x)*3+c]=sum*norm;if(x-radius>=0)sum-=in[(size_t(y)*w+x-radius)*3+c];if(x+radius+1<w)sum+=in[(size_t(y)*w+x+radius+1)*3+c];}}for(int x=0;x<w;++x)for(int c=0;c<3;++c){float sum=0;for(int y=0;y<=std::min(radius,h-1);++y)sum+=work[(size_t(y)*w+x)*3+c];for(int y=0;y<h;++y){out[(size_t(y)*w+x)*3+c]=sum*norm;if(y-radius>=0)sum-=work[(size_t(y-radius)*w+x)*3+c];if(y+radius+1<h)sum+=work[(size_t(y+radius+1)*w+x)*3+c];}}}
// Only the glow is reduced. The original line raster always stays at canvas resolution.
inline void glowSerial(const std::vector<float>&in,std::vector<float>&out,int w,int h,int radius){int divisor=std::max(1,(std::min(w,h)+539)/540),ww=(w+divisor-1)/divisor,hh=(h+divisor-1)/divisor;std::vector<float>small(size_t(ww)*hh*3),a,b,work;for(int y=0;y<hh;++y)for(int x=0;x<ww;++x){int right=std::min(w,(x+1)*divisor),bottom=std::min(h,(y+1)*divisor),count=(right-x*divisor)*(bottom-y*divisor);float r=0,g=0,bl=0;for(int yy=y*divisor;yy<bottom;++yy)for(int xx=x*divisor;xx<right;++xx){auto i=(size_t(yy)*w+xx)*3;r+=in[i];g+=in[i+1];bl+=in[i+2];}auto i=(size_t(y)*ww+x)*3;small[i]=r/count;small[i+1]=g/count;small[i+2]=bl/count;}int rr=std::max(1,int(std::lround(float(radius)/divisor)));boxSerial(small,a,work,ww,hh,rr);boxSerial(a,b,work,ww,hh,rr);boxSerial(b,a,work,ww,hh,rr);out.resize(in.size());for(int y=0;y<h;++y){float fy=std::max(0.f,(y+.5f)/divisor-.5f);int iy=std::min(hh-1,int(fy)),ny=std::min(hh-1,iy+1);fy-=iy;for(int x=0;x<w;++x){float fx=std::max(0.f,(x+.5f)/divisor-.5f);int ix=std::min(ww-1,int(fx)),nx=std::min(ww-1,ix+1);fx-=ix;auto i=(size_t(y)*w+x)*3,aa=(size_t(iy)*ww+ix)*3,bb=(size_t(iy)*ww+nx)*3,cc=(size_t(ny)*ww+ix)*3,dd=(size_t(ny)*ww+nx)*3;for(int c=0;c<3;++c)out[i+c]=(a[aa+c]*(1-fx)+a[bb+c]*fx)*(1-fy)+(a[cc+c]*(1-fx)+a[dd+c]*fx)*fy;}}}
inline void box(const std::vector<float>&in,std::vector<float>&out,std::vector<float>&work,int w,int h,int radius){
 out.resize(in.size());work.resize(in.size());float norm=1.f/(2*radius+1);
 cpurender::rows(h,[&](int first,int last) PHOSPHOR_PIXEL_LOOP {for(int y=first;y<last;++y){
  float sum[3]{};for(int x=0;x<=std::min(radius,w-1);++x)for(int c=0;c<3;++c)sum[c]+=in[(size_t(y)*w+x)*3+c];
  for(int x=0;x<w;++x){size_t i=(size_t(y)*w+x)*3;for(int c=0;c<3;++c){work[i+c]=sum[c]*norm;if(x-radius>=0)sum[c]-=in[i-size_t(radius)*3+c];if(x+radius+1<w)sum[c]+=in[i+size_t(radius+1)*3+c];}}
 }});
 cpurender::rows(w,[&](int first,int last) PHOSPHOR_PIXEL_LOOP {for(int x=first;x<last;++x){
  float sum[3]{};for(int y=0;y<=std::min(radius,h-1);++y)for(int c=0;c<3;++c)sum[c]+=work[(size_t(y)*w+x)*3+c];
  for(int y=0;y<h;++y){size_t i=(size_t(y)*w+x)*3;for(int c=0;c<3;++c){out[i+c]=sum[c]*norm;if(y-radius>=0)sum[c]-=work[i-size_t(radius)*w*3+c];if(y+radius+1<h)sum[c]+=work[i+size_t(radius+1)*w*3+c];}}
 }});
}
// Only the glow is reduced. The original line raster always stays at canvas resolution.
inline void glow(const std::vector<float>&in,std::vector<float>&out,int w,int h,int radius){if(cpurender::requested<=1){glowSerial(in,out,w,h,radius);return;}int divisor=std::max(1,(std::min(w,h)+539)/540),ww=(w+divisor-1)/divisor,hh=(h+divisor-1)/divisor;std::vector<float>small(size_t(ww)*hh*3),a,b,work;cpurender::rows(hh,[&](int first,int last) PHOSPHOR_PIXEL_LOOP {for(int y=first;y<last;++y)for(int x=0;x<ww;++x){int right=std::min(w,(x+1)*divisor),bottom=std::min(h,(y+1)*divisor),count=(right-x*divisor)*(bottom-y*divisor);float r=0,g=0,bl=0;for(int yy=y*divisor;yy<bottom;++yy)for(int xx=x*divisor;xx<right;++xx){auto i=(size_t(yy)*w+xx)*3;r+=in[i];g+=in[i+1];bl+=in[i+2];}auto i=(size_t(y)*ww+x)*3;small[i]=r/count;small[i+1]=g/count;small[i+2]=bl/count;}});int rr=std::max(1,int(std::lround(float(radius)/divisor)));box(small,a,work,ww,hh,rr);box(a,b,work,ww,hh,rr);box(b,a,work,ww,hh,rr);out.resize(in.size());cpurender::rows(h,[&](int first,int last) PHOSPHOR_PIXEL_LOOP {for(int y=first;y<last;++y){float fy=std::max(0.f,(y+.5f)/divisor-.5f);int iy=std::min(hh-1,int(fy)),ny=std::min(hh-1,iy+1);fy-=iy;for(int x=0;x<w;++x){float fx=std::max(0.f,(x+.5f)/divisor-.5f);int ix=std::min(ww-1,int(fx)),nx=std::min(ww-1,ix+1);fx-=ix;auto i=(size_t(y)*w+x)*3,aa=(size_t(iy)*ww+ix)*3,bb=(size_t(iy)*ww+nx)*3,cc=(size_t(ny)*ww+ix)*3,dd=(size_t(ny)*ww+nx)*3;for(int c=0;c<3;++c)out[i+c]=(a[aa+c]*(1-fx)+a[bb+c]*fx)*(1-fy)+(a[cc+c]*(1-fx)+a[dd+c]*fx)*fy;}}});}
struct Tone {std::array<float,4097>values{};float exposure=-1,gain=1;void prepare(float amount){if(exposure==amount)return;exposure=amount;gain=std::exp2(-2+6*amount);for(int i=0;i<=4096;++i)values[i]=1-std::exp(-(i/256.f)*gain);}float at(float hi)const{if(hi>=16)return 1-std::exp(-hi*gain);float index=std::max(0.f,hi)*256;int i=int(index);float f=index-i;return values[i]*(1-f)+values[i+1]*f;}};
// Common no-spatial-warp path: integer neighbors, shared RGB sampling, cached exposure.
template<class State>inline void post(const std::vector<float>&in,const std::vector<float>&glow,std::vector<float>&out,int w,int h,const State&s,float time,Tone&tone,const std::vector<float>*core=nullptr){tone.prepare(s.sceneExposure);out.resize(in.size());float gg=s.phosphorGlow>.001f?s.phosphorGlow*3.5f:0,illum=s.sceneIllumination*.18f,bloom=s.fxBloom*.6f,invw=1.f/w,invh=1.f/h;int ir=std::max(2,w/90),br=std::max(2,w/180);auto at=[&](int x,int y,int c){return x<0||y<0||x>=w-1||y>=h-1?0.f:in[(size_t(y)*w+x)*3+c];};cpurender::rows(h,[&](int first,int last){for(int y=first;y<last;++y){float dy=(y-h*.5f)*invh,scan=scanlines::factor(s.fxScan,s.scanSpacing,s.scanWidth,y,w,h);for(int x=0;x<w;++x){size_t i=(size_t(y)*w+x)*3;float noise=0;if(s.fxGrain>0){uint32_t hash=uint32_t(x)*374761393u+uint32_t(y)*668265263u+uint32_t(time*30)*1274126177u;hash=(hash^(hash>>13))*1274126177u;noise=(float(hash&65535)/65535-.5f)*s.fxGrain*.12f;}float dx=(x-w*.5f)*invw,scale=(1-s.fxVignette*std::min(1.f,(dx*dx+dy*dy)*2))*scan;float colors[3];for(int c=0;c<3;++c){float v=in[i+c]-(core?std::clamp((*core)[i+c],0.f,1.f):0.f);if(gg>0)v+=glow[i+c]*gg;if(illum>0)v+=(at(x-ir,y,c)+at(x+ir,y,c)+at(x,y-ir,c)+at(x,y+ir,c))*illum;if(bloom>0)v+=std::max(0.f,(at(x-br,y-br,c)+at(x+br,y-br,c)+at(x-br,y+br,c)+at(x+br,y+br,c))*.25f-.25f)*bloom;colors[c]=std::max(0.f,(v+noise)*scale);}float r=colors[0],g=colors[1],b=colors[2],hi=std::max({r,g,b});if(hi<=0){out[i]=out[i+1]=out[i+2]=0;continue;}float lo=std::min({r,g,b}),delta=hi-lo,raw=s.hue;if(delta>.00001f){if(hi==r)raw=(g-b)/delta/6;else if(hi==g)raw=((b-r)/delta+2)/6;else raw=((r-g)/delta+4)/6;}float offset=raw-s.hue;offset-=float(rasterFloor(offset+.5f));float hue=s.hue+offset*s.paletteSpread;hue-=float(rasterFloor(hue));float sat=(hi>.00001f?delta/hi:0)*s.sceneSat,bright=tone.at(hi)*s.sceneBright,chroma=bright*sat,base=bright-chroma,h6=hue*6;int sector=int(h6);float f=h6-sector,secondary=chroma*(sector%2?1-f:f),rr=0,gr=0,bl=0;switch(sector){case 0:rr=chroma;gr=secondary;break;case 1:rr=secondary;gr=chroma;break;case 2:gr=chroma;bl=secondary;break;case 3:gr=secondary;bl=chroma;break;case 4:rr=secondary;bl=chroma;break;default:rr=chroma;bl=secondary;}out[i]=std::clamp(rr+base,0.f,1.f);out[i+1]=std::clamp(gr+base,0.f,1.f);out[i+2]=std::clamp(bl+base,0.f,1.f);}}});}
}
#undef PHOSPHOR_PIXEL_LOOP
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
