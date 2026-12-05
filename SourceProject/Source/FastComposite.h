#pragma once
#include "CpuRenderPool.h"
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
// Full-frame opaque RGB sources require no placement buffer, luma key or mask.
// This hot path avoids Colour objects and per-pixel float conversion at 4K.
namespace fastcomposite {
inline bool rgb(juce::Image&destination,const juce::Image&source,float opacity,int mode){
 if(destination.getFormat()!=juce::Image::RGB||source.getFormat()!=juce::Image::RGB||destination.getBounds()!=source.getBounds())return false;
 if(opacity<=0)return true;
 juce::Image::BitmapData d(destination,juce::Image::BitmapData::readWrite),s(source,juce::Image::BitmapData::readOnly);
 if(d.pixelStride!=3||s.pixelStride!=3)return false;
 int alpha=std::clamp(int(std::lround(opacity*65536)),0,65536);
 cpurender::rows(d.height,[&](int first,int last){for(int y=first;y<last;++y){auto*out=d.getLinePointer(y);const auto*in=s.getLinePointer(y);int n=d.width*3;
 if(mode==0&&alpha==65536){std::memcpy(out,in,size_t(n));continue;}
 for(int i=0;i<n;++i){int a=out[i],b=in[i],target=b;switch(mode){case 1:target=std::min(255,a+b);break;case 2:target=255-((255-a)*(255-b)+127)/255;break;case 3:target=(a*b+127)/255;break;case 4:target=std::abs(a-b);break;default:break;}out[i]=juce::uint8(std::clamp((a*(65536-alpha)+target*alpha+32768)/65536,0,255));}
 }});return true;
}
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
