#pragma once
#ifdef PHOSPHOR_TEST
#include "AnalyticVectors.h"
#include "StressScene052.h"
#include "GpuBridge052Tests.h"
inline bool runSoak052(bool acceleratedMode){using namespace check035;
 bool gate=true;
 for(int count:{4,8}){
  Processor p;stress052::configure(p,count);
  std::unique_ptr<stress052::GpuScene> accelerated;if(acceleratedMode){accelerated=std::make_unique<stress052::GpuScene>();yes(accelerated->initialise(true),accelerated->gpu.error.c_str());std::printf("Accelerated prototype soak: %s (software-driver result, no hardware certification)\n",accelerated->gpu.renderer().c_str());std::fflush(stdout);}
  SceneStack cpu(false,true);cpu.testVectorRenderer=analyticvectors::compose;auto&stack=acceleratedMode?accelerated->stack:cpu;Engine engine(p);engine.stopThread(-1);Stage preview(p,engine),output(p,engine);Image a(Image::RGB,400,711,false),b(Image::RGB,1080,1920,false);
  std::vector<double>times;double total=0,src=0,vec=0,fx=0,paint=0;int misses=0;double previousSeconds=0;auto began=Time::getMillisecondCounterHiRes();
  do{double frameStart=Time::getMillisecondCounterHiRes(),seconds=(frameStart-began)/1000.;p.bass.store(.2f+.1f*std::sin(float(seconds)));p.mid.store(.15f);p.high.store(.1f);auto mods=p.modulationAt(seconds,std::fmod(seconds*2,64.));float dt=times.empty()?1.f/30:float(seconds-previousSeconds);previousSeconds=seconds;auto frame=stack.render(p,mods,seconds,dt,1080,1920);yes(stack.lastWork.strokes>128*count,"052 disabled or empty layer in workload");auto drawStart=Time::getMillisecondCounterHiRes();{Graphics g(a);preview.draw(g,a.getBounds().toFloat(),frame,float(seconds),&mods);}{Graphics g(b);output.draw(g,b.getBounds().toFloat(),frame,float(seconds),&mods);}double ms=Time::getMillisecondCounterHiRes()-frameStart;times.push_back(ms);total+=ms;src+=stack.lastWork.source;vec+=stack.lastWork.vectors;fx+=stack.lastWork.effects;paint+=Time::getMillisecondCounterHiRes()-drawStart;if(ms>1000./28)++misses;if(times.size()%90==0){std::printf("%d-layer soak: %zu frames / %.1f sec / %.2f ms average / %d missed 28-FPS deadlines\n",count,times.size(),(Time::getMillisecondCounterHiRes()-began)/1000.,total/times.size(),misses);std::fflush(stdout);}
  }while(Time::getMillisecondCounterHiRes()-began<120000||times.size()<600);
  std::sort(times.begin(),times.end());bool passed=misses==0;gate&=passed;double n=double(times.size());std::printf("%d layers, %d automated parameters + %d LFO routes, 1080p, glow/trails/RGB/warp, both display paints: mean %.2f p95 %.2f p99 %.2f worst %.2f ms; source %.2f vectors %.2f spatial %.2f displays %.2f; 28-FPS gate %s (%d misses / %zu)\n",count,count*4,count*2,total/n,times[size_t(n*.95)],times[size_t(n*.99)],times.back(),src/n,vec/n,fx/n,paint/n,passed?"MET":"NOT MET",misses,times.size());std::fflush(stdout);
 }
 if(acceleratedMode)std::puts("SOFTWARE GPU DRIVER ONLY; NOT WINDOWS/RADEON HARDWARE ACCEPTANCE");
 std::puts(gate?"PERFORMANCE GATE MET IN DEVELOPMENT ENVIRONMENT ONLY":"PERFORMANCE GATE NOT MET — DO NOT RELEASE");return gate;
}
bool soak052SmokeTest(){return runSoak052(false);}
bool gpuSoak052SmokeTest(){return runSoak052(true);}
#endif
