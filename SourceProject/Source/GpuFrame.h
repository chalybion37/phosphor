#pragma once
#include "GpuPass.h"
#include "GpuShaders.h"
#include "GpuSharedBlur.h"
#include <array>
#include <cctype>
namespace gpudevice {
// Hardware live backend; software drivers are enabled only by explicit tests.
struct FeedbackControls {
 bool enabled=false,hold=false;int mirror=0,edges=1;
 float amount=.85f,decay=.93f,zoom=.58f,rotate=.56f,driftX=.54f,driftY=.52f,wander=.45f,warp=.35f,scale=.5f,swirl=.55f,hue=.56f,chroma=.25f,inject=.65f,contrast=.35f,speed=.4f;
};
struct Settings {
 float trails=0,trailSeconds=0,trailZoom=0,rotation=.5f,zoom=.5f;
 float exposure=.5f,brightness=1,saturation=1,hue=0,spread=1;
 float glow=0,glowRadius=.3f,illumination=0,bloom=0,grain=0,vignette=0;
 float scan=0,scanSpacing=2,scanWidth=1,glitch=0,rgb=0,warp=0,mirror=0;
 float aperture=0,apertureRadius=.7f,apertureSoftness=.25f;
 uint64_t reset=0,serial=0,feedbackReset=0;bool shadows=false;FeedbackControls feedback;
};
struct Material {
 std::array<float,4>placement{.5f,.5f,1.f,0.f};
 std::array<float,8>grade{0.f,1.f,1.f,0.f,0.f,0.f,0.f,1.f};
 int maskMode=0,alphaMode=0;float cut=0,soft=.002f,maskSize=.5f,maskSoft=.5f,hueShift=0;bool premultiplied=false;
};
inline const Material neutralMaterial{};
class Frame {
 struct FeedbackCache {Device::Target a,b;uint64_t reset=0;double time=0;bool valid=false;};
 struct History {Device::Target a,b;uint64_t reset=0,serial=0;bool valid=false;};
 Device d;Lines lines{d};SharedBlur sharedBlur{d};Pass copy{d},blur{d},history{d},post{d},combine{d},spatial{d},spatialScreen{d},screenCombine{d},composite{d},feedbackPass{d},downsample{d},diffusion{d},crtPass{d},presentation{d};
 Device::Target core,smallCore,glowA,glowB,lowPost,feedbackDisplay,uploaded,nativeInk,nativePost,layerPost,frameA,frameB,displayTest;
 #ifdef PHOSPHOR_TEST
 std::array<Device::Target,2>testWindows;
#endif
 std::array<Device::Target,8>layerResults;std::array<bool,8>layerResultValid{};
 std::array<History,8>histories;std::array<FeedbackCache,8>feedbacks;bool created=false,failed=false;std::vector<unsigned char>pixels;uint64_t readbacks=0;
 bool allocate(Device::Target&t,int w,int h,bool floating){if(d.target(t,w,h,floating))return true;error=d.error;failed=true;return false;}
 const Device::Target*feedback(const Device::Target&source,int lane,const Settings&settings,float dt){
  const auto&s=settings.feedback;auto&cache=feedbacks[size_t(lane)];uint64_t revision=settings.feedbackReset^settings.reset;
  if(!s.enabled||(!s.hold&&s.amount<=.0001f)){cache.valid=false;cache.time=0;return &source;}
  bool resized=cache.a.width!=source.width||cache.a.height!=source.height;
  if(!allocate(cache.a,source.width,source.height,true)||!allocate(cache.b,source.width,source.height,true)||!allocate(feedbackDisplay,source.width,source.height,false))return nullptr;
  if(!cache.valid||resized||cache.reset!=revision){copy.begin(cache.a);copy.texture("source",source,0);copy.draw();cache.time=0;cache.valid=true;cache.reset=revision;return &source;}
  float step=std::clamp(dt,0.f,.1f)*30,rate=.15f+s.speed*2.5f;if(step>0)cache.time+=dt*rate;float t=float(cache.time),zoom=std::exp((s.zoom-.5f)*.04f*step*rate),angle=(s.rotate-.5f)*.06f*step*rate,decay=s.hold?1.f:std::pow(.9f+s.decay*.106f,step),shortSide=float(std::min(source.width,source.height)),phase=(s.hue-.5f)*.025f*step*rate,co=std::cos(phase*6.283185307f),si=std::sin(phase*6.283185307f),one=(1-co)/3,sinPart=si*.577350269f;
  feedbackPass.begin(cache.b);d.glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT1,GL_TEXTURE_2D,feedbackDisplay.texture,0);GLenum buffers[]={GL_COLOR_ATTACHMENT0,GL_COLOR_ATTACHMENT1};d.glDrawBuffers(2,buffers);if(d.glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){error="GPU feedback framebuffer unavailable";failed=true;return nullptr;}
  feedbackPass.texture("source",source,0);feedbackPass.texture("previous",cache.a,1);feedbackPass.xy("size",float(source.width),float(source.height));feedbackPass.xy("drift",((s.driftX-.5f)*.012f+std::sin(t*.39f)*s.wander*.003f)*shortSide*step*rate,((s.driftY-.5f)*.012f+std::cos(t*.31f)*s.wander*.003f)*shortSide*step*rate);feedbackPass.xyzw("motion",zoom,angle,decay,step);feedbackPass.xyzw("flow",t,2+s.scale*12,s.warp*.018f*step*rate,(s.swirl-.5f)*.12f*step*rate);feedbackPass.xyzw("colourControls",s.chroma*shortSide*.018f*step,s.contrast,0,0);feedbackPass.xyzw("mixControls",s.amount,s.inject,0,0);feedbackPass.xyz("hue0",co+one,one-sinPart,one+sinPart);feedbackPass.xyz("hue1",one+sinPart,co+one,one-sinPart);feedbackPass.xyz("hue2",one-sinPart,one+sinPart,co+one);feedbackPass.i("edges",s.edges);feedbackPass.i("mirror",s.mirror);feedbackPass.i("hold",s.hold?1:0);feedbackPass.draw();if(step>0)std::swap(cache.a,cache.b);return &feedbackDisplay;
 }
 void box(const Device::Target&source,Device::Target&dest,int radius,bool vertical){blur.begin(dest);blur.texture("source",source,0);blur.xy("step",vertical?0.f:1.f/source.width,vertical?1.f/source.height:0.f);blur.i("radius",radius);blur.draw();}
public:
 void setInstancing(bool on){lines.allowInstancing=on;}bool instancedLines()const{return lines.instanced();}
 std::string error;bool allowSharedBlur=true,pairedSampling=true,fuseSpatial=true;bool fuseScreen=true,opaqueOnlyFusion=false,lastLayerComposited=false;int fusedLayers=0;Frame()=default;Frame(const Frame&)=delete;~Frame(){close();}
 bool initialise(bool allowSoftware=false){
  if(created)return d.isOwner();if(failed)return false;if(!d.initialise()){error=d.error;failed=true;return false;}
  if(!allowSoftware){auto renderer=d.renderer;for(auto&c:renderer)c=char(std::tolower(static_cast<unsigned char>(c)));for(auto text:{"llvmpipe","softpipe","gdi generic","software rasterizer","swiftshader"})if(renderer.find(text)!=std::string::npos){error="Only a software OpenGL driver is available";failed=true;d.close();return false;}}
  if(!lines.create()||!copy.create(copyShader)||!blur.create(blurShader)||!history.create(historyShader)||!post.create(postShader,quadVertex130)||!combine.create(combineShader)||!screenCombine.create(screenCombineShader)||!spatial.create(spatialShader,quadVertex130)||!spatialScreen.create(spatialScreenShader,quadVertex130)||!composite.create(compositeShader)||!feedbackPass.create(feedbackShader)||!downsample.create(pairedSampling?pairedDownsampleShader:downsampleShader)||!diffusion.create(glamourShader)||!crtPass.create(crtOffShader)||!presentation.create(pairedSampling?pairedPresentationShader:presentationShader)){error=d.error;failed=true;close();return false;}if(allowSharedBlur)sharedBlur.create();created=true;return true;
 }
 const std::string&renderer()const{return d.renderer;}
 bool begin(int w,int h){if(!created||!d.activate()||!allocate(frameA,w,h,false)||!allocate(frameB,w,h,false))return false;d.clear(frameA);fusedLayers=0;return true;}
 const Device::Target*layer(int lane,int w,int h,int fullWidth,int fullHeight,const std::vector<Lines::Stroke>&radiance,const std::vector<Lines::Stroke>&ink,const Settings&s,float dt,float time,bool directScreen=false,float directOpacity=1.f){
  lastLayerComposited=false;if(!created||lane<0||lane>=8)return nullptr;auto&cache=histories[size_t(lane)];bool sizeChanged=cache.a.width!=w||cache.a.height!=h;
  if(!allocate(core,w,h,true)||!allocate(lowPost,w,h,false)||!allocate(cache.a,w,h,true)||!allocate(cache.b,w,h,true)||!allocate(nativeInk,fullWidth,fullHeight,false)||!allocate(nativePost,fullWidth,fullHeight,false)||!allocate(layerResults[size_t(lane)],fullWidth,fullHeight,false))return nullptr;
  if(sizeChanged||!cache.valid||cache.reset!=s.reset){d.clear(cache.a);d.clear(cache.b);cache.valid=false;}
  lines.draw(core,radiance,true);const Device::Target*glow=&core;
  if(s.glow>.001f){int divisor=std::max(1,(std::min(w,h)+539)/540),ww=(w+divisor-1)/divisor,hh=(h+divisor-1)/divisor,radius=std::max(1,int(std::lround(float(std::max(1,int(std::min(w,h)*(.002f+s.glowRadius*.045f))))/divisor)));
   if(!allocate(glowA,ww,hh,true)||!allocate(glowB,ww,hh,true))return nullptr;
   const Device::Target*source=&core;if(divisor>1){if(!allocate(smallCore,ww,hh,true))return nullptr;downsample.begin(smallCore);downsample.texture("source",core,0);downsample.xy("sourceSize",float(w),float(h));downsample.xy("targetSize",float(ww),float(hh));downsample.draw();source=&smallCore;}
   if(!sharedBlur.draw(*source,glowA,radius,false)||!sharedBlur.draw(glowA,glowB,radius,true)){for(int i=0;i<3;++i){box(*source,glowA,radius,false);box(glowA,glowB,radius,true);source=&glowB;}}glow=&glowB;
  }
  if(!cache.valid||cache.serial!=s.serial){
   float decay=s.trailSeconds>0?(s.trails<=0?0:std::exp(-std::max(0.f,dt)/(s.trailSeconds*s.trails))):s.trails<.0001f?0:std::pow(.12f+.86f*s.trails,dt*30);if(dt<=0)decay=0;
   float angle=(s.rotation-.5f)*dt*.3f,zoom=s.trailSeconds>0?std::exp(dt*s.trailZoom):1+dt*(s.zoom-.45f)*.12f;
   history.begin(cache.b);history.texture("source",core,0);history.texture("previous",cache.a,1);history.xy("size",float(w),float(h));history.xyzw("motion",std::cos(angle),std::sin(angle),zoom,decay);history.draw();std::swap(cache.a,cache.b);cache.serial=s.serial;cache.reset=s.reset;cache.valid=true;
  }
  post.begin(lowPost);post.texture("history",cache.a,0);post.texture("core",core,1);post.texture("glow",*glow,2);post.xy("size",float(w),float(h));post.xyzw("tone",std::exp2(-2+6*s.exposure),s.brightness,0,0);post.xyzw("colourSettings",s.hue,s.spread,s.saturation,0);post.xyzw("effects",s.glow>.001f?s.glow*3.5f:0,s.illumination*.18f,s.bloom*.6f,s.grain);post.f("vignette",s.vignette);post.f("time",time);post.draw();
  const auto*effects=feedback(lowPost,lane,s,dt);if(!effects)return nullptr;
  if(s.shadows){copy.begin(nativeInk);copy.texture("source",*effects,0);copy.draw();}lines.draw(nativeInk,ink,false,!s.shadows);bool distorted=s.glitch>0||s.rgb>0||s.warp>0||s.mirror>0||s.aperture>0;auto&result=layerResults[size_t(lane)];bool fused=directScreen&&fuseScreen&&!distorted&&(!opaqueOnlyFusion||directOpacity==1.f);auto&combinePass=fused?screenCombine:combine;combinePass.begin(distorted?nativePost:result);
  if(fused){d.glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT1,GL_TEXTURE_2D,frameB.texture,0);GLenum targets[]={GL_COLOR_ATTACHMENT0,GL_COLOR_ATTACHMENT1};d.glDrawBuffers(2,targets);if(d.glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){error="GPU fused composition framebuffer unavailable";failed=true;return nullptr;}combinePass.texture("previous",frameA,2);combinePass.f("opacity",std::clamp(directOpacity,0.f,1.f));}
  combinePass.texture("effects",*effects,0);combinePass.texture("ink",nativeInk,1);combinePass.xy("size",float(fullWidth),float(fullHeight));combinePass.xyz("scan",s.scan,s.scanSpacing,s.scanWidth);combinePass.i("shadows",s.shadows?1:0);combinePass.draw();
  if(fused){GLenum single=GL_COLOR_ATTACHMENT0;d.glDrawBuffers(1,&single);d.glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT1,GL_TEXTURE_2D,0,0);std::swap(frameA,frameB);lastLayerComposited=true;++fusedLayers;}
  layerResultValid[size_t(lane)]=true;if(!distorted)return &result;
  bool spatialFused=directScreen&&fuseScreen&&fuseSpatial&&(!opaqueOnlyFusion||directOpacity==1.f);auto&sp=spatialFused?spatialScreen:spatial;sp.begin(result);if(spatialFused){d.glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT1,GL_TEXTURE_2D,frameB.texture,0);GLenum targets[]={GL_COLOR_ATTACHMENT0,GL_COLOR_ATTACHMENT1};d.glDrawBuffers(2,targets);if(d.glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){error="GPU spatial composition framebuffer unavailable";failed=true;return nullptr;}sp.texture("previous",frameA,1);sp.f("opacity",std::clamp(directOpacity,0.f,1.f));}sp.texture("source",nativePost,0);sp.xy("size",float(fullWidth),float(fullHeight));sp.xyzw("effects",s.glitch,s.rgb,s.warp,s.mirror);sp.xyz("aperture",s.aperture,s.apertureRadius,std::max(.01f,s.apertureSoftness));sp.f("time",time);sp.draw();if(spatialFused){GLenum single=GL_COLOR_ATTACHMENT0;d.glDrawBuffers(1,&single);d.glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT1,GL_TEXTURE_2D,0,0);std::swap(frameA,frameB);lastLayerComposited=true;++fusedLayers;}return &result;
 }
 const Device::Target*cachedLayer(int lane)const{return lane>=0&&lane<8&&layerResultValid[size_t(lane)]&&layerResults[size_t(lane)].width==frameA.width&&layerResults[size_t(lane)].height==frameA.height?&layerResults[size_t(lane)]:nullptr;}
 void invalidateLayer(int lane){if(lane>=0&&lane<8)layerResultValid[size_t(lane)]=false;}
 static bool directScreen(float opacity,int mode,const Material&m){return std::isfinite(opacity)&&mode==2&&m.placement==neutralMaterial.placement&&m.grade==neutralMaterial.grade&&m.maskMode==0&&m.alphaMode==0&&m.hueShift==0&&!m.premultiplied;}
 bool add(const Device::Target&source,float opacity,int mode,const Material&m=neutralMaterial){if(!created)return false;composite.begin(frameB);composite.texture("previous",frameA,0);composite.texture("source",source,1);composite.f("opacity",std::clamp(opacity,0.f,1.f));composite.i("mode",mode);composite.xy("size",float(frameA.width),float(frameA.height));composite.xyzw("placement",m.placement[0],m.placement[1],m.placement[2],m.placement[3]);composite.i("maskMode",m.maskMode);composite.i("alphaMode",m.alphaMode);composite.xyzw("masking",m.cut,m.soft,m.maskSize,m.maskSoft);composite.f("hueShift",m.hueShift);composite.i("premultiplied",m.premultiplied?1:0);composite.i("layoutOn",m.placement!=neutralMaterial.placement?1:0);composite.xy("rotation",std::cos(m.placement[3]),std::sin(m.placement[3]));composite.i("gradeOn",m.grade!=neutralMaterial.grade?1:0);composite.xyzw("grade0",m.grade[0],m.grade[1],m.grade[2],m.grade[7]);composite.xyzw("grade1",m.grade[3],m.grade[4],m.grade[5],m.grade[6]);composite.draw();std::swap(frameA,frameB);return true;}
 bool glamour(float amount,float softness,float halo,float warmth){if(amount<=0)return true;if(!created)return false;float scale=std::min({1.f,360.f/std::min(frameA.width,frameA.height),2048.f/std::max(frameA.width,frameA.height)});int w=std::max(1,int(frameA.width*scale)),h=std::max(1,int(frameA.height*scale)),radius=1+int(softness*17);if(!allocate(smallCore,w,h,true)||!allocate(glowA,w,h,true)||!allocate(glowB,w,h,true))return false;downsample.begin(smallCore);downsample.texture("source",frameA,0);downsample.xy("sourceSize",float(frameA.width),float(frameA.height));downsample.xy("targetSize",float(w),float(h));downsample.draw();const Device::Target*source=&smallCore;if(!sharedBlur.draw(*source,glowA,radius,false)||!sharedBlur.draw(glowA,glowB,radius,true)){for(int i=0;i<3;++i){box(*source,glowA,radius,false);box(glowA,glowB,radius,true);source=&glowB;}}diffusion.begin(frameB);diffusion.texture("source",frameA,0);diffusion.texture("blur",glowB,1);diffusion.xyz("settings",amount,halo,warmth);diffusion.draw();std::swap(frameA,frameB);return true;}
 bool crt(float progress){if(progress<=0)return true;if(!created)return false;crtPass.begin(frameB);crtPass.texture("source",frameA,0);crtPass.xy("size",float(frameA.width),float(frameA.height));crtPass.f("progress",progress);crtPass.draw();std::swap(frameA,frameB);return true;}
 const Device::Target*image(const void*bytes,int w,int h,bool alpha,bool bgr=true){if(!created||!allocate(uploaded,w,h,false))return nullptr;d.glBindTexture(GL_TEXTURE_2D,uploaded.texture);d.glPixelStorei(GL_UNPACK_ALIGNMENT,1);d.glTexSubImage2D(GL_TEXTURE_2D,0,0,0,w,h,alpha?(bgr?GL_BGRA:GL_RGBA):(bgr?GL_BGR:GL_RGB),GL_UNSIGNED_BYTE,bytes);return &uploaded;}

 void drawDisplay(int w,int h,bool window,const Device::Target*offscreen=nullptr){Device::Target local;local.width=w;local.height=h;const auto&target=offscreen?*offscreen:local;d.bind(target);d.glClearColor(0,0,0,1);d.glClear(GL_COLOR_BUFFER_BIT);int ww=std::max(1,int(std::lround(std::min(double(w)/frameA.width,double(h)/frameA.height)*frameA.width))),hh=std::max(1,int(std::lround(std::min(double(w)/frameA.width,double(h)/frameA.height)*frameA.height)));presentation.begin(target);d.glViewport((w-ww)/2,(h-hh)/2,ww,hh);presentation.texture("source",frameA,0);presentation.xy("sourceSize",float(frameA.width),float(frameA.height));presentation.xy("targetSize",float(ww),float(hh));presentation.i("flip",window?1:0);presentation.draw();}
 bool presentWindow(uintptr_t window){if(!created)return false;bool ok=d.presentWindow(window,[&](int w,int h){drawDisplay(w,h,true);});if(!ok&&!d.activate()){error=d.error;failed=true;}return ok;}
 bool validate(){auto code=d.glGetError();if(code){error="GPU render error "+std::to_string(code);failed=true;}return valid();}
 uint64_t readbackCount()const{return readbacks;}
 bool sharedBlurActive()const{return sharedBlur.ready();}
