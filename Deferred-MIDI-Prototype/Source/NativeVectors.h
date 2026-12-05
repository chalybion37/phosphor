#pragma once
#include "CpuRenderPool.h"
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
namespace nativevectors {
inline void scaleEffects(const juce::Image&source,juce::Image&dest){
 juce::Image::BitmapData a(source,juce::Image::BitmapData::readOnly),b(dest,juce::Image::BitmapData::writeOnly);
 if(a.pixelStride!=3||b.pixelStride!=3){juce::Graphics g(dest);g.drawImage(source,dest.getBounds().toFloat());return;}
 std::vector<int>left(b.width),right(b.width),weights(b.width);for(int x=0;x<b.width;++x){float p=std::max(0.f,(x+.5f)*a.width/b.width-.5f);left[x]=std::min(a.width-1,int(p));right[x]=std::min(a.width-1,left[x]+1);weights[x]=int((p-left[x])*256);}
 cpurender::rows(b.height,[&](int first,int last){
 // Reuse horizontal interpolation while neighboring output rows sample the same
 // input rows. Each worker holds only two rows, retaining the original integer math.
 std::vector<uint16_t>topRow(size_t(b.width)*3),bottomRow(size_t(b.width)*3);int topKey=-1,bottomKey=-1;
 auto horizontal=[&](int row,std::vector<uint16_t>&cache){const auto*src=a.getLinePointer(row);for(int x=0;x<b.width;++x){int l=left[x]*3,r=right[x]*3,wx=weights[x];for(int c=0;c<3;++c)cache[size_t(x)*3+c]=uint16_t(src[l+c]*(256-wx)+src[r+c]*wx);}};
 for(int y=first;y<last;++y){float p=std::max(0.f,(y+.5f)*a.height/b.height-.5f);int top=std::min(a.height-1,int(p)),bottom=std::min(a.height-1,top+1),wy=int((p-top)*256);
 if(topKey!=top){if(bottomKey==top){topRow.swap(bottomRow);std::swap(topKey,bottomKey);}else{horizontal(top,topRow);topKey=top;}}
 const uint16_t*lower=topRow.data();if(bottom!=top){if(bottomKey!=bottom){horizontal(bottom,bottomRow);bottomKey=bottom;}lower=bottomRow.data();}
 auto*out=b.getLinePointer(y);for(int i=0;i<b.width*3;++i)out[i]=juce::uint8((int(topRow[i])*(256-wy)+int(lower[i])*wy+32768)>>16);
 }
 });
}

inline juce::Colour color(std::array<float,3>rgb,const VisualState&s,fastpixels::Tone&tone){float hi=std::max({rgb[0],rgb[1],rgb[2]});if(hi<=0)return juce::Colours::black.withAlpha(std::clamp(-std::min({rgb[0],rgb[1],rgb[2]})*tone.gain,0.f,1.f));float lo=std::min({rgb[0],rgb[1],rgb[2]}),delta=hi-lo,h=s.hue;if(delta>.00001f){if(hi==rgb[0])h=(rgb[1]-rgb[2])/delta/6;else if(hi==rgb[1])h=((rgb[2]-rgb[0])/delta+2)/6;else h=((rgb[0]-rgb[1])/delta+4)/6;}float offset=h-s.hue;offset-=std::floor(offset+.5f);h=s.hue+offset*s.paletteSpread;h-=std::floor(h);return juce::Colour::fromHSV(h,std::clamp(delta/hi*s.sceneSat,0.f,1.f),std::clamp(tone.at(hi)*s.sceneBright,0.f,1.f),1);}
inline void scan(juce::Image&image,VisualEngine&e){if(e.nativeScanAmount<=0)return;juce::Image::BitmapData pixels(image,juce::Image::BitmapData::readWrite);cpurender::rows(pixels.height,[&](int first,int last){for(int y=first;y<last;++y){float gain=scanlines::factor(e.nativeScanAmount,e.nativeScanSpacing,e.nativeScanWidth,y,pixels.width,pixels.height);auto*row=pixels.getLinePointer(y);for(int i=0;i<pixels.width*3;++i)row[i]=juce::uint8(row[i]*gain);}});}
inline juce::Image composeSerial(const juce::Image&effects,VisualEngine&e,int w,int h){double timer=juce::Time::getMillisecondCounterHiRes();e.vectorScaleMs=e.vectorInkMs=e.vectorBlendMs=0;juce::Image out(juce::Image::RGB,w,h,false,juce::SoftwareImageType{});scaleEffects(effects,out);e.vectorScaleMs=juce::Time::getMillisecondCounterHiRes()-timer;timer=juce::Time::getMillisecondCounterHiRes();if(e.coreStrokes.empty()){scan(out,e);return out;}bool shadows=false;for(auto&stroke:e.coreStrokes)for(float c:stroke.color)shadows|=c<0;juce::Image ink=shadows?out:juce::Image(juce::Image::ARGB,w,h,true,juce::SoftwareImageType{});juce::Graphics g(ink);float sx=float(w)/e.w,sy=float(h)/e.h;fastpixels::Tone tone;tone.prepare(e.lastState.sceneExposure);juce::Path path;path.preallocateSpace(int(std::min<size_t>(e.coreStrokes.size()*6,400000)));juce::Colour previous;float width=0,lastX=0,lastY=0;bool joined=false;auto flush=[&]{if(!path.isEmpty()){g.setColour(previous);g.strokePath(path,juce::PathStrokeType(width,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));path.clear();joined=false;}};for(auto&s:e.coreStrokes){auto ink=color(s.color,e.lastState,tone);float stroke=std::max(.02f,s.width*std::min(sx,sy));if(stroke>=.25f)stroke=std::round(stroke*8)/8;if(ink!=previous||std::abs(stroke-width)>.01f){flush();previous=ink;width=stroke;}float x=s.x*sx,y=s.y*sy,xx=s.xx*sx,yy=s.yy*sy;if(!joined||std::abs(x-lastX)>.01f||std::abs(y-lastY)>.01f)path.startNewSubPath(x,y);path.lineTo(xx,yy);lastX=xx;lastY=yy;joined=true;}flush();e.vectorInkMs=juce::Time::getMillisecondCounterHiRes()-timer;timer=juce::Time::getMillisecondCounterHiRes();if(!shadows){juce::Image::BitmapData src(ink,juce::Image::BitmapData::readOnly),dest(out,juce::Image::BitmapData::readWrite);cpurender::rows(h,[&](int first,int last){for(int y=first;y<last;++y){auto*aa=reinterpret_cast<const juce::PixelARGB*>(src.getLinePointer(y));auto*bb=reinterpret_cast<juce::PixelRGB*>(dest.getLinePointer(y));for(int x=0;x<w;++x){auto a=aa[x];if(a.getAlpha()==0)continue;auto&b=bb[x];b.setARGB(255,juce::uint8(b.getRed()+((255-b.getRed())*a.getRed()+127)/255),juce::uint8(b.getGreen()+((255-b.getGreen())*a.getGreen()+127)/255),juce::uint8(b.getBlue()+((255-b.getBlue())*a.getBlue()+127)/255));}}});}scan(out,e);e.vectorBlendMs=juce::Time::getMillisecondCounterHiRes()-timer;return out;}
struct DrawBatch{juce::Path outline;juce::Colour ink;juce::Rectangle<float>bounds;};
inline std::vector<DrawBatch> prepareBatches(VisualEngine&e,int w,int h){std::vector<DrawBatch>out;out.reserve(std::min<size_t>(e.coreStrokes.size(),4096));float sx=float(w)/e.w,sy=float(h)/e.h;fastpixels::Tone tone;tone.prepare(e.lastState.sceneExposure);juce::Path path;path.preallocateSpace(int(std::min<size_t>(e.coreStrokes.size()*6,400000)));juce::Colour previous;float width=0,lastX=0,lastY=0;bool joined=false;
 auto flush=[&]{if(path.isEmpty())return;DrawBatch batch;batch.ink=previous;juce::PathStrokeType(width,juce::PathStrokeType::curved,juce::PathStrokeType::rounded).createStrokedPath(batch.outline,path);batch.bounds=batch.outline.getBounds().expanded(2.f);out.push_back(std::move(batch));path.clear();joined=false;};
 for(auto&s:e.coreStrokes){auto ink=color(s.color,e.lastState,tone);float stroke=std::max(.02f,s.width*std::min(sx,sy));if(stroke>=.25f)stroke=std::round(stroke*8)/8;if(ink!=previous||std::abs(stroke-width)>.01f){flush();previous=ink;width=stroke;}float x=s.x*sx,y=s.y*sy,xx=s.xx*sx,yy=s.yy*sy;if(!joined||std::abs(x-lastX)>.01f||std::abs(y-lastY)>.01f)path.startNewSubPath(x,y);path.lineTo(xx,yy);lastX=xx;lastY=yy;joined=true;}flush();return out;
}
inline juce::Image composeParallel(const juce::Image&effects,VisualEngine&e,int w,int h){
 double timer=juce::Time::getMillisecondCounterHiRes();e.vectorScaleMs=e.vectorInkMs=e.vectorBlendMs=0;juce::Image out(juce::Image::RGB,w,h,false,juce::SoftwareImageType{});scaleEffects(effects,out);e.vectorScaleMs=juce::Time::getMillisecondCounterHiRes()-timer;timer=juce::Time::getMillisecondCounterHiRes();if(e.coreStrokes.empty()){scan(out,e);return out;}bool shadows=false;for(auto&stroke:e.coreStrokes)for(float c:stroke.color)shadows|=c<0;
 auto batches=prepareBatches(e,w,h);juce::Image ink=shadows?out:juce::Image(juce::Image::ARGB,w,h,true,juce::SoftwareImageType{});juce::Image::BitmapData backing(ink,juce::Image::BitmapData::readWrite);
 struct RasterView final:juce::ImagePixelData{
  juce::uint8*bytes;int stride,step;juce::Rectangle<int>band;
  RasterView(juce::Image::PixelFormat f,int w,int h,juce::uint8*p,int pitch,int pixel,juce::Rectangle<int>clip):ImagePixelData(f,w,h),bytes(p),stride(pitch),step(pixel),band(clip){}
  std::unique_ptr<juce::LowLevelGraphicsContext>createLowLevelContext()override{return std::make_unique<juce::LowLevelGraphicsSoftwareRenderer>(juce::Image(this),juce::Point<int>{},juce::RectangleList<int>(band));}
  void initialiseBitmapData(juce::Image::BitmapData&b,int x,int y,juce::Image::BitmapData::ReadWriteMode)override{size_t offset=size_t(y)*stride+size_t(x)*step;b.data=bytes+offset;b.size=size_t(height)*stride-offset;b.pixelFormat=pixelFormat;b.lineStride=stride;b.pixelStride=step;}
  juce::ImagePixelData::Ptr clone()override{juce::Image copy(pixelFormat,width,height,false,juce::SoftwareImageType{});juce::Image::BitmapData b(copy,juce::Image::BitmapData::writeOnly);for(int y=0;y<height;++y)std::memcpy(b.getLinePointer(y),bytes+size_t(y)*stride,size_t(width)*step);return copy.getPixelData();}
  std::unique_ptr<juce::ImageType>createType()const override{return std::make_unique<juce::SoftwareImageType>();}
 };
 int count=std::min(cpurender::requested,cpurender::available());std::array<juce::Image,8>views;std::array<std::unique_ptr<juce::Graphics>,8>contexts;
 // Each worker owns its ImagePixelData and context. Only the raw bitmap is shared;
 // immutable clips restrict writes to disjoint rows, with unchanged global coordinates.
 // Views are private to this call and cannot notify/cache against the published image.
 for(int i=0;i<count;++i){int first=h*i/count,last=h*(i+1)/count;views[i]=juce::Image(new RasterView(ink.getFormat(),w,h,backing.data,backing.lineStride,backing.pixelStride,{0,first,w,last-first}));contexts[i]=std::make_unique<juce::Graphics>(views[i]);}
 cpurender::rows(h,[&](int first,int last){int index=int((int64_t(first)*count+h-1)/h);auto&g=*contexts[index];for(const auto&batch:batches)if(batch.bounds.getBottom()>=first&&batch.bounds.getY()<=last){g.setColour(batch.ink);g.fillPath(batch.outline);}});
 e.vectorInkMs=juce::Time::getMillisecondCounterHiRes()-timer;timer=juce::Time::getMillisecondCounterHiRes();
 if(!shadows){juce::Image::BitmapData dest(out,juce::Image::BitmapData::readWrite);cpurender::rows(h,[&](int first,int last){for(int y=first;y<last;++y){auto*aa=reinterpret_cast<const juce::PixelARGB*>(backing.getLinePointer(y));auto*bb=reinterpret_cast<juce::PixelRGB*>(dest.getLinePointer(y));for(int x=0;x<w;++x){auto a=aa[x];if(a.getAlpha()==0)continue;auto&b=bb[x];b.setARGB(255,juce::uint8(b.getRed()+((255-b.getRed())*a.getRed()+127)/255),juce::uint8(b.getGreen()+((255-b.getGreen())*a.getGreen()+127)/255),juce::uint8(b.getBlue()+((255-b.getBlue())*a.getBlue()+127)/255));}}});}scan(out,e);e.vectorBlendMs=juce::Time::getMillisecondCounterHiRes()-timer;return out;
}

inline juce::Image compose(const juce::Image&effects,VisualEngine&e,int w,int h){
 auto&choice=e.vectorChoice;int workers=cpurender::requested;bool eligible=workers>1&&size_t(w)*h>=1080*1920&&e.coreStrokes.size()>=128;
 if(!eligible){choice.lastParallel=false;return composeSerial(effects,e,w,h);}
 if(choice.width!=w||choice.height!=h||choice.workers!=workers||choice.geometry!=e.lastState.geometryReference||choice.scene!=e.lastScene){choice={};choice.width=w;choice.height=h;choice.workers=workers;choice.geometry=e.lastState.geometryReference;choice.scene=e.lastScene;}
 bool parallel;if(choice.samples<6)parallel=choice.samples%2==0;else {parallel=choice.parallel<choice.serial;if(++choice.sinceProbe>=60){parallel=!parallel;choice.sinceProbe=0;}}
 double start=juce::Time::getMillisecondCounterHiRes();auto out=parallel?composeParallel(effects,e,w,h):composeSerial(effects,e,w,h);double duration=juce::Time::getMillisecondCounterHiRes()-start;auto&mean=parallel?choice.parallel:choice.serial;mean=mean<=0?duration:mean*.7+duration*.3;++choice.samples;choice.lastParallel=parallel;return out;
}
}

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
