#pragma once
#ifdef PHOSPHOR_TEST
bool performance050SmokeTest(){using namespace check035;
 for(int workers:{1,2,4,8})for(auto dims:{Point<int>{17,29},Point<int>{157,113},Point<int>{360,640},Point<int>{541,97}}){
  cpurender::Scope scope(workers);int w=dims.x,h=dims.y;std::vector<float>in(size_t(w)*h*3),a,b,work;
  for(size_t i=0;i<in.size();++i)in[i]=float((i*71)%1000)/317.f;
  for(int radius:{1,7,37}){source049reference::glow(in,a,w,h,radius);fastpixels::glow(in,b,w,h,radius);yes(a==b,"050 glow pixels differ from serial reference");}
 }
 {int w=360,h=640;std::vector<float>in(size_t(w)*h*3),a,b;for(size_t i=0;i<in.size();++i)in[i]=float(i%127)/127;
  cpurender::Scope scope(4);double old=0,fast=0;for(int i=0;i<9;++i){auto t=Time::getMillisecondCounterHiRes();source049reference::glow(in,a,w,h,12);auto before=Time::getMillisecondCounterHiRes()-t;t=Time::getMillisecondCounterHiRes();fastpixels::glow(in,b,w,h,12);if(i){old+=before;fast+=Time::getMillisecondCounterHiRes()-t;}}std::printf("Glow 360x640: serial %.2f / parallel %.2f ms (%.2fx)\n",old/8,fast/8,old/fast);}
 Processor p;p.words="";p.set("projectGridLock",0);p.set("playlistOn",0);layer(p,0);p.set("layer1P_tunnelLayers",.35);p.set("layer1P_portalConnect",1);p.set("layer1P_lineWidth",.08);p.set("layer1P_portalRadius",.25);p.set("layer1P_portalGap",.05);p.renderWorkers.store(4);auto media=p.mediaSnapshot();geometrylibrary::select(media,0,32);p.setMedia(media);
 auto exact=[](const Image&a,const Image&b){Image::BitmapData aa(a,Image::BitmapData::readOnly),bb(b,Image::BitmapData::readOnly);for(int y=0;y<aa.height;++y)for(int x=0;x<aa.width*3;++x)yes(aa.getLinePointer(y)[x]==bb.getLinePointer(y)[x],"050 normal frame parity");};
 SceneStack live(false,false),offline(true,false);double seconds=0;
 for(int i=0;i<3;++i){seconds+=1./60;auto mods=p.modulationAt(seconds,seconds*2);auto a=live.render(p,mods,seconds,1.f/60,360,640),b=offline.render(p,mods,seconds,1.f/60,360,640);exact(a,b);}
 for(float dt:{.35f,.8f}){seconds+=dt;auto mods=p.modulationAt(seconds,seconds*2);double t=Time::getMillisecondCounterHiRes();live.render(p,mods,seconds,dt,360,640);double fast=Time::getMillisecondCounterHiRes()-t;t=Time::getMillisecondCounterHiRes();offline.render(p,mods,seconds,dt,360,640);double old=Time::getMillisecondCounterHiRes()-t;yes(live.lastWork.sourcePasses==1,"050 live catch-up rendered hidden frames");yes(offline.lastWork.sourcePasses>=3,"050 offline substeps changed");yes(std::abs(live.testEngine(0)->time-offline.testEngine(0)->time)<.00001,"050 elapsed animation clock lost time");yes(std::abs(live.testEngine(0)->portal3D.testMotionSeconds()-offline.testEngine(0)->portal3D.testMotionSeconds())<.00001,"050 portal motion clock lost time");std::printf("Delayed Root %.0f ms: previous %d passes %.2f ms / live %d pass %.2f ms\n",dt*1000,offline.lastWork.sourcePasses,old,live.lastWork.sourcePasses,fast);}
 seconds+=.1;auto heldBefore=live.testEngine(0)->time;live.render(p,p.modulationAt(seconds,seconds*2),seconds,0,360,640);yes(live.testEngine(0)->time==heldBefore,"050 paused motion advanced");
 p.sharpLive.store(true);p.effectSide.store(360);SceneStack sharp(false,true);for(int width:{1080,2160}){double sum=0,source=0,vectors=0;for(int i=0;i<4;++i){seconds+=1./60;auto t=Time::getMillisecondCounterHiRes();auto image=sharp.render(p,p.modulationAt(seconds,seconds*2),seconds,1.f/60,width,width*16/9);yes(image.getWidth()==width&&image.getHeight()==width*16/9,"050 native dimensions reduced");if(i){sum+=Time::getMillisecondCounterHiRes()-t;source+=sharp.lastWork.source;vectors+=sharp.lastWork.vectors;}}std::printf("Root %dx%d: %.2f total / %.2f source / %.2f vectors ms\n",width,width*16/9,sum/3,source/3,vectors/3);}
 std::puts("PASS: serial-identical glow at 1/2/4/8 workers, normal-frame parity, one live source pass after stalls, full elapsed geometry clocks, paused motion, offline substeps and native dimensions retained.");return true;
}
#endif
