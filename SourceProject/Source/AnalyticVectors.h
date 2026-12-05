#pragma once
// Experimental CPU line renderer. Not selected by the live renderer.
#include "NativeVectors.h"
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
namespace analyticvectors {
struct Segment {float x,y,dx,dy,invLength2,radius,top,bottom;};
struct Batch {size_t begin,end;juce::Colour ink;float top,bottom;};
inline juce::Image compose(const juce::Image&effects,VisualEngine&e,int w,int h){
 double start=juce::Time::getMillisecondCounterHiRes();
 juce::Image out(juce::Image::RGB,w,h,false,juce::SoftwareImageType{});nativevectors::scaleEffects(effects,out);
 e.vectorScaleMs=juce::Time::getMillisecondCounterHiRes()-start;start=juce::Time::getMillisecondCounterHiRes();
 std::vector<Segment>segments;std::vector<Batch>batches;segments.reserve(e.coreStrokes.size());batches.reserve(e.coreStrokes.size());
 fastpixels::Tone tone;tone.prepare(e.lastState.sceneExposure);float sx=float(w)/e.w,sy=float(h)/e.h,width=-1;juce::Colour previous;bool shadows=false;
 for(const auto&s:e.coreStrokes){auto ink=nativevectors::color(s.color,e.lastState,tone);for(auto c:s.color)shadows|=c<0;
  float stroke=std::max(.02f,s.width*std::min(sx,sy));if(stroke>=.25f)stroke=std::round(stroke*8)/8;
  if(batches.empty()||ink!=previous||std::abs(stroke-width)>.01f){batches.push_back({segments.size(),segments.size(),ink,float(h),0});previous=ink;width=stroke;}
  float x=s.x*sx,y=s.y*sy,dx=s.xx*sx-x,dy=s.yy*sy-y,rr=stroke*.5f,outer=rr+.5f;
  if(!std::isfinite(x+y+dx+dy+rr))continue;
  auto&batch=batches.back();float top=std::min(y,y+dy)-outer,bottom=std::max(y,y+dy)+outer;
  segments.push_back({x,y,dx,dy,dx*dx+dy*dy>1.e-12f?1.f/(dx*dx+dy*dy):0,rr,top,bottom});batch.end=segments.size();batch.top=std::min(batch.top,top);batch.bottom=std::max(batch.bottom,bottom);
 }
 juce::Image::BitmapData dest(out,juce::Image::BitmapData::readWrite);
 cpurender::rows(h,[&](int first,int last){
  std::vector<juce::PixelARGB>ink(size_t(w),juce::PixelARGB{});std::vector<float>coverage(w);std::vector<uint32_t>marks(size_t(w),0);std::vector<int>touched;touched.reserve(w);uint32_t stamp=0;
  for(int y=first;y<last;++y){auto*row=reinterpret_cast<juce::PixelRGB*>(dest.getLinePointer(y));for(int x=0;x<w;++x){if(shadows)ink[x].setARGB(255,row[x].getRed(),row[x].getGreen(),row[x].getBlue());else ink[x].setARGB(0,0,0,0);}float py=y+.5f;
   for(const auto&batch:batches){if(py<batch.top||py>batch.bottom||batch.ink.getAlpha()==0)continue;
    if(++stamp==0){std::fill(marks.begin(),marks.end(),0);++stamp;}touched.clear();
    for(size_t i=batch.begin;i<batch.end;++i){const auto&s=segments[i];if(py<s.top||py>s.bottom)continue;
     float outer=s.radius+.5f,a=0,b=1;if(std::abs(s.dy)>1.e-8f){a=(py-outer-s.y)/s.dy;b=(py+outer-s.y)/s.dy;if(a>b)std::swap(a,b);a=std::clamp(a,0.f,1.f);b=std::clamp(b,0.f,1.f);}
     float xa=s.x+s.dx*a,xb=s.x+s.dx*b;int lo=std::max(0,int(std::floor(std::min(xa,xb)-outer-.5f))),hi=std::min(w-1,int(std::ceil(std::max(xa,xb)+outer-.5f)));
     for(int x=lo;x<=hi;++x){float px=x+.5f,projection=std::clamp(((px-s.x)*s.dx+(py-s.y)*s.dy)*s.invLength2,0.f,1.f),dx=px-s.x-s.dx*projection,dy=py-s.y-s.dy*projection,d2=dx*dx+dy*dy;if(d2>=outer*outer)continue;
      float alpha=std::min(std::min(1.f,s.radius*2),outer-std::sqrt(d2));if(alpha<=0)continue;
      if(marks[x]!=stamp){marks[x]=stamp;coverage[x]=alpha;touched.push_back(x);}else coverage[x]=std::max(coverage[x],alpha);
     }
    }
    for(int x:touched){unsigned alpha=unsigned(coverage[x]*batch.ink.getAlpha()+.5f);juce::PixelARGB source;source.setARGB(juce::uint8(alpha),juce::uint8((batch.ink.getRed()*alpha+127)/255),juce::uint8((batch.ink.getGreen()*alpha+127)/255),juce::uint8((batch.ink.getBlue()*alpha+127)/255));ink[x].blend(source);}
   }
   for(int x=0;x<w;++x){auto a=ink[x];auto&b=row[x];if(shadows)b.setARGB(255,a.getRed(),a.getGreen(),a.getBlue());else if(a.getAlpha())b.setARGB(255,juce::uint8(b.getRed()+((255-b.getRed())*a.getRed()+127)/255),juce::uint8(b.getGreen()+((255-b.getGreen())*a.getGreen()+127)/255),juce::uint8(b.getBlue()+((255-b.getBlue())*a.getBlue()+127)/255));}
  }
 });
 e.vectorInkMs=juce::Time::getMillisecondCounterHiRes()-start;start=juce::Time::getMillisecondCounterHiRes();nativevectors::scan(out,e);e.vectorBlendMs=juce::Time::getMillisecondCounterHiRes()-start;return out;
}
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
