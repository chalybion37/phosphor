#pragma once
#include "Plugin.h"
#include "mapping_test.h"
namespace modulation_test {
using namespace juce;
inline void near(float a,float b,const char*message){mapping_test::check(std::abs(a-b)<.002f,message);}
inline Component* source(Component&root){if(root.getName()=="LFO 1 drag source")return &root;for(auto*c:root.getChildren())if(auto*found=source(*c))return found;return nullptr;}
inline void run(Processor&p,AudioProcessorEditor&editor){
 auto*target=mapping_test::find(editor,"zoom");auto*drag=dynamic_cast<DragAndDropTarget*>(target);auto*chip=source(editor);mapping_test::check(drag&&chip,"Missing real LFO drag source / target");DragAndDropTarget::SourceDetails details("lfo:0",chip,{10,10});mapping_test::check(drag->isInterestedInDragSource(details),"Knob rejected an LFO drag");float base=p.value("zoom");drag->itemDragEnter(details);drag->itemDropped(details);auto route=p.routing[0].load();mapping_test::check(route&&modulation::target(route)==Processor::indexOf("zoom")&&modulation::source(route)==0,"Drop did not create the correct route");near(p.value("zoom"),base,"LFO assignment altered the base parameter");p.set("zoom",.5f);p.set("lfo1Rate",.5f);p.set("lfo1Phase",0);p.set("lfo1Sync",1);p.set("lfo1Shape",0);p.set("mod1Depth",.625f);
 near(p.control(p.modulationAt(0,0),"zoom"),.25f,"Triangle low / route depth failed");near(p.control(p.modulationAt(.25,.5),"zoom"),.75f,"Triangle peak / route depth failed");near(p.control(p.modulationAt(.5,1),"zoom"),.25f,"Tempo repeat failed");
 mapping_test::Observer observer;p.state.getParameter("zoom")->addListener(&observer);for(int i=0;i<100;++i)p.modulationAt(i*.01,i*.02);p.state.getParameter("zoom")->removeListener(&observer);mapping_test::check(observer.changes==0&&observer.gestures==0,"LFO evaluation wrote automation / changed the host base");near(p.value("zoom"),.5f,"Base parameter changed during modulation");
 near(p.modulationAt(100,.5).lfos[0],p.modulationAt(1,.5).lfos[0],"Synced phase depends on wall time");p.set("lfo1Sync",0);near(p.modulationAt(.25/modulation::hz(.5f),100).lfos[0],0,"Free Hz phase failed");p.set("lfo1Sync",1);p.set("lfo1Retrigger",1);near(p.modulationAt(20.25,40.5,20,40).lfos[0],1,"Retrigger origin failed");p.set("lfo1Retrigger",0);
 for(int shape=0;shape<6;++shape){p.set("lfo1Shape",float(shape));for(int i=0;i<50;++i){float v=p.modulationAt(i*.01,i*.02).lfos[0];mapping_test::check(std::isfinite(v)&&v>=-1.001f&&v<=1.001f,"Invalid LFO waveform");}}
 p.setCurvePoint(0,3,.88f);near(p.curves[0][3].load(),.88f,"Curve edit failed");near(p.value("lfo1Shape"),5,"Curve edit did not select custom shape");
 int second=p.assignLfo(1,"textX");mapping_test::check(second==1,"Second target assignment failed");p.routing[second].store(modulation::encode(1,Processor::indexOf("textX"),false));p.set("mod2Depth",.7f);
 MemoryBlock state;p.getStateInformation(state);Processor restored;restored.setStateInformation(state.getData(),int(state.getSize()));for(int i=0;i<16;++i)mapping_test::check(p.routing[i].load()==restored.routing[i].load(),"Route state recall failed");near(restored.curves[0][3].load(),.88f,"Custom curve recall failed");near(restored.value("mod2Depth"),.7f,"Depth recall failed");
 mapping_test::check(p.assignLfo(0,"lfo1Rate")==-1&&p.assignLfo(0,"mod1Depth")==-1&&p.assignLfo(0,"scene")==-1,"Disallowed/cyclic route accepted");p.removeRoute(0);mapping_test::check(!p.routing[0].load(),"Route removal failed");
 Processor capacity;for(int s=0;s<4;++s)for(auto*id:{"zoom","hue","laserOverlap","textX"})mapping_test::check(capacity.assignLfo(s,id)>=0,"A free route could not be assigned");mapping_test::check(capacity.assignLfo(0,"textY")==-1,"Full matrix silently replaced a route");mapping_test::check(capacity.assignLfo(0,"zoom")==0,"Duplicate drag did not reuse its route");
 for(auto&item:p.routing)item.store(0);for(auto*id:Processor::mappedIds){auto*param=p.state.getParameter(id);param->setValueNotifyingHost(param->getDefaultValue());}
 std::cout<<"PASS: actual drag/drop target, depth, tempo/free/retrigger, six shapes, custom curve, host-base isolation, route/curve persistence, removal and capacity\n";
}
}
