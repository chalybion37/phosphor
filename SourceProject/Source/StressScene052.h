#pragma once
#ifdef PHOSPHOR_TEST
namespace stress052 {
inline void configure(Processor&p,int count){using namespace check035;
  p.words="";p.set("mixOn",1);p.set("playlistOn",0);p.set("projectGridLock",0);p.set("freeze",0);p.sharpLive.store(true);p.effectSide.store(360);p.renderWorkers.store(4);
  for(int lane=0;lane<8;++lane){String prefix="layer"+String(lane+1);layeredit::activate(p,lane);auto set=[&](String key,float value){String id=prefix+key;yes(p.state.getParameter(id)!=nullptr,"052 missing workload parameter");p.set(id.toRawUTF8(),value);};set("On",lane<count?1:0);if(lane>=count)continue;
   set("Scene",5);set("Opacity",.7);set("Blend",2);set("Alpha",0);set("Camera",1);set("Scale",.5);set("X",.5);set("Y",.5);set("Speed",.5);
   for(auto pair:{std::pair<const char*,float>{"portalOn",1},{"portalStill",0},{"portalAutoTrace",0},{"portalTrace",1},{"tunnelLayers",.35},{"portalConnect",1},{"lineWidth",.08},{"portalRadius",.25},{"portalGap",.05},{"phosphorGlow",.6},{"glowRadius",.3},{"trails",.4},{"sceneIllumination",.2},{"fxRGB",.05},{"fxWarp",.05},{"fxScan",.3},{"portalRigSpin",.55},{"tunnelSpin",.6},{"portalTravel",.6}})set("P_"+String(pair.first),pair.second);
   auto media=p.mediaSnapshot();geometrylibrary::select(media,lane,32);p.setMedia(media);
   int field=0;for(auto key:{"hue","tunnelTwist","portalRadius","sceneBright"}){String id=prefix+"P_"+key;yes(automation::validTarget(id),"052 invalid automation workload");float low=field==2?.2f:field==3?.5f:.35f,high=field==2?.3f:field==3?.8f:.65f;automation::ensure(p,id);auto media=p.mediaSnapshot();auto node=automation::lane(media,id);std::vector<automation::Point> points{{{},0,low,low,low,0},{{},32,high,high,high,0},{{},64,low,low,low,0}};automation::writePoints(node,points);p.setMedia(media);++field;}
   for(auto key:{"portalGap","tunnelBend"}){int slot=p.assignLfo(lane%4,prefix+"P_"+key);yes(slot>=0,"052 modulation workload route missing");p.set(("mod"+String(slot+1)+"Depth").toRawUTF8(),.54f);}
  }
}
}
#endif
