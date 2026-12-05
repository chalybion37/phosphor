#pragma once
#ifdef PHOSPHOR_TEST
#include "StressScene052.h"
#include <ctime>
bool cpu053SmokeTest(){using namespace check035;
 yes(cpurender::effective(0)==cpurender::available(),"053 Auto worker budget remains capped");
 for(int count:{1,3,8}){
  std::vector<Image>reference;
  for(int workers:{1,4,8}){Processor p;stress052::configure(p,count);p.renderWorkers.store(workers);SceneStack stack(false,true);double total=0,source=0,cpuMs=0;
   for(int frame=0;frame<8;++frame){double time=frame/30.;p.bass.store(.2f+.03f*std::sin(float(time)));p.mid.store(.15f);p.high.store(.1f);auto start=Time::getMillisecondCounterHiRes();auto cpu=std::clock();auto image=stack.render(p,p.modulationAt(time,time*2),time,1.f/30,1080,1920);yes(image.isValid()&&stack.lastWork.strokes>count*128,"053 CPU stress workload absent");total+=Time::getMillisecondCounterHiRes()-start;cpuMs+=1000.*double(std::clock()-cpu)/CLOCKS_PER_SEC;source+=stack.lastWork.source;
    if(workers==1)reference.push_back(image);else{Image::BitmapData a(reference[size_t(frame)],Image::BitmapData::readOnly),b(image,Image::BitmapData::readOnly);int difference=0;for(int y=0;y<a.height;++y)for(int x=0;x<a.width*3;++x)difference=std::max(difference,std::abs(int(a.getLinePointer(y)[x])-int(b.getLinePointer(y)[x])));yes(difference==0,"053 parallel complete frame changed pixels");}
   }
   
   std::printf("%d layers / %d workers: complete render %.2f ms, source %.2f ms; aggregate process CPU %.2fx wall time (render only). Animated effects/modulation; pixel-exact across worker counts.\n",count,workers,total/8,source/8,cpuMs/total);std::fflush(stdout);
  }
 }
 // The deferred main pass must release its flag before a separate laser overlay.
 {Processor p;stress052::configure(p,1);p.set("layer1P_laserOn",1);p.set("layer1P_laserOverlay",1);p.set("layer1P_laserOpacity",1);SceneStack a(false,true),b(false,true);p.renderWorkers.store(1);auto x=a.render(p,p.modulationAt(0,0),0,1.f/30,270,480);p.renderWorkers.store(8);auto y=b.render(p,p.modulationAt(0,0),0,1.f/30,270,480);Image::BitmapData aa(x,Image::BitmapData::readOnly),bb(y,Image::BitmapData::readOnly);for(int row=0;row<aa.height;++row)for(int col=0;col<aa.width*3;++col)yes(aa.getLinePointer(row)[col]==bb.getLinePointer(row)[col],"053 laser overlay changed with workers");}
 std::puts("PASS: Auto uses available logical processors (up to 8); 1/3/8 actual Root layers, glow/trails/scan/RGB/warp, automation/LFOs, 1/4/8 worker complete-frame pixel parity. CPU fallback benchmark only, not Radeon or live-window FPS acceptance.");return true;
}
#endif
