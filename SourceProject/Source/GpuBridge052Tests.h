#pragma once
#ifdef PHOSPHOR_TEST
#include "GpuFrame.h"
#include "StressScene052.h"
namespace stress052 {
struct GpuScene {
 gpudevice::Frame gpu;SceneStack stack{false,true};int width=0,height=0;
 bool initialise(bool software){
  if(!gpu.initialise(software))return false;stack.testGeometryOnly=true;
  stack.testFrameBegin=[this](int w,int h){width=w;height=h;if(!gpu.begin(w,h))throw std::runtime_error(gpu.error);};
  stack.testGpuLayer=[this](VisualEngine&e,const VisualState&fx,int lane,float opacity,int blend,float dt){
   gpudevice::Settings s;const auto&v=e.lastState;s.trails=v.trails;s.trailSeconds=v.trailSeconds;s.trailZoom=v.trailZoom;s.rotation=v.rotation;s.zoom=v.zoom;s.exposure=v.sceneExposure;s.brightness=v.sceneBright;s.saturation=v.sceneSat;s.hue=v.hue;s.spread=v.paletteSpread;s.glow=v.phosphorGlow;s.glowRadius=v.glowRadius;s.illumination=v.sceneIllumination;s.bloom=v.fxBloom;s.grain=v.fxGrain;s.vignette=v.fxVignette;s.scan=e.nativeScanAmount;s.scanSpacing=e.nativeScanSpacing;s.scanWidth=e.nativeScanWidth;s.glitch=fx.fxGlitch;s.rgb=fx.fxRGB;s.warp=fx.fxWarp;s.mirror=fx.fxMirror;s.aperture=fx.apertureAmount;s.apertureRadius=fx.apertureRadius;s.apertureSoftness=fx.apertureSoftness;s.reset=(uint64_t(v.portalReset)<<32)|uint32_t(v.scene);s.serial=e.geometrySerial;s.feedbackReset=v.feedbackReset;
#define FB_COPY(name) s.feedback.name=v.feedback.name;
 FB_COPY(enabled) FB_COPY(hold) FB_COPY(mirror) FB_COPY(edges) FB_COPY(amount) FB_COPY(decay) FB_COPY(zoom) FB_COPY(rotate) FB_COPY(driftX) FB_COPY(driftY) FB_COPY(wander) FB_COPY(warp) FB_COPY(scale) FB_COPY(swirl) FB_COPY(hue) FB_COPY(chroma) FB_COPY(inject) FB_COPY(contrast) FB_COPY(speed)
#undef FB_COPY

   std::vector<gpudevice::Lines::Stroke>raw,ink;raw.reserve(e.coreStrokes.size());ink.reserve(e.coreStrokes.size());float sx=float(width)/e.w,sy=float(height)/e.h;fastpixels::Tone tone;tone.prepare(v.sceneExposure);
   for(const auto&line:e.coreStrokes){for(float c:line.color)s.shadows|=c<0;raw.push_back({line.x,line.y,line.xx,line.yy,line.width,line.color[0],line.color[1],line.color[2],1});auto colour=nativevectors::color(line.color,v,tone);float stroke=std::max(.02f,line.width*std::min(sx,sy));if(stroke>=.25f)stroke=std::round(stroke*8)/8;ink.push_back({line.x*sx,line.y*sy,line.xx*sx,line.yy*sy,stroke,colour.getFloatRed(),colour.getFloatGreen(),colour.getFloatBlue(),colour.getFloatAlpha()});}
   auto*target=gpu.layer(lane,e.w,e.h,width,height,raw,ink,s,dt,float(e.time));return target&&gpu.add(*target,opacity,blend);
  };
  stack.testGpuFinish=[this]{const auto&bytes=gpu.read(true);if(!gpu.valid())throw std::runtime_error(gpu.error);Image image(Image::RGB,width,height,false,SoftwareImageType{});Image::BitmapData bits(image,Image::BitmapData::writeOnly);for(int y=0;y<height;++y)std::memcpy(bits.getLinePointer(y),bytes.data()+size_t(y)*width*3,size_t(width)*3);return image;};return true;
 }
};
}
bool gpuBridge052SmokeTest(){using namespace check035;
 stress052::GpuScene renderer;yes(renderer.initialise(true),renderer.gpu.error.c_str());std::printf("GPU application-pipeline functional tests: %s; software device, no hardware FPS claim\n",renderer.gpu.renderer().c_str());std::fflush(stdout);
 for(int count:{1,4,8}){Processor p;stress052::configure(p,count);p.effectSide.store(90);p.set("layer1P_fxGrain",.05);for(int i=0;i<3;++i){auto image=renderer.stack.render(p,p.modulationAt(i/30.,i/15.),i/30.,1.f/30,270,480);yes(image.getWidth()==270&&image.getHeight()==480,"GPU application output size");yes(renderer.stack.lastWork.strokes>64*count,"GPU application skipped layers");size_t lit=0;Image::BitmapData bits(image,Image::BitmapData::readOnly);for(int y=0;y<bits.height;++y)for(int x=0;x<bits.width*3;++x)lit+=bits.getLinePointer(y)[x]>0;yes(lit>100,"GPU application blank output");if(i==2&&count==8)save(image,"Prototype-052-Eight-Layer-GPU.png");}MemoryBlock preset;p.getStateInformation(preset);File("Stress-052-"+String(count)+"-Layers.phosphor").replaceWithData(preset.getData(),preset.getSize());std::printf("%d layers: actual geometry/automation/LFOs -> GPU glow/history/native lines/spatial/mix -> RGB image readback passed\n",count);std::fflush(stdout);renderer.gpu.reset();renderer.stack.clear();}
 std::puts("PASS: GPU bridge functional tests only; production selection disabled, Windows hardware runtime and 28-FPS acceptance outstanding.");return true;
}
#endif