#ifdef PHOSPHOR_TEST
 bool testPresent(int w,int h,int surface=0){if(!d.activate())return false;auto&target=testWindows[size_t(surface)];if(!allocate(target,w,h,false))return false;drawDisplay(w,h,true,&target);d.glFinish();return validate();}
 std::vector<unsigned char>testDisplay(int w,int h,bool flip=false,bool fit=false){if(!d.activate())return {};if(!allocate(displayTest,w,h,false))return {};d.clear(displayTest);presentation.begin(displayTest);presentation.texture("source",frameA,0);presentation.xy("sourceSize",float(frameA.width),float(frameA.height));presentation.xy("targetSize",float(w),float(h));presentation.i("flip",flip?1:0);presentation.draw();if(fit)drawDisplay(w,h,flip,&displayTest);std::vector<unsigned char>out(size_t(w)*h*4);d.bind(displayTest);d.glPixelStorei(GL_PACK_ALIGNMENT,1);d.glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,out.data());return out;}
#endif
 const std::vector<unsigned char>&read(bool bgr=false,bool alpha=false){
  if(!d.activate()){error=d.error;failed=true;pixels.clear();return pixels;}++readbacks;pixels.resize(size_t(frameA.width)*frameA.height*(alpha?4:3));d.bind(frameA);d.glPixelStorei(GL_PACK_ALIGNMENT,1);d.glReadPixels(0,0,frameA.width,frameA.height,alpha?(bgr?GL_BGRA:GL_RGBA):(bgr?GL_BGR:GL_RGB),GL_UNSIGNED_BYTE,pixels.data());auto code=d.glGetError();if(code){error="GPU render/readback error "+std::to_string(code);failed=true;}return pixels;
 }
 int width()const{return frameA.width;}int height()const{return frameA.height;}bool valid()const{return created&&!failed;}
 void reset(){layerResultValid.fill(false);for(auto&h:histories)h.valid=false;for(auto&h:feedbacks)h.valid=false;}
 void close(){
  if(!d.isOwner()){created=false;return;}
  auto closePasses=[&]{sharedBlur.close();lines.close();copy.close();blur.close();history.close();post.close();combine.close();spatial.close();spatialScreen.close();screenCombine.close();composite.close();feedbackPass.close();downsample.close();diffusion.close();crtPass.close();presentation.close();};
  if(d.activate()){
   #ifdef PHOSPHOR_TEST
   for(auto&t:testWindows)d.destroy(t);
#endif
   for(auto&t:layerResults)d.destroy(t);
   for(auto&h:feedbacks){d.destroy(h.a);d.destroy(h.b);}
   for(auto&h:histories){d.destroy(h.a);d.destroy(h.b);}
   for(auto*t:{&core,&smallCore,&glowA,&glowB,&lowPost,&feedbackDisplay,&uploaded,&nativeInk,&nativePost,&layerPost,&frameA,&frameB,&displayTest})d.destroy(*t);
   closePasses();
  }
  // Destroying this context releases its resources even if it could not be rebound.
  // Clear handles only after close so a different current context is never touched.
  d.close();closePasses();
  #ifdef PHOSPHOR_TEST
  for(auto&t:testWindows)t={};
#endif
  for(auto&t:layerResults)t={};layerResultValid.fill(false);
  for(auto&h:feedbacks)h={};for(auto&h:histories)h={};
  for(auto*t:{&core,&smallCore,&glowA,&glowB,&lowPost,&feedbackDisplay,&uploaded,&nativeInk,&nativePost,&layerPost,&frameA,&frameB,&displayTest})*t={};
  created=false;
 }

};
}
