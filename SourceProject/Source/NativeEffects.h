#pragma once
#include "CpuRenderPool.h"
// One native-resolution distortion pass after sharp lines and bounded-size history.
// Trigonometry is evaluated per row/column rather than per pixel/channel.
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
namespace nativeeffects {
template<class State>juce::Image apply(const juce::Image& input,const State&s,float time){
 bool spatial=s.fxGlitch>0||s.fxRGB>0||s.fxWarp>0||s.fxMirror>0;
 if(!spatial&&s.apertureAmount<=0)return input;
 int w=input.getWidth(),h=input.getHeight();if(w<2||h<2)return input;
 juce::Image result(juce::Image::RGB,w,h,false,juce::SoftwareImageType{});
 juce::Image::BitmapData src(input,juce::Image::BitmapData::readOnly),dst(result,juce::Image::BitmapData::writeOnly);
 // Reference-space frequencies remain consistent across preview, 1080p and 4K/8K.
 float reference=1080.f/std::min(w,h);std::vector<float> vertical(w),radialX(w);
 for(int x=0;x<w;++x){vertical[x]=s.fxWarp>0?std::cos(x*reference*.017f-time)*h*.018f*s.fxWarp:0;float r=(x-w*.5f)/std::min(w,h);radialX[x]=r*r;}
 auto sample=[&](float x,float y,int c){if(x<0||y<0||x>w-1||y>h-1)return 0;int ix=int(x),iy=int(y),xx=std::min(w-1,ix+1),yy=std::min(h-1,iy+1);int fx=int((x-ix)*256),fy=int((y-iy)*256);auto*a=src.getLinePointer(iy);auto*b=src.getLinePointer(yy);int offset=c==0?juce::PixelRGB::indexR:c==1?juce::PixelRGB::indexG:juce::PixelRGB::indexB;
 int p=a[ix*src.pixelStride+offset]*(256-fx)+a[xx*src.pixelStride+offset]*fx,q=b[ix*src.pixelStride+offset]*(256-fx)+b[xx*src.pixelStride+offset]*fx;return (p*(256-fy)+q*fy+32768)>>16;};
 float shift=s.fxRGB*w*.018f;
 if(src.pixelStride==3&&s.fxWarp==0&&s.fxMirror==0&&s.fxGlitch==0){
  // Pure RGB split and aperture do not move between input rows. Cache exact
  // fixed-point horizontal samples once instead of resampling RGB in two axes.
  std::vector<uint32_t>red(w),blue(w);for(int x=0;x<w;++x)for(int c:{0,2}){float px=x+(c-1)*shift;uint32_t map=0xffffffffu;if(px>=0&&px<=w-1){int ix=int(px);map=(uint32_t(ix)<<8)|uint32_t(int((px-ix)*256));}(c==0?red[x]:blue[x])=map;}
  cpurender::rows(h,[&](int first,int last){for(int y=first;y<last;++y){auto*row=src.getLinePointer(y);auto*out=dst.getLinePointer(y);float ry=(y-h*.5f)/std::min(w,h);for(int x=0;x<w;++x){float aperture=1;if(s.apertureAmount>0){float r=std::sqrt(radialX[x]+ry*ry),f=std::clamp((r-s.apertureRadius+s.apertureSoftness)/s.apertureSoftness,0.f,1.f);aperture=1-s.apertureAmount*f*f*(3-2*f);}
   auto sampleX=[&](uint32_t map,int offset){if(map==0xffffffffu)return 0;int ix=int(map>>8),fx=int(map&255),xx=std::min(w-1,ix+1);return (row[ix*3+offset]*(256-fx)+row[xx*3+offset]*fx+128)>>8;};
   out[x*3+juce::PixelRGB::indexR]=juce::uint8(sampleX(red[x],juce::PixelRGB::indexR)*aperture);out[x*3+juce::PixelRGB::indexG]=juce::uint8(row[x*3+juce::PixelRGB::indexG]*aperture);out[x*3+juce::PixelRGB::indexB]=juce::uint8(sampleX(blue[x],juce::PixelRGB::indexB)*aperture);
  }}});return result;
 }

 cpurender::rows(h,[&](int first,int last){for(int y=first;y<last;++y){auto*out=dst.getLinePointer(y);uint32_t band=uint32_t(y*reference/(s.fxGlitch>.5f?12:38))*747796405u+uint32_t(time*11)*2891336453u;band=(band^(band>>16))*2246822519u;
 float jump=(band%100)<int(s.fxGlitch*35)?(float((band>>8)%200)/100-1)*w*.15f*s.fxGlitch:0;
 float rowWarp=s.fxWarp>0?std::sin(y*reference*.013f+time)*w*.035f*s.fxWarp:0,ry=(y-h*.5f)/std::min(w,h);
 for(int x=0;x<w;++x){float px=x+jump+rowWarp,py=y+vertical[x];if(s.fxMirror>0)px=px*(1-s.fxMirror)+(w*.5f+std::abs(px-w*.5f))*s.fxMirror;
 float aperture=1;if(s.apertureAmount>0){float r=std::sqrt(radialX[x]+ry*ry),f=std::clamp((r-s.apertureRadius+s.apertureSoftness)/s.apertureSoftness,0.f,1.f);aperture=1-s.apertureAmount*f*f*(3-2*f);}
 if(shift==0&&src.pixelStride==3){
 // Most spatial/curtain effects sample one position for all three channels.
 // Compute its bounds, neighbours and weights once, retaining fixed-point math.
 auto*pixel=out+x*dst.pixelStride;
 if(px<0||py<0||px>w-1||py>h-1){pixel[0]=pixel[1]=pixel[2]=0;continue;}
 int ix=int(px),iy=int(py),xx=std::min(w-1,ix+1),yy=std::min(h-1,iy+1),fx=int((px-ix)*256),fy=int((py-iy)*256);
 const auto*a=src.getLinePointer(iy)+ix*3;const auto*b=src.getLinePointer(yy)+ix*3;int delta=(xx-ix)*3;
 for(int c=0;c<3;++c){int p=a[c]*(256-fx)+a[delta+c]*fx,q=b[c]*(256-fx)+b[delta+c]*fx;int value=(p*(256-fy)+q*fy+32768)>>16;pixel[c]=juce::uint8(value*aperture);}
 }else if(src.pixelStride==3){
 // RGB separation samples three X positions, but shares Y and both row pointers.
 auto*pixel=out+x*dst.pixelStride;if(py<0||py>h-1){pixel[0]=pixel[1]=pixel[2]=0;continue;}
 int iy=int(py),yy=std::min(h-1,iy+1),fy=int((py-iy)*256);const auto*a=src.getLinePointer(iy);const auto*b=src.getLinePointer(yy);
 for(int c=0;c<3;++c){float sx=px+(c-1)*shift;int offset=c==0?juce::PixelRGB::indexR:c==1?juce::PixelRGB::indexG:juce::PixelRGB::indexB;if(sx<0||sx>w-1){pixel[offset]=0;continue;}int ix=int(sx),xx=std::min(w-1,ix+1),fx=int((sx-ix)*256);int p=a[ix*3+offset]*(256-fx)+a[xx*3+offset]*fx,q=b[ix*3+offset]*(256-fx)+b[xx*3+offset]*fx;pixel[offset]=juce::uint8(((p*(256-fy)+q*fy+32768)>>16)*aperture);}
 }else for(int c=0;c<3;++c){int value=sample(px+(c-1)*shift,py,c);out[x*dst.pixelStride+(c==0?juce::PixelRGB::indexR:c==1?juce::PixelRGB::indexG:juce::PixelRGB::indexB)]=juce::uint8(value*aperture);}
 }}});return result;
}
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
