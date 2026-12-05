#include "TraceTiming.h"
#include "MagneticOverlay.h"
#pragma once
#include "Flame.h"
#include "LiquidField.h"
#include "SacredGeometry.h"
#include "Portal3D.h"
#include "Symbols.h"
#include "SceneLineup.h"
#include "LineWidth.h"
#include "SpectrogramHD.h"
#include <array>
#include <cstring>
#include "FastPixels.h"
#include "SourceRaster.h"
#include "Scanlines.h"
// A deterministic compositor shared by preview, native stills and offline frames.
// Liquid/ferrofluid are artistic surface models, not fluid dynamics solvers.
class VisualEngine {
public:
 struct VectorChoice{int width=0,height=0,workers=0,geometry=-1,scene=-1,samples=0,sinceProbe=0;double serial=0,parallel=0;bool lastParallel=false;};VectorChoice vectorChoice;double vectorScaleMs=0,vectorInkMs=0,vectorBlendMs=0;
 struct CoreStroke{float x,y,xx,yy,width;std::array<float,3>color;};bool captureCore=false,geometryOnly=false,deferSourceRaster=false;uint64_t geometrySerial=0;std::vector<CoreStroke>coreStrokes;std::vector<float>coreRaster;
#ifdef PHOSPHOR_TEST
 double rasterMs=0,glowMs=0,historyMs=0,postMs=0,feedbackMs=0,emitMs=0;
#endif
 float nativeScanAmount=0,nativeScanSpacing=2,nativeScanWidth=1;bool useCustomGeometry=false;bool customSigil=false;double clipTraceSeconds=-1,lastClipTraceSeconds=-1;sigil::Settings lastSigil{};std::array<double,3>sigilPhases{};int customSolid=0;sacred::Shape customGeometry,artGeometry;double artClock=0,artSpinPhase=0;int artKey=-1;std::array<float,11>artSignature{};
 fastpixels::Tone tone;PortalTiling legacyTiling;Portal3D portal3D,depthGeometry3D;DriftMotion driftMotion;SpectrogramHD spectrogramHD;std::array<float,512>spectralFrame{};bool spectralReady=false;VisualState lastInput{};bool hasOutput=false;
 scope::Renderer scopeRenderer;scope::Frame scopeFrame;FerroSurface ferroSurface;surface3d::SceneView sceneView;Feedback feedbackLoop;
 int w,h; Flame flame; LiquidField liquid; double time=0; int lastScene=-1;float stroke=.8f,easedBass=0,cameraZoom=1;
 std::vector<float> previous,next,output,laserLayer,baseGlow,laserGlow,blurWork;VisualState lastState{};
 std::array<float,64> spectrum{}; std::array<float,256> waveform{}; std::array<float,64*256> waterfall{};int waterfallRow=0;
 VisualEngine(int width=360,int height=640):w(width),h(height),flame(width,height),previous(w*h*3),next(w*h*3),output(w*h*3){}
 // Changing the preview's pixel dimensions must not restart an intro or motion.
 void inheritMotion(VisualEngine&old){sigilPhases=old.sigilPhases;lastSigil=old.lastSigil;lastClipTraceSeconds=old.lastClipTraceSeconds;artSpinPhase=old.artSpinPhase;artClock=old.artClock;artGeometry=std::move(old.artGeometry);artKey=old.artKey;time=old.time;lastScene=old.lastScene;easedBass=old.easedBass;lastInput=old.lastInput;lastState=old.lastState;portal3D=std::move(old.portal3D);depthGeometry3D=std::move(old.depthGeometry3D);driftMotion=std::move(old.driftMotion);ferroSurface=std::move(old.ferroSurface);spectrogramHD=std::move(old.spectrogramHD);}
 void clear(){sigilPhases.fill(0);lastClipTraceSeconds=-1;hasOutput=false;portal3D.clear();depthGeometry3D.clear();driftMotion.clear();spectrogramHD.clear();scopeRenderer.clear();ferroSurface.clear();feedbackLoop.clear();liquid.reset();flame=Flame(w,h);std::fill(previous.begin(),previous.end(),0);time=0;artSpinPhase=0;artClock=0;artKey=-1;lastScene=-1;easedBass=0;waterfall.fill(0);waterfallRow=0;}
 static float clamp(float v){return std::clamp(v,0.f,1.f);}
 static std::array<float,3> palette(float hue,float brightness){return {brightness*(.55f+.45f*std::cos(6.283185f*hue)),brightness*(.55f+.45f*std::cos(6.283185f*(hue-.33333f))),brightness*(.55f+.45f*std::cos(6.283185f*(hue+.33333f)))};}
 void add(int x,int y,float v,float hue){if(x<0||y<0||x>=w||y>=h)return;auto c=palette(hue,v);size_t i=(size_t(y)*w+x)*3;for(int j=0;j<3;++j)next[i+j]+=c[j];}
 #if defined(__GNUC__) && !defined(__clang__)
 __attribute__((optimize("O3")))
 #endif
 void line(float x,float y,float xx,float yy,float v,float hue,const std::array<float,3>* rgb=nullptr){
  x=w*.5f+(x-w*.5f)*cameraZoom;y=h*.5f+(y-h*.5f)*cameraZoom;xx=w*.5f+(xx-w*.5f)*cameraZoom;yy=h*.5f+(yy-h*.5f)*cameraZoom;float vx=xx-x,vy=yy-y,near=0,far=1,radius=stroke*.5f;
  auto clip=[&](float o,float d,float max){if(std::abs(d)<.00001f)return o>=-radius-1&&o<=max+radius+1;float a=(-radius-1-o)/d,b=(max+radius+1-o)/d;if(a>b)std::swap(a,b);near=std::max(near,a);far=std::min(far,b);return far>=near;};if(!clip(x,vx,float(w-1))||!clip(y,vy,float(h-1)))return;xx=x+vx*far;yy=y+vy*far;x+=vx*near;y+=vy*near;vx=xx-x;vy=yy-y;float length=std::max(.00001f,std::hypot(vx,vy)),nx=-vy/length,ny=vx/length;int steps=std::max(1,int(std::ceil(length))),reach=int(std::ceil(radius));auto color=palette(hue,v);if(rgb&&(*rgb)[0]>=0)for(int c=0;c<3;++c)color[c]=(*rgb)[c]*v;if(captureCore)coreStrokes.push_back({x,y,xx,yy,stroke,color});if(geometryOnly||deferSourceRaster)return;
  for(int k=0;k<steps;++k){float f=float(k)/steps;for(int j=-reach;j<=reach;++j){float coverage=stroke<1.f?(j==0?std::max(0.f,stroke):0.f):clamp(radius+.5f-std::abs(float(j)));if(coverage<=0)continue;float px=x+vx*f+nx*j,py=y+vy*f+ny*j;int ix=fastpixels::rasterFloor(px),iy=fastpixels::rasterFloor(py);float dx=px-ix,dy=py-iy;for(int oy=0;oy<2;++oy)for(int ox=0;ox<2;++ox){int a=ix+ox,b=iy+oy;if(a<0||b<0||a>=w||b>=h)continue;float weight=(ox?dx:1-dx)*(oy?dy:1-dy)*coverage;size_t i=(size_t(b)*w+a)*3;for(int c=0;c<3;++c)next[i+c]+=color[c]*weight;}}}
 }
 void boxBlur(const std::vector<float>&source,std::vector<float>&dest,int radius){dest.resize(source.size());blurWork.resize(source.size());float divisor=1.f/(2*radius+1);for(int y=0;y<h;++y)for(int c=0;c<3;++c){float sum=0;for(int x=-radius;x<=radius;++x)if(x>=0&&x<w)sum+=source[(size_t(y)*w+x)*3+c];for(int x=0;x<w;++x){blurWork[(size_t(y)*w+x)*3+c]=sum*divisor;if(x-radius>=0)sum-=source[(size_t(y)*w+x-radius)*3+c];if(x+radius+1<w)sum+=source[(size_t(y)*w+x+radius+1)*3+c];}}for(int x=0;x<w;++x)for(int c=0;c<3;++c){float sum=0;for(int y=-radius;y<=radius;++y)if(y>=0&&y<h)sum+=blurWork[(size_t(y)*w+x)*3+c];for(int y=0;y<h;++y){dest[(size_t(y)*w+x)*3+c]=sum*divisor;if(y-radius>=0)sum-=blurWork[(size_t(y-radius)*w+x)*3+c];if(y+radius+1<h)sum+=blurWork[(size_t(y+radius+1)*w+x)*3+c];}}}
 void blur(const std::vector<float>&source,std::vector<float>&dest,int radius){fastpixels::glow(source,dest,w,h,radius);}
 static std::array<float,3> laserPalette(float hue,float value){hue-=std::floor(hue);float x=hue*6,c=value*(1-std::abs(std::fmod(x,2.f)-1));switch(int(x)){case 0:return {value,c,0};case 1:return {c,value,0};case 2:return {0,value,c};case 3:return {0,c,value};case 4:return {c,0,value};default:return {value,0,c};}}
 void tunnel(const VisualState&s,float bass){float t=float(time),scale=float(std::min(w,h));int count=1+int(std::round(s.tunnelLayers*15));sacred::Shape ring;const auto*chosen=&sacred::shape(s.tunnelShape);if(s.tunnelShape==0&&s.roundness<.8f){int n=5+int(s.roundness*90);for(int i=0;i<n;++i){float a=i*6.283185f/n,b=(i+1)*6.283185f/n;ring.push_back({std::cos(a),std::sin(a),std::cos(b),std::sin(b)});}chosen=&ring;}chosen=&legacyTiling.build(*chosen,s.tiles);const auto&shape=*chosen;for(int j=count-1;j>=0;--j){float z=std::fmod(j/float(count)+t*(.015f+s.flow*.025f),1.f),distance=std::pow(z,.5f+s.tunnelSpacing*2),radius=scale*.13f/(.15f+distance*(1+s.depth));radius*=1+bass*s.response*s.tunnelPulse*.6f;float bend=s.scene==5?.45f+s.tunnelBend*1.2f:s.tunnelBend*.65f,cx=w*.5f+std::sin(z*5+t*.4f)*scale*bend*.6f,cy=h*.5f+std::cos(z*4+t*.3f)*scale*bend*.3f,angle=(s.rotation-.5f)*6.283185f+t*(s.tunnelSpin-.5f)*.8f+z*(s.tunnelTwist+(s.scene==5?.5f:0.f))*6.283185f,ca=std::cos(angle),sa=std::sin(angle),value=(.05f+.5f*std::pow(1-z,1.4f))*(1+bass*s.response*.7f);for(const auto&segment:shape){float v=value*(segment.ornament?s.geometryOrnament:1);if(v<.001f)continue;line(cx+(segment.x1*ca-segment.y1*sa)*radius,cy+(segment.x1*sa+segment.y1*ca)*radius,cx+(segment.x2*ca-segment.y2*sa)*radius,cy+(segment.x2*sa+segment.y2*ca)*radius,v,s.hue+z*.25f);}}}
 static float smooth(float a,float b,float x){x=clamp((x-a)/(b-a));return x*x*(3-2*x);}
 void fluids(const VisualState&s,float bass,float mid,float high,float dt){
  float feed=.029f+s.fluidFeed*.014f,kill=.056f+s.fluidKill*.009f;liquid.advance(feed,kill,s.flow,dt);
  float t=float(time),scale=float(std::min(w,h)),zoom=cameraZoom,ca=std::cos((s.rotation-.5f)*6.283185f),sa=std::sin((s.rotation-.5f)*6.283185f);
  float domain=(s.scene==7?.25f+s.fluidScale*.8f:.5f+s.fluidScale*1.8f)*(.7f+s.density*.6f)/(1+bass*s.response*.18f),lx=std::cos(s.fluidLight*6.283185f),ly=std::sin(s.fluidLight*6.283185f);
  for(int y=0;y<h;++y)for(int x=0;x<w;++x){float u=(x-w*.5f)/scale/zoom,v=(y-h*.5f)/scale/zoom;float X=(u*ca-v*sa)*domain+.5f,Y=(u*sa+v*ca)*domain+.5f;
   X+=s.fluidFlow*.09f*std::sin(Y*5+t*.35f)+t*.012f*s.fluidFlow;Y+=s.fluidFlow*.08f*std::cos(X*4-t*.3f);
   auto surf=liquid.evaluate(X,Y);float value=surf[0],gx=surf[1],gy=surf[2];
   float threshold=.18f+s.detail*.16f,edge=smooth(threshold-.012f,threshold+.012f,value),thin=smooth(threshold+.032f,threshold+.05f,value);float ring=std::max(0.f,edge-thin),rim=std::exp(-std::pow((value-threshold)/.022f,2.f));
   float nx=-gx*(.025f+s.fluidRelief*.16f),ny=-gy*(.025f+s.fluidRelief*.16f),nz=1/std::sqrt(nx*nx+ny*ny+1);nx*=nz;ny*=nz;
   float environment=std::pow(clamp(.5f+.5f*(nx*lx+ny*ly)),2+10*s.fluidRoughness)*(1-.8f*s.fluidRoughness);float light=std::max(0.f,nx*lx*.6f+ny*ly*.6f+nz*.8f),spec=std::pow(std::max(0.f,nx*lx*.3f+ny*ly*.3f+nz*.905f),8+80*(1-s.fluidRoughness));
   float film=.5f+.5f*std::sin(X*2.8f+Y*1.7f+t*.12f+value*(5+s.density*12)+high*s.response*.2f);auto dye=palette(s.hue+(film-.5f)*.035f,.95f);auto channel=palette(s.hue+.5f+value*.08f,1.f);std::array<float,3> c{};
   for(int k=0;k<3;++k){float base=dye[k]*(.55f+.45f*light);float black=.008f+channel[k]*.12f;c[k]=base*(1-edge*.995f)+black*edge+rim*channel[k]*.42f+spec*rim*(.1f+s.fluidRelief*.4f)+environment*(1-edge)*.65f;if(s.scene==7)c[k]=dye[k]*(1-edge*.99f)+rim*channel[k]*.3f+environment*.2f;}
   // A slowly breathing magnetic-looking lens; audio changes the lens and ridges.
   float rr=std::sqrt(u*u+v*v),lens=1-smooth(.48f+s.depth*.4f+bass*s.response*.05f,.64f+s.depth*.4f,rr);float bg=.012f+.012f*std::sin(X*3+Y*4+t);
   size_t i=(size_t(y)*w+x)*3;for(int k=0;k<3;++k)next[i+k]=clamp(c[k]*(1.05f+mid*s.response*.25f)*lens+bg*(1-lens));
  }
 }
 void lightRay(float ox,float oy,float angle,float width,float brightness,float hue,float haze){
  ox=w*.5f+(ox-w*.5f)*cameraZoom;oy=h*.5f+(oy-h*.5f)*cameraZoom;float dx=std::cos(angle),dy=std::sin(angle),length=std::sqrt(float(w*w+h*h))*2.5f;auto color=laserPalette(hue,brightness);int radius=std::min(72,std::max(1,int((width*cameraZoom+haze*9)*.5f)));float sigma=std::max(.12f,width*cameraZoom*.3f),coverage=std::min(1.f,std::max(0.f,width*cameraZoom));
  float near=0,far=1.e6f;auto clip=[&](float origin,float direction,float maximum){if(std::abs(direction)<.00001f)return origin>=-radius&&origin<=maximum+radius;float a=(-radius-origin)/direction,b=(maximum+radius-origin)/direction;if(a>b)std::swap(a,b);near=std::max(near,a);far=std::min(far,b);return far>=near;};if(!clip(ox,dx,float(w-1))||!clip(oy,dy,float(h-1)))return;
  std::array<std::array<float,3>,145> weights{};for(int j=-radius;j<=radius;++j){float distance=float(j*j),core=std::exp(-distance/(2*sigma*sigma)),fog=haze*.08f*std::exp(-distance/(2*(sigma+5)*(sigma+5)));for(int k=0;k<3;++k)weights[j+radius][k]=(color[k]*core+core*core*brightness*.12f)*coverage+color[k]*fog;}
  for(int t=std::max(0,int(near));t<=int(far);++t){float x=ox+dx*t,y=oy+dy*t;for(int j=-radius;j<=radius;++j){float px=x-dy*j,py=y+dx*j;int ix=fastpixels::rasterFloor(px),iy=fastpixels::rasterFloor(py);if(ix<0||iy<0||ix>=w-1||iy>=h-1)continue;float fx=px-ix,fy=py-iy;float falloff=1/(1+t*.00025f);size_t i=(size_t(iy)*w+ix)*3;for(int k=0;k<3;++k){float v=weights[j+radius][k]*falloff;next[i+k]+=v*(1-fx)*(1-fy);next[i+3+k]+=v*fx*(1-fy);next[i+w*3+k]+=v*(1-fx)*fy;next[i+w*3+3+k]+=v*fx*fy;}}}
 }
 void lasers(const VisualState&s,float bass,float mid,float high){
  float t=float(time),sweep=.12f+s.laserSweep*.55f,cross=-.18f+s.laserOverlap*.52f,offset=(s.laserOffset-.5f)*6.283185f;
  float left=-1.570796f+cross+std::sin(t*.8f)*sweep+(s.rotation-.5f)*1.4f;
  float independent=-1.570796f-cross+std::sin(t*.63f+offset+1.1f)*sweep-(s.rotation-.5f)*1.4f;
  float right=independent*(1-s.laserMirror)+(-3.14159265f-left+offset*.3f)*s.laserMirror;
  for(int emitter=0;emitter<std::clamp(s.laserCount,1,8);++emitter){int side=emitter%2;float ox=w*s.laserX[emitter],oy=h*s.laserY[emitter],aim=side?right:left,hue=s.laserHues[std::clamp(s.laserColors[emitter],0,3)];int count=4+int(s.density*32);float spread=.04f+s.depth*.85f;
   if(s.laserPoints>.001f)for(int j=0;j<count;++j){float u=j/float(count-1)-.5f,deviation=u*spread+std::sin(t*1.2f+j*.6f)*.025f*s.detail,angle=aim+deviation*(side?1-2*s.laserMirror:1);lightRay(ox,oy,angle,linewidth::render(s.lineWidth,w,h),s.laserPoints*(.25f+bass*s.response*.7f+high*.1f),hue,s.laserHaze);}
   if(s.laserBars>.001f){int bars=1+int(s.density*2);for(int j=0;j<bars;++j){float swing=std::sin(t*.45f+j*2.1f)*(.1f+s.laserSweep*.18f),angle=side?(independent+std::sin(t*.45f+j*2.1f+1)*(.1f+s.laserSweep*.18f))*(1-s.laserMirror)+(-3.14159265f-left-swing+offset*.3f)*s.laserMirror:left+swing;lightRay(ox,oy,angle,w*(.008f+s.laserBars*.07f),s.laserBars*(.25f+mid*s.response*.3f),hue,s.laserHaze*.6f);}}
  }
 }
 static VisualState withoutLasers(VisualState v){v.feedback=FeedbackSettings{};v.feedbackReset=0;v.laserOn=false;v.laserOverlay=false;v.laserOpacity=0;v.laserCount=0;v.laserX.fill(0);v.laserY.fill(0);v.laserHues.fill(0);v.laserColors.fill(0);v.laserMirror=v.laserOverlap=v.laserBars=v.laserPoints=v.laserSweep=v.laserHaze=v.laserOffset=0;return v;}
 template<class Pixel>void render(const VisualState&rawInput,float bass,float mid,float high,float dt,Pixel put,bool liveFrame=false){auto input=rawInput;input.scene=lineup::active(input.scene);
#ifdef PHOSPHOR_TEST
 double phaseTimer=juce::Time::getMillisecondCounterHiRes();
#endif

  if(hasOutput&&input.portalReset!=lastInput.portalReset){std::fill(previous.begin(),previous.end(),0.f);feedbackLoop.clear();}if(lastScene!=input.scene)artSpinPhase=0;if(lastScene!=input.scene||input.portalReset!=lastInput.portalReset){artClock=0;artKey=-1;}if(lastScene!=input.scene){portal3D.clear();depthGeometry3D.clear();driftMotion.clear();spectrogramHD.clear();}auto s=driftMotion.apply(input,bass,mid,high,((input.scene==12||input.scene==13)&&input.artStill)?0.f:dt);
  bool clipChanged=clipTraceSeconds!=lastClipTraceSeconds;lastClipTraceSeconds=clipTraceSeconds;if(hasOutput&&!clipChanged&&dt<=0&&lastScene==s.scene&&std::memcmp(&input,&lastInput,sizeof(input))==0){fastpixels::emit(output,w,h,put);return;}
  auto currentBase=withoutLasers(s),priorBase=withoutLasers(lastState);bool laserEdit=hasOutput&&!clipChanged&&dt<=0&&lastScene==s.scene&&std::memcmp(&currentBase,&priorBase,sizeof(s))==0;
  if(dt<=0&&lastScene==s.scene&&!laserEdit){std::fill(previous.begin(),previous.end(),0);flame=Flame(w,h);}
  if(lastScene!=s.scene){std::fill(previous.begin(),previous.end(),0);flame=Flame(w,h);lastScene=s.scene;scopeRenderer.clear();liquid.reset();ferroSurface.clear();easedBass=0;}
  if(captureCore)coreStrokes.clear();
  deferSourceRaster=captureCore&&!geometryOnly&&cpurender::requested>1&&(s.scene==4||s.scene==5||s.scene==12||s.scene==13);
  dt=liveFrame?std::max(0.f,dt):std::clamp(dt,0.f,.1f);bass=clamp(bass);mid=clamp(mid);high=clamp(high);time+=dt*(.25+s.flow*1.7);float t=float(time),scale=float(std::min(w,h));stroke=linewidth::render(s.lineWidth,w,h);cameraZoom=s.view.enabled?1.f:std::exp2((s.zoom-.5f)*6);
  VisualState content=s;if(s.view.enabled)content.zoom=.5f;
  if(!laserEdit){if(!geometryOnly)std::fill(next.begin(),next.end(),0);
  if(s.scene<4){flame.render(content,bass,mid,high,dt,[&](int x,int y,int r,int g,int b){size_t i=(size_t(y)*w+x)*3;next[i]=r/255.f;next[i+1]=g/255.f;next[i+2]=b/255.f;});}
  else if(s.scene==6||s.scene==7){easedBass+=(bass-easedBass)*(1-std::exp(-dt*6));if(s.scene==6&&s.ferro.mode==0)ferroSurface.render(next,w,h,s.ferro,s.view,float(time),easedBass*s.response,dt,s.rotation,s.density,s.hue,std::exp2((s.zoom-.5f)*6));else fluids(content,easedBass,mid,high,dt);
  }else if(s.scene==4||s.scene==5){
   if(s.portal.enabled){cameraZoom=1;if(useCustomGeometry&&s.depthGeometry)depthGeometry3D.render(w,h,s,bass,mid,high,dt,[&](float x,float y,float xx,float yy,float v,float hue){float previousStroke=stroke;if(s.geometryReference==1&&depthGeometry3D.projectedInkWidth>0)stroke=depthGeometry3D.projectedInkWidth;line(x,y,xx,yy,v*depthGeometry3D.inkOpacity,hue,&depthGeometry3D.inkColor);stroke=previousStroke;});auto inscription=s;if(useCustomGeometry&&!s.sigilDepthCopies){inscription.tunnelLayers=0;inscription.portal.endlessTravel=false;inscription.tunnelBend=0;inscription.portal.travel=.5f;}portal3D.render(w,h,inscription,bass,mid,high,dt,[&](float x,float y,float xx,float yy,float v,float hue){float old=stroke;if(useCustomGeometry||s.geometryReference==1){if(portal3D.projectedInkWidth>0)stroke=portal3D.projectedInkWidth*(.35f+s.inkSize*1.3f);else if(s.inkMode>=2){stroke=(1.5f+s.inkSize*13.f)*std::min(w,h)/1080.f;if(s.inkMode==3){float angle=std::atan2(yy-y,xx-x);stroke*=.3f+.9f*std::abs(std::sin(angle-.7f));}}}line(x,y,xx,yy,v*portal3D.inkOpacity,hue,&portal3D.inkColor);stroke=old;},useCustomGeometry?&customGeometry:nullptr);}else tunnel(content,bass);
  }else if(s.scene==12||s.scene==13){
   artClock=clipTraceSeconds>=0?clipTraceSeconds:artClock+dt;bool circle=s.sigil.enabled&&(s.scene==12||customSigil),circleChanged=false;if(circle){circleChanged=artKey<0||std::memcmp(&lastSigil,&s.sigil,sizeof(s.sigil))!=0;lastSigil=s.sigil;for(int k=0;k<3;++k)if(!s.artStill&&dt>0&&s.sigil.rings[k].spin!=.5f){sigilPhases[k]=std::remainder(sigilPhases[k]+dt*(s.sigil.rings[k].spin-.5f)*.15,1.);circleChanged=true;}}if(!s.artStill)artSpinPhase=std::remainder(artSpinPhase+dt*(s.artSpin-.5f)*.15,1.);int solid=s.scene==13?customSolid:s.artSolid;float yaw=s.solidYaw+(solid?float(artSpinPhase):0);std::array<float,11>signature{float(s.scene),float(s.artSymbol),float(s.artArrangement),s.artCount,s.artSpread,float(s.artOrder),float(s.artDirection),float(solid),yaw,s.solidPitch,float(circle)};if(artKey<0||signature!=artSignature||circleChanged){artSignature=signature;artKey=1;auto base=circle?sigil::build(s.sigil,sigilPhases):solid?platonic::project(solid,yaw,s.solidPitch):(s.scene==13||s.artSymbol==21?customGeometry:symbols::build(s.artSymbol));artGeometry=circle?base:symbols::arrange(base,s.artArrangement,s.artCount,s.artSpread);if(!circle&&s.artOrder&&artGeometry.size()<12000&&!artGeometry.empty()){sacred::Shape remaining=std::move(artGeometry);float x=remaining.front().x1,y=remaining.front().y1;while(!remaining.empty()){size_t best=0;float distance=1e9f;bool flip=false;for(size_t i=0;i<remaining.size();++i){auto&v=remaining[i];float a=std::hypot(v.x1-x,v.y1-y),b=std::hypot(v.x2-x,v.y2-y);if(std::min(a,b)<distance){distance=std::min(a,b);best=i;flip=b<a;}if(distance<1e-5f)break;}auto v=remaining[best];if(flip){std::swap(v.x1,v.x2);std::swap(v.y1,v.y2);}artGeometry.push_back(v);x=v.x2;y=v.y2;remaining.erase(remaining.begin()+std::ptrdiff_t(best));}}if(s.artDirection){std::reverse(artGeometry.begin(),artGeometry.end());for(auto&v:artGeometry){std::swap(v.x1,v.x2);std::swap(v.y1,v.y2);}}}const auto&shape=artGeometry;if(circle)stroke*=.85f+s.sigil.weight*1.3f;auto art=s;if(circle){float fit=std::min(1.f,float(w)/float(h)*1.25f);art.portal.radius=((.35f+s.portal.radius*2.2f)*fit-.35f)/2.2f;}art.portal.enabled=true;art.portal.autoTrace=false;art.portal.still=true;art.portal.rigSpin=.5f;art.tunnelSpin=.5f;art.rotation=s.rotation+(s.artPose-.5f)+(solid?0.f:float(artSpinPhase));art.portal.trace=s.artTrace;float fade=1;if(s.artAuto&&!s.portal.unifiedTrace){double draw=tracetime::seconds(s.artSpeed),hold=.2+s.artHold*8,tail=.1+s.artFade*5,cycle=draw+hold+tail,t=s.artAuto==2?std::fmod(artClock,cycle):artClock;art.portal.trace=float(std::clamp(t/draw,0.,1.));if(s.artAuto==2&&t>draw+hold)fade=float(1-(t-draw-hold)/tail);}if(s.portal.unifiedTrace){art.portal.trace=s.portal.trace;art.portal.autoTrace=s.portal.autoTrace;art.portal.traceSpeed=s.portal.traceSpeed;}if(!s.artDepth){art.tunnelLayers=0;art.portal.travel=.5f;art.tunnelBend=0;}cameraZoom=1;portal3D.render(w,h,art,bass,mid,high,dt,[&](float x,float y,float xx,float yy,float v,float hue){line(x,y,xx,yy,v*fade,hue);},&shape);
  }else if(s.scene==8){
   // The independent laser layer is composited after scene color grading.
  }else if(s.scene==10){
   auto frame=spectralFrame;if(!spectralReady)for(int i=0;i<512;++i){float x=i*63.f/511;int j=int(x);frame[i]=spectrum[j]*(1-(x-j))+spectrum[std::min(63,j+1)]*(x-j);}spectrogramHD.render(next,w,h,s,frame,dt,cameraZoom);
  }else if(s.scene==11){
   scopeRenderer.render(next,w,h,s.scope,scopeFrame,s.hue,s.response,s.rotation,cameraZoom,dt,waveform);
  }else{
   int count=16+int(s.density*48);for(int j=0;j<count;++j){float a=j*6.283185f/count-t*.12f+(s.rotation-.5f)*6.283185f,inner=scale*.25f,outer=inner+scale*.35f*spectrum[j*64/count]*s.response;line(w*.5f+std::cos(a)*inner,h*.5f+std::sin(a)*inner,w*.5f+std::cos(a)*outer,h*.5f+std::sin(a)*outer,.75f,s.hue+j*.005f);}
  }

  }
  if(!laserEdit&&deferSourceRaster)sourceraster::draw(coreStrokes,next,w,h);
  deferSourceRaster=false; // Later laser overlays draw into a separate raster.
  if(!laserEdit&&s.view.enabled&&!(s.scene==6&&s.ferro.mode==0)&&!((s.scene==4||s.scene==5)&&s.portal.enabled)&&s.scene!=12&&s.scene!=13)sceneView.render(next,w,h,s.view,float(time),std::exp2((s.zoom-.5f)*6));
  if(geometryOnly){lastState=s;lastInput=input;hasOutput=true;++geometrySerial;return;}
  bool lasersActive=s.laserOn&&(s.scene==8||s.laserOverlay);if(lasersActive){laserLayer.resize(next.size());next.swap(laserLayer);std::fill(next.begin(),next.end(),0);lasers(s,bass,mid,high);next.swap(laserLayer);if(s.view.enabled){auto view=s.view;view.depth=0;sceneView.render(laserLayer,w,h,view,float(time),std::exp2((s.zoom-.5f)*6));}}
#ifdef PHOSPHOR_TEST
 rasterMs=juce::Time::getMillisecondCounterHiRes()-phaseTimer;phaseTimer=juce::Time::getMillisecondCounterHiRes();
#endif
if(captureCore)coreRaster=next;int glowSize=std::max(1,int(std::min(w,h)*(.002f+s.glowRadius*.045f)));if(s.phosphorGlow>.001f){if(!laserEdit)blur(next,baseGlow,glowSize);if(lasersActive)blur(laserLayer,laserGlow,glowSize);}
#ifdef PHOSPHOR_TEST
 glowMs=juce::Time::getMillisecondCounterHiRes()-phaseTimer;phaseTimer=juce::Time::getMillisecondCounterHiRes();
#endif
  // Recursive zoom/rotation creates fading echoes. Bilinear history avoids hard steps.
  if(!laserEdit){float decay=s.trailSeconds>0?(s.trails<=0?0:std::exp(-std::max(0.f,dt)/(s.trailSeconds*s.trails))):(s.scene<4||s.scene==10||((s.scene==4||s.scene==5)&&s.portal.enabled&&s.trails<.0001f))?0:std::pow(.12f+.86f*s.trails,dt*30),angle=(s.rotation-.5f)*dt*.3f,ca=std::cos(angle),sa=std::sin(angle),zoom=s.trailSeconds>0?std::exp(dt*s.trailZoom):1+dt*(s.zoom-.45f)*.12f;
  if(decay==0&&s.scene!=6&&s.scene!=7)fastpixels::clampFrame(next);else fastpixels::history(next,previous,w,h,s,dt,decay,ca,sa,zoom);
  previous.swap(next);}
#ifdef PHOSPHOR_TEST
 historyMs=juce::Time::getMillisecondCounterHiRes()-phaseTimer;phaseTimer=juce::Time::getMillisecondCounterHiRes();
#endif
  auto sample=[&](float x,float y,int channel){if(x<0||y<0||x>=w-1||y>=h-1)return 0.f;int ix=int(x),iy=int(y);float a=x-ix,b=y-iy;size_t i=(size_t(iy)*w+ix)*3+channel;return previous[i]*(1-a)*(1-b)+previous[i+3]*a*(1-b)+previous[i+w*3]*(1-a)*b+previous[i+w*3+3]*a*b;};
  bool simplePost=!lasersActive&&s.fxGlitch==0&&s.fxRGB==0&&s.fxWarp==0&&s.fxMirror==0;if(simplePost)fastpixels::post(previous,baseGlow,output,w,h,s,t,tone,captureCore?&coreRaster:nullptr);else for(int y=0;y<h;++y){uint32_t band=uint32_t(y/((s.fxGlitch>.5f)?12:38))*747796405u+uint32_t(t*11)*2891336453u;band=(band^(band>>16))*2246822519u;float jump=(band%100)<int(s.fxGlitch*35)?(float((band>>8)%200)/100-1)*w*.15f*s.fxGlitch:0;
   for(int x=0;x<w;++x){size_t i=(size_t(y)*w+x)*3;float px=x+jump,py=float(y);if(s.fxWarp>0){px+=std::sin(y*.013f+t)*w*.035f*s.fxWarp;py+=std::cos(x*.017f-t)*h*.018f*s.fxWarp;}if(s.fxMirror>0)px=px*(1-s.fxMirror)+(w*.5f+std::abs(px-w*.5f))*s.fxMirror;
    uint32_t hash=(uint32_t(x)*374761393u+uint32_t(y)*668265263u+uint32_t(t*30)*1274126177u);hash=(hash^(hash>>13))*1274126177u;float noise=(float(hash&65535)/65535-.5f)*s.fxGrain*.12f;
    float dx=(x-w*.5f)/w,dy=(y-h*.5f)/h,vig=1-s.fxVignette*std::min(1.f,(dx*dx+dy*dy)*2),scan=scanlines::factor(s.fxScan,s.scanSpacing,s.scanWidth,y,w,h);
    for(int k=0;k<3;++k){float shift=(k-1)*s.fxRGB*w*.018f;float value=(px==x&&py==y&&shift==0)?previous[i+k]:sample(px+shift,py,k);if(s.phosphorGlow>.001f)value+=baseGlow[i+k]*s.phosphorGlow*3.5f;if(s.sceneIllumination>0){int radius=std::max(2,w/90);float halo=sample(px-radius,py,k)+sample(px+radius,py,k)+sample(px,py-radius,k)+sample(px,py+radius,k);value+=halo*.18f*s.sceneIllumination;}if(s.fxBloom>0){float glow=0;int radius=std::max(2,w/180);for(int oy:{-radius,radius})for(int ox:{-radius,radius})glow+=sample(px+ox,py+oy,k);value+=std::max(0.f,glow*.25f-.25f)*s.fxBloom*.6f;}output[i+k]=std::max(0.f,(value+noise)*scan*vig);}
    float r=output[i],g=output[i+1],b=output[i+2],hi=std::max({r,g,b}),lo=std::min({r,g,b}),delta=hi-lo;float rawHue=s.hue;if(delta>.00001f){if(hi==r)rawHue=(g-b)/delta/6;else if(hi==g)rawHue=((b-r)/delta+2)/6;else rawHue=((r-g)/delta+4)/6;}float offset=rawHue-s.hue;offset-=std::floor(offset+.5f);float hue=s.hue+offset*s.paletteSpread;hue-=std::floor(hue);float sat=(hi>.00001f?delta/hi:0)*s.sceneSat,bright=(1-std::exp(-hi*std::exp2(-2+6*s.sceneExposure)))*s.sceneBright;float chroma=bright*sat,hue6=hue*6,secondary=chroma*(1-std::abs(std::fmod(hue6,2.f)-1)),base=bright-chroma;int sector=int(hue6);std::array<float,3> rgb{};switch(sector){case 0:rgb={chroma,secondary,0};break;case 1:rgb={secondary,chroma,0};break;case 2:rgb={0,chroma,secondary};break;case 3:rgb={0,secondary,chroma};break;case 4:rgb={secondary,0,chroma};break;default:rgb={chroma,0,secondary};break;}for(int k=0;k<3;++k)output[i+k]=clamp(rgb[k]+base);
    if(lasersActive){std::array<float,3> light;float peak=0;for(int k=0;k<3;++k){light[k]=laserLayer[i+k]+(s.phosphorGlow>.001f?laserGlow[i+k]*s.phosphorGlow*3.5f:0);peak=std::max(peak,light[k]);}float gain=peak>.000001f?(1-std::exp(-peak*std::exp2(-2+6*s.sceneExposure)))/peak*s.laserOpacity*s.sceneBright:0;for(int k=0;k<3;++k)output[i+k]=clamp(1-(1-output[i+k])*(1-light[k]*gain));}

   }
  }
#ifdef PHOSPHOR_TEST
 postMs=juce::Time::getMillisecondCounterHiRes()-phaseTimer;phaseTimer=juce::Time::getMillisecondCounterHiRes();
#endif
feedbackLoop.process(output,w,h,s.feedback,dt,s.feedbackReset);if(s.scene==6&&s.ferro.mode==0)magnetic::overlay(output,w,h,s.ferro.magnets,s.view,float(time),std::exp2((s.zoom-.5f)*6));
#ifdef PHOSPHOR_TEST
 feedbackMs=juce::Time::getMillisecondCounterHiRes()-phaseTimer;phaseTimer=juce::Time::getMillisecondCounterHiRes();
#endif
fastpixels::emit(output,w,h,put);
#ifdef PHOSPHOR_TEST
 emitMs=juce::Time::getMillisecondCounterHiRes()-phaseTimer;
#endif
lastState=s;lastInput=input;hasOutput=true;
 }
};
