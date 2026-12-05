#pragma once
#include "FastPixels.h"
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
namespace glamour {
struct Settings{float amount=0,softness=.5f,halo=.5f,warmth=.2f,crtProgress=0,crtDuration=1;double crtStart=-1;bool crtReverse=false;
 float crtRawAt(double time)const{return crtStart>=0?(time<crtStart?0:float(std::clamp((time-crtStart)/std::max(.1f,crtDuration),0.,1.))):crtProgress;}
 float crtAt(double time)const{float progress=crtRawAt(time);return crtReverse?1-progress:progress;}
 bool active(double time)const{return amount>0||crtAt(time)>0;}};
class Pass{std::vector<float>low,a,b,work;public:juce::Image apply(const juce::Image&source,const Settings&s){if(s.amount<=0)return source;int w=source.getWidth(),h=source.getHeight();float scale=std::min({1.f,360.f/std::min(w,h),2048.f/std::max(w,h)});int ww=std::max(1,int(w*scale)),hh=std::max(1,int(h*scale));low.resize(size_t(ww)*hh*3);juce::Image::BitmapData src(source,juce::Image::BitmapData::readOnly);cpurender::rows(hh,[&](int first,int end){for(int y=first;y<end;++y)for(int x=0;x<ww;++x){int left=x*w/ww,right=std::max(left+1,(x+1)*w/ww),top=y*h/hh,bottom=std::max(top+1,(y+1)*h/hh);float sum[3]{};for(int yy=top;yy<bottom;++yy){auto*row=src.getLinePointer(yy);for(int xx=left;xx<right;++xx){sum[0]+=row[xx*src.pixelStride+juce::PixelRGB::indexR];sum[1]+=row[xx*src.pixelStride+juce::PixelRGB::indexG];sum[2]+=row[xx*src.pixelStride+juce::PixelRGB::indexB];}}auto pos=(size_t(y)*ww+x)*3;float count=255.f*(right-left)*(bottom-top);for(int c=0;c<3;++c)low[pos+c]=sum[c]/count;}});int radius=1+int(s.softness*17);fastpixels::box(low,a,work,ww,hh,radius);fastpixels::box(a,b,work,ww,hh,radius);fastpixels::box(b,a,work,ww,hh,radius);juce::Image out(juce::Image::RGB,w,h,false,juce::SoftwareImageType{});juce::Image::BitmapData dst(out,juce::Image::BitmapData::writeOnly);cpurender::rows(h,[&](int first,int end){for(int y=first;y<end;++y){float fy=std::max(0.f,(y+.5f)*hh/h-.5f);int iy=std::min(hh-1,int(fy)),ny=std::min(hh-1,iy+1);fy-=iy;auto*in=src.getLinePointer(y);auto*row=dst.getLinePointer(y);for(int x=0;x<w;++x){float fx=std::max(0.f,(x+.5f)*ww/w-.5f);int ix=std::min(ww-1,int(fx)),nx=std::min(ww-1,ix+1);fx-=ix;auto aa=(size_t(iy)*ww+ix)*3,bb=(size_t(iy)*ww+nx)*3,cc=(size_t(ny)*ww+ix)*3,dd=(size_t(ny)*ww+nx)*3;for(int c=0;c<3;++c){int channel=c==0?juce::PixelRGB::indexR:c==1?juce::PixelRGB::indexG:juce::PixelRGB::indexB;float blur=((a[aa+c]*(1-fx)+a[bb+c]*fx)*(1-fy)+(a[cc+c]*(1-fx)+a[dd+c]*fx)*fy)*(c==0?1+s.warmth*.15f:c==1?1+s.warmth*.02f:1-s.warmth*.12f),original=in[x*src.pixelStride+channel]/255.f,base=original*(1-s.amount*.6f)+blur*s.amount*.6f,halo=std::max(0.f,blur-.03f)*s.halo*s.amount*1.6f;row[x*dst.pixelStride+channel]=juce::uint8(std::clamp(1-(1-base)*(1-std::min(1.f,halo)),0.f,1.f)*255+.5f);}}}});return out;}};
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
