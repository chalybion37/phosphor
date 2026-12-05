#pragma once
#ifdef PHOSPHOR_TEST
#include "LiveGpuRenderer.h"
bool preset054SmokeTest(const char*path){using namespace check035;
 File fixture=path?File(path):File(__FILE__).getParentDirectory().getSiblingFile("tests").getChildFile("fixtures/test4gpt.phosphor");MemoryBlock bytes;yes(fixture.loadFileAsData(bytes),"054 could not read supplied preset");
 Processor reference,optimized;reference.setStateInformation(bytes.getData(),int(bytes.getSize()));optimized.setStateInformation(bytes.getData(),int(bytes.getSize()));
 for(auto*p:{&reference,&optimized}){p->bpm.store(130);p->hasPosition.store(true);p->playing.store(true);}
 LiveGpuRenderer baseline(reference,true,true),accelerated(optimized,true);SceneStack before(false,true),after(false,true);before.setFrameBackend(&baseline);after.setFrameBackend(&accelerated);
 double totals[2]{},peak[2]{};int maxDifference=0;uint64_t changed=0,channels=0;int frames=48,warmup=8;
 // All four saved clips overlap only from beat 20 through beat 32.
 // Use the actual overlap with the saved layers/effects/routes intact.
 for(int i=0;i<frames+warmup;++i){double beat=24.+i*(130./60/30),seconds=beat*60/130;Image images[2];
  auto render=[&](int version){auto&p=version?optimized:reference;p.ppq.store(beat);p.bass.store(.18f+.08f*std::sin(float(seconds)*2));p.mid.store(.12f);p.high.store(.08f);auto mods=p.modulationAt(seconds,beat);auto&stack=version?after:before;yes(stack.activeLayers(p,mods,beat)==4,"054 benchmark missed four-clip overlap");double began=Time::getMillisecondCounterHiRes();images[version]=stack.render(p,mods,seconds,1.f/30,1080,1920);double ms=Time::getMillisecondCounterHiRes()-began;if(i>=warmup){totals[version]+=ms;peak[version]=std::max(peak[version],ms);}yes(images[version].isValid()&&p.gpuGeometryLayers.load()==4,"054 expected four GPU geometry layers");};
  if(i%2){render(1);render(0);}else{render(0);render(1);}yes(accelerated.fusedLayerCount()==4&&baseline.fusedLayerCount()==0,"054 Screen fusion did not run for preset");
  Image::BitmapData a(images[0],Image::BitmapData::readOnly),b(images[1],Image::BitmapData::readOnly);yes(a.pixelStride==4&&b.pixelStride==4,"054 expected native BGRA images");
  for(int y=0;y<a.height;++y)for(int x=0;x<a.width*4;++x){int d=std::abs(int(a.getLinePointer(y)[x])-int(b.getLinePointer(y)[x]));maxDifference=std::max(maxDifference,d);changed+=d>0;++channels;}yes(maxDifference<=1,"054 fused Screen composition changed color by more than one byte level");
  if(i==warmup+frames-1)save(images[1],"Preset-054-Four-Layers.png");
 }
 before.close();after.close();MemoryBlock still;yes(fixture.loadFileAsData(still)&&still==bytes,"054 original preset was changed");
 std::printf("Supplied test4gpt preset: 4 layers in actual beats 24-28 overlap, saved effects and LFOs, deterministic audio-band stimulus, 1080x1920.\nReference v0.53 composition: %.2f ms average / %.2f ms worst.\nFused composition: %.2f ms average / %.2f ms worst.\nRatio %.3fx; maximum channel difference %d; changed channels %llu / %llu.\n",totals[0]/frames,peak[0],totals[1]/frames,peak[1],totals[0]/totals[1],maxDifference,(unsigned long long)changed,(unsigned long long)channels);
 std::puts("PASS: actual supplied four-clip overlap, fusion/cache/history/feedback, both execution orders, no preset edits. Software GL render benchmark only; no Windows/Radeon or live-window FPS acceptance.");return true;
}
#endif
