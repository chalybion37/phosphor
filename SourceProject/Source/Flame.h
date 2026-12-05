#include "Sigil.h"
#pragma once
#include <vector>
#include <array>
#include "Feedback.h"
#include "FerroSurface.h"
#include "Oscilloscope.h"
#include "VisualMotion.h"
#include "PortalTiling.h"
#include <cmath>
#include <cstdint>
#include <algorithm>
struct VisualState {float trailSeconds=0,trailZoom=0,apertureAmount=0,apertureRadius=.7f,apertureSoftness=.25f;float scanSpacing=2,scanWidth=1;int depthPaletteCount=0,depthPaletteMode=0;std::array<std::array<float,3>,5> depthPalette{};double sigilClock=-1;int geometryReference=0;bool depthGeometry=true,sigilDepthCopies=false;std::array<float,16>ringTurns{};int inkMode=0;float inkSize=.5f; float flow=.35f,density=.6f,detail=.55f,depth=.5f,trails=.75f,hue=.52f,response=.6f,blend=.3f,dissolve=0,zoom=.5f,rotation=.5f; float fluidScale=.5f,fluidFeed=.5f,fluidKill=.5f,fluidFlow=.4f,fluidRelief=.55f,fluidRoughness=.3f,fluidLight=.3f,lineWidth=.35f,roundness=1.f,fxGlitch=0,fxRGB=0,fxScan=0,fxGrain=.08f,fxBloom=.25f,fxWarp=0,fxMirror=0,fxVignette=.25f; float sceneSat=1,sceneBright=1,paletteSpread=.35f,laserMirror=1,laserOverlap=.7f,laserBars=.45f,laserPoints=.8f,laserSweep=.65f,laserHaze=.35f,laserOffset=.5f; float sceneExposure=.55f,sceneIllumination=.45f;int laserCount=2;std::array<float,8> laserX{.18f,.82f,.32f,.68f,.1f,.9f,.44f,.56f},laserY{.91f,.91f,.91f,.91f,.91f,.91f,.91f,.91f};float tunnelLayers=.25f,tunnelSpacing=.5f,tunnelSpin=.5f,tunnelTwist=.15f,tunnelBend=.15f,tunnelPulse=.3f,geometryOrnament=.65f,phosphorGlow=.45f,glowRadius=.4f,laserOpacity=.85f;bool laserOn=true,laserOverlay=false;int tunnelShape=0;std::array<float,4>laserHues{.5f,.88f,.1f,.33f};std::array<int,8>laserColors{0,1,2,3,0,1,2,3};TileSettings tiles;PortalSettings portal;DriftSettings drift;SpectrogramSettings spectrogram;uint32_t portalReset=0;scope::Settings scope;FerroSettings ferro;surface3d::View view;FeedbackSettings feedback;uint32_t feedbackReset=0;sigil::Settings sigil;int artSolid=0;float solidYaw=.58f,solidPitch=.55f;bool artStill=true;float artPose=.5f;int artSymbol=0,artArrangement=0,artAuto=0,artDirection=0,artOrder=0,artDepth=0;float artCount=.35f,artSpread=.65f,artSpin=.5f,artTrace=1,artSpeed=.4f,artHold=.4f,artFade=.3f;int scene=0; };
// Original flame/feedback renderer. No Apophysis or Neon source/assets used.
class Flame {
public:
 int w,h; std::vector<float> energy,red,green,blue; uint32_t seed=0x12345678; double time=0; float px=0,py=0;
 Flame(int width=720,int height=405):w(width),h(height),energy(w*h),red(w*h),green(w*h),blue(w*h){}
 float randf(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return (seed>>8)*(1.f/16777216.f);}
 void clear(){std::fill(energy.begin(),energy.end(),0); std::fill(red.begin(),red.end(),0);std::fill(green.begin(),green.end(),0);std::fill(blue.begin(),blue.end(),0);}
 void point(float x,float y,float e,float hue){
  int ix=int(x),iy=int(y);if(ix<0||iy<0||ix>=w||iy>=h)return;auto i=iy*w+ix;
  float r=.5f+.5f*std::cos(6.283185f*hue),g=.5f+.5f*std::cos(6.283185f*(hue-.33333f)),b=.5f+.5f*std::cos(6.283185f*(hue+.33333f));
  energy[i]+=e;red[i]+=e*r;green[i]+=e*g;blue[i]+=e*b;
 }
 template<class Pixel> void render(const VisualState&s,float bass,float mid,float high,float dt,Pixel put){
  time+=dt*(.09+s.flow*.65);float t=float(time),decay=std::pow(.35f+.635f*s.trails,dt*30);
  for(size_t i=0;i<energy.size();++i){energy[i]*=decay;red[i]*=decay;green[i]*=decay;blue[i]*=decay;}
  float angle=(s.rotation-.5f)*6.283f+.13f*t,ca=std::cos(angle),sa=std::sin(angle);
  float scale=h*.31f*std::exp2((s.zoom-.5f)*6)*(1+bass*s.response*.25f);
  int count=int(22000+s.density*78000);float x=px,y=py;
  for(int n=0;n<count;++n){
   int k=int(randf()*4);float a=k*1.5707963f+.18f*std::sin(t*.43f+k),c=std::cos(a),d=std::sin(a);
   float u=.56f*(c*x-d*y)+.54f*std::cos(k*1.7f+t*.11f),v=.56f*(d*x+c*y)+.54f*std::sin(k*1.7f+t*.13f);
   float r2=u*u+v*v+.12f, r=std::sqrt(r2),sw=r2*(1.2f+s.detail*1.4f)+t*.14f;
   float xx=u, yy=v;
   switch(s.scene){
    case 0: xx=u*std::sin(sw)-v*std::cos(sw);yy=u*std::cos(sw)+v*std::sin(sw);break;
    case 1: xx=std::sin(u*2.3f+v*.3f);yy=std::sin(v*2.1f-u*.4f);break;
    case 2: xx=u/r;yy=v/r;xx+=.25f*std::sin(v*4+t);yy+=.25f*std::sin(u*4-t);break;
    default:xx=u*std::cos(r2)-v*std::sin(r2);yy=u*std::sin(r2)+v*std::cos(r2);break;
   }
   float mix=.36f+s.detail*.45f;x=u*(1-mix)+xx*mix;y=v*(1-mix)+yy*mix;
   if(!std::isfinite(x)||!std::isfinite(y)||std::abs(x)>20||std::abs(y)>20){x=0;y=0;continue;}
   if(n<24)continue;
   float perspective=1.f/(1.2f+s.depth*.22f*std::sin(x*2+y+t));
   float sx=w*.5f+(x*ca-y*sa)*scale*perspective,sy=h*.5f+(x*sa+y*ca)*scale*perspective;
   point(sx,sy,(1-s.blend)*.5f,s.hue+k*.065f+mid*s.response*.1f+y*.06f);
  }px=x;py=y;
  // Continuous perspective ribbons give the flame a second, Neon-inspired motion layer.
  for(int j=0;j<8;++j)for(int n=0;n<1800;++n){float q=n/1799.f,z=q*7+.15f;
   float a=q*10+j*.785398f+t*(.5f+s.flow),rad=(.55f+.22f*std::sin(q*19+t+j))*(.4f+s.depth)*h/z;
   float sx=w*.5f+std::cos(a)*rad,sy=h*.5f+std::sin(a)*rad*.72f;
   point(sx,sy,s.blend*(.3f+bass*s.response)*(.5f+q),s.hue+q*.2f+j*.04f+high*.1f);
  }
  for(int yy=0;yy<h;++yy)for(int xx=0;xx<w;++xx){int i=yy*w+xx;float e=energy[i];
   float glow=0,gr=0,gg=0,gb=0;
   if(xx>1&&xx<w-2&&yy>1&&yy<h-2){int ids[]={i-2,i+2,i-2*w,i+2*w};for(auto a:ids){glow+=energy[a]*.055f;gr+=red[a]*.055f;gg+=green[a]*.055f;gb+=blue[a]*.055f;}}
   float total=e+glow,bright=std::min(1.f,std::log1p(total)*.24f);float den=std::max(.0001f,total);
   put(xx,yy,std::clamp(int(255*bright*std::pow((red[i]+gr)/den,.65f)),0,255),std::clamp(int(255*bright*std::pow((green[i]+gg)/den,.65f)),0,255),std::clamp(int(255*bright*std::pow((blue[i]+gb)/den,.65f)),0,255));
  }
 }
};
