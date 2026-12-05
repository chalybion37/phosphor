#pragma once
#include "FrameBackend.h"
#include "GpuFrame.h"
#include "NativeVectors.h"
#include "CanvasFinish.h"
#include "FrameCadence.h"
class LiveGpuRenderer final:public framebackend::Renderer {
 Processor&owner;CanvasFinish overlay;gpudevice::Frame gpu;bool failed=false,allowSoftware=false;int width=0,height=0,geometryLayers=0,imageLayers=0;
 std::vector<gpudevice::Lines::Stroke>radiance,ink;std::vector<unsigned char>upload;bool resident=false;uint64_t displaySerial=0;std::array<FrameCadence,2>displayCadence;
#ifdef PHOSPHOR_TEST
 std::function<bool(int,uintptr_t,gpudevice::Frame&)>presentationHook;
#endif
 gpudevice::Material material(const framebackend::Layer&layer)const{gpudevice::Material m;m.placement={layer.x,layer.y,layer.scale,layer.angle};m.grade=layer.grade;m.maskMode=layer.mask;m.alphaMode=layer.alphaMode;m.cut=layer.cut;m.soft=layer.soft;m.maskSize=layer.maskSize;m.maskSoft=layer.maskSoft;m.hueShift=layer.hue;return m;}
 bool fail(){resident=false;owner.directDisplay.store(false);owner.liveSurfaces.invalidate();failed=true;owner.gpuActive.store(false);owner.setGraphicsRenderer("CPU fallback: "+juce::String(gpu.error));return false;}
public:
 explicit LiveGpuRenderer(Processor&p,bool softwareTest=false,bool referenceComposition=false,bool legacyOpaqueOnly=false,bool legacyVertices=false,bool legacyPipeline0554=false):owner(p),overlay(p),allowSoftware(softwareTest){gpu.fuseScreen=!referenceComposition;gpu.opaqueOnlyFusion=legacyOpaqueOnly;gpu.setInstancing(!legacyVertices);gpu.allowSharedBlur=!legacyPipeline0554;gpu.pairedSampling=!legacyPipeline0554;gpu.fuseSpatial=!legacyPipeline0554;}
 bool begin(Processor&p,int w,int h)override{
  resident=false;owner.gpuActive.store(false);
#ifndef _WIN32
  if(!allowSoftware)return false;
#endif
  if(failed)return false;if(!p.sharpLive.load()){gpu.reset();return false;}if(!gpu.initialise(allowSoftware))return fail();if(!gpu.begin(w,h))return fail();width=w;height=h;geometryLayers=imageLayers=0;owner.gpuActive.store(true);owner.setGraphicsRenderer("GPU: "+juce::String(gpu.renderer()));return true;
 }
 bool held(const framebackend::Layer&layer)override{auto*cached=gpu.cachedLayer(layer.lane);if(!layer.holding||!cached)return false;if(!gpu.add(*cached,layer.opacity,layer.blend,material(layer)))return fail();++geometryLayers;return true;}
 bool geometrySupported(const VisualState&s,const framebackend::Layer&layer)const override{return layer.shafts<=0&&(layer.sourceType==0||layer.sourceType==2)&&((s.scene==4||s.scene==5)?s.portal.enabled:s.scene==12||s.scene==13)&&!(s.laserOn&&(s.scene==8||s.laserOverlay));}
 bool geometry(VisualEngine&e,const VisualState&fx,const framebackend::Layer&layer,float dt)override{
  gpudevice::Settings s;const auto&v=e.lastState;s.trails=v.trails;s.trailSeconds=v.trailSeconds;s.trailZoom=v.trailZoom;s.rotation=v.rotation;s.zoom=v.zoom;s.exposure=v.sceneExposure;s.brightness=v.sceneBright;s.saturation=v.sceneSat;s.hue=v.hue;s.spread=v.paletteSpread;s.glow=v.phosphorGlow;s.glowRadius=v.glowRadius;s.illumination=v.sceneIllumination;s.bloom=v.fxBloom;s.grain=v.fxGrain;s.vignette=v.fxVignette;s.scan=e.nativeScanAmount;s.scanSpacing=e.nativeScanSpacing;s.scanWidth=e.nativeScanWidth;s.glitch=fx.fxGlitch;s.rgb=fx.fxRGB;s.warp=fx.fxWarp;s.mirror=fx.fxMirror;s.aperture=fx.apertureAmount;s.apertureRadius=fx.apertureRadius;s.apertureSoftness=fx.apertureSoftness;s.reset=(uint64_t(v.portalReset)<<32)|uint32_t(v.scene);s.serial=e.geometrySerial;s.feedbackReset=v.feedbackReset;
#define GPU_FEEDBACK_FIELD(name) s.feedback.name=v.feedback.name;
  GPU_FEEDBACK_FIELD(enabled) GPU_FEEDBACK_FIELD(hold) GPU_FEEDBACK_FIELD(mirror) GPU_FEEDBACK_FIELD(edges) GPU_FEEDBACK_FIELD(amount) GPU_FEEDBACK_FIELD(decay) GPU_FEEDBACK_FIELD(zoom) GPU_FEEDBACK_FIELD(rotate) GPU_FEEDBACK_FIELD(driftX) GPU_FEEDBACK_FIELD(driftY) GPU_FEEDBACK_FIELD(wander) GPU_FEEDBACK_FIELD(warp) GPU_FEEDBACK_FIELD(scale) GPU_FEEDBACK_FIELD(swirl) GPU_FEEDBACK_FIELD(hue) GPU_FEEDBACK_FIELD(chroma) GPU_FEEDBACK_FIELD(inject) GPU_FEEDBACK_FIELD(contrast) GPU_FEEDBACK_FIELD(speed)
#undef GPU_FEEDBACK_FIELD
  radiance.resize(e.coreStrokes.size());ink.resize(e.coreStrokes.size());float sx=float(width)/e.w,sy=float(height)/e.h;fastpixels::Tone tone;tone.prepare(v.sceneExposure);
  for(const auto&line:e.coreStrokes)for(float c:line.color)s.shadows|=c<0;
  cpurender::rows(int(e.coreStrokes.size()),[&](int first,int last){for(int i=first;i<last;++i){const auto&line=e.coreStrokes[size_t(i)];radiance[size_t(i)]={line.x,line.y,line.xx,line.yy,line.width,line.color[0],line.color[1],line.color[2],1};auto c=nativevectors::color(line.color,v,tone);float stroke=std::max(.02f,line.width*std::min(sx,sy));if(stroke>=.25f)stroke=std::round(stroke*8)/8;ink[size_t(i)]={line.x*sx,line.y*sy,line.xx*sx,line.yy*sy,stroke,c.getFloatRed(),c.getFloatGreen(),c.getFloatBlue(),c.getFloatAlpha()};}});
  auto m=material(layer);auto*target=gpu.layer(layer.lane,e.w,e.h,width,height,radiance,ink,s,dt,float(e.time),gpudevice::Frame::directScreen(layer.opacity,layer.blend,m),layer.opacity);if(!target||(!gpu.lastLayerComposited&&!gpu.add(*target,layer.opacity,layer.blend,m)))return fail();++geometryLayers;return true;
 }
 bool image(const juce::Image&source,const framebackend::Layer&layer)override{
  if(!source.isValid())return true;gpu.invalidateLayer(layer.lane);bool alpha=source.getFormat()==juce::Image::ARGB,premultiplied=alpha;juce::Image::BitmapData bits(source,juce::Image::BitmapData::readOnly);int step=alpha?4:3;upload.resize(size_t(bits.width)*bits.height*step);if(bits.pixelStride==step){for(int y=0;y<bits.height;++y)std::memcpy(upload.data()+size_t(y)*bits.width*step,bits.getLinePointer(y),size_t(bits.width)*step);}else{for(int y=0;y<bits.height;++y)for(int x=0;x<bits.width;++x){auto c=bits.getPixelColour(x,y);size_t i=(size_t(y)*bits.width+x)*step;upload[i]=c.getBlue();upload[i+1]=c.getGreen();upload[i+2]=c.getRed();if(alpha)upload[i+3]=c.getAlpha();}premultiplied=false;}
  auto*target=gpu.image(upload.data(),bits.width,bits.height,alpha,true);auto m=material(layer);m.premultiplied=premultiplied;if(!target||!gpu.add(*target,layer.opacity,layer.blend,m))return fail();++imageLayers;return true;
 }
 juce::Image finish(const Processor::ModFrame&values,double time)override{
  bool visibleOverlay=false;{const juce::ScopedLock lock(owner.mediaLock);visibleOverlay=(owner.artwork.isValid()&&owner.control(values,"media")>0)||(owner.words.isNotEmpty()&&owner.control(values,"text")>0&&owner.control(values,"dissolve")<1);}
  if(visibleOverlay){auto imageOverlay=overlay.overlayImage(width,height,values,float(time));framebackend::Layer style;style.lane=-1;style.grade={0,1,1,0,0,0,0,1};style.opacity=1;style.blend=0;if(!image(imageOverlay,style))return {};}
  auto settings=owner.finishSettings(&values);if(!gpu.glamour(settings.amount,settings.softness,settings.halo,settings.warmth)||!gpu.crt(settings.crtAt(owner.crtClock(time)))){fail();return {};}
  if(!gpu.validate()){fail();return {};}
  livepresentation::Surfaces::Result presented;
  if(owner.directDisplayEnabled.load()){++displaySerial;presented=owner.liveSurfaces.present([&](int role,uintptr_t window){bool ok=false;
#ifdef PHOSPHOR_TEST
   if(presentationHook)ok=presentationHook(role,window,gpu);else
#endif
   ok=gpu.presentWindow(window);bool visible=ok;
#if JUCE_WINDOWS
#ifdef PHOSPHOR_TEST
 if(!presentationHook)
#endif
 visible=ok&&IsWindowVisible(reinterpret_cast<HWND>(window));
#endif
 if(visible){double now=juce::Time::getMillisecondCounterHiRes(),fps=displayCadence[size_t(role)].sample(displaySerial,now);if(role){owner.outputPaintFps.store(fps);owner.outputPaintMs.store(now);}else{owner.previewPaintFps.store(fps);owner.previewPaintMs.store(now);}}return ok;});}else owner.liveSurfaces.invalidate();
  if(!gpu.valid()){fail();return {};}
  owner.gpuDisplaySurfaces.store(presented.presented);resident=presented.active>0&&presented.presented==presented.active;owner.directDisplay.store(resident);owner.gpuGeometryLayers.store(geometryLayers);owner.cpuSourceLayers.store(imageLayers);if(resident)return {};
  const auto&bytes=gpu.read(true,true);owner.gpuReadbacks.fetch_add(1);if(!gpu.valid()){fail();return {};}
  juce::Image image(juce::Image::ARGB,width,height,false,juce::SoftwareImageType{});juce::Image::BitmapData bits(image,juce::Image::BitmapData::writeOnly);cpurender::rows(height,[&](int first,int last){for(int y=first;y<last;++y)std::memcpy(bits.getLinePointer(y),bytes.data()+size_t(y)*width*4,size_t(width)*4);});owner.gpuGeometryLayers.store(geometryLayers);owner.cpuSourceLayers.store(imageLayers);return image;
 }
 bool presentationOnly()const override{return resident;}
#ifdef PHOSPHOR_TEST
 void setPresentationHook(std::function<bool(int,uintptr_t,gpudevice::Frame&)>fn){presentationHook=std::move(fn);}
 uint64_t testReadbacks()const{return gpu.readbackCount();}
#endif
 void clear()override{gpu.reset();}
 void close()override{resident=false;owner.directDisplay.store(false);owner.gpuDisplaySurfaces.store(0);owner.liveSurfaces.invalidate();gpu.close();owner.gpuActive.store(false);}
 bool instancedLines()const{return gpu.instancedLines();}
 int fusedLayerCount()const{return gpu.fusedLayers;}
 const std::string&error()const{return gpu.error;}
};
