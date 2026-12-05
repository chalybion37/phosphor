#include "../Source/VisualEngine.h"
#include <iostream>
#include <stdexcept>
using Pixels=std::vector<unsigned char>;
Pixels image(VisualEngine&e,const VisualState&s,float dt){Pixels p(e.w*e.h*3);e.render(s,.35f,.2f,.1f,dt,[&](int x,int y,int r,int g,int b){auto i=(y*e.w+x)*3;p[i]=r;p[i+1]=g;p[i+2]=b;});return p;}
double mean(const Pixels&a){double sum=0;for(auto p:a)sum+=p;return sum/a.size();}
double difference(const Pixels&a,const Pixels&b){double total=0;for(size_t i=0;i<a.size();++i)total+=std::abs(int(a[i])-int(b[i]));return total/a.size();}
void check(bool pass,const char*message){if(!pass)throw std::runtime_error(message);}
int main(){for(int scene=0;scene<12;++scene){VisualState s;s.scene=scene;s.paletteSpread=0;s.fxGrain=0;s.trails=0;VisualEngine base(180,320);base.spectrum.fill(.7f);for(int i=0;i<256;++i)base.waveform[i]=.5f*std::sin(i*.12f);for(int n=0;n<18;++n)image(base,s,1.f/30);
 auto a=base,b=base;auto left=s,right=s;left.hue=.02f;right.hue=.55f;if(scene==8){left.laserHues.fill(.02f);right.laserHues.fill(.55f);}double color=difference(image(a,left,0),image(b,right,0));a=base;b=base;left=s;right=s;left.zoom=.3f;right.zoom=.7f;double zoom=difference(image(a,left,0),image(b,right,0));std::cout<<"Scene "<<scene<<" paused color delta="<<color<<" zoom delta="<<zoom<<"\n";check(color>.25,"Color did not change a paused scene");check(zoom>.25,"Zoom did not change a paused scene");a=base;b=base;left=s;right=s;left.sceneExposure=1.f/3;right.sceneExposure=.55f;double low=mean(image(a,left,0)),high=mean(image(b,right,0));std::cout<<"Exposure scene "<<scene<<" mean="<<low<<" -> "<<high<<"\n";check(high>low*1.1,"Scene exposure did not raise illumination");}
 VisualState s;s.scene=8;s.fxMirror=0;s.trails=0;s.fxGrain=0;VisualEngine seed(270,480);seed.time=1.2;auto before=image(seed,s,1.f/30);
 for(auto member:{&VisualState::laserMirror,&VisualState::laserOverlap,&VisualState::laserBars,&VisualState::laserPoints,&VisualState::laserSweep,&VisualState::laserHaze,&VisualState::laserOffset}){auto a=seed,b=seed;auto left=s,right=s;left.*member=0;right.*member=1;double change=difference(image(a,left,0),image(b,right,0));std::cout<<"Laser control delta="<<change<<"\n";check(change>.1,"Laser control had no visible effect");}
 for(int count=1;count<=8;++count){auto a=seed;s.laserCount=count;double brightness=mean(image(a,s,0));check(brightness>.1,"Emitter count produced empty image");}std::cout<<"PASS: brighter exposure across 12 scenes; emitter counts 1-8;  all scenes recolor/zoom while paused; seven independent laser controls; post mirror disabled\n";
}
