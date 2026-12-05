#pragma once
#include "Plugin.h"
#include "GlowSkin.h"
#include <iostream>
#include <stdexcept>
namespace mapping_test {
using namespace juce;
inline void check(bool pass,const char*message){if(!pass)throw std::runtime_error(message);}
struct Observer:AudioProcessorParameter::Listener{
 int changes=0,gestures=0;
 void parameterValueChanged(int,float)override{++changes;}
 void parameterGestureChanged(int,bool)override{++gestures;}
};
struct Menu:HostProvidedContextMenu{
 int&shown;explicit Menu(int&s):shown(s){}
 PopupMenu getEquivalentPopupMenu()const override{PopupMenu m;m.addItem(1,"Host automation test");return m;}
 void showNativeMenu(Point<int>)const override{++shown;}
};
struct Host:AudioProcessorEditorHostContext{
 mutable int requested=-1,shown=0;
 std::unique_ptr<HostProvidedContextMenu>getContextMenuForParameter(const AudioProcessorParameter*p)const override{requested=p->getParameterIndex();return std::make_unique<Menu>(shown);}
};
inline Component* find(Component&root,const String&id){if(root.getComponentID()==id)return &root;for(auto*c:root.getChildren())if(auto*found=find(*c,id))return found;return nullptr;}
inline void run(Processor&p,AudioProcessorEditor&editor){
 check(p.getParameters().size()==Processor::parameterCount,"Expected all exposed visual parameters");
 check(wordmarkTypeface()!=nullptr&&wordmarkTypeface()->getName().containsIgnoreCase("Abres"),"Embedded Abres wordmark font did not load");
 Host host;editor.setHostContext(&host);
 for(int i=0;i<Processor::parameterCount;++i){auto*id=Processor::mappedIds[i];auto*param=p.state.getParameter(id);auto*c=find(editor,id);check(param&&param->isAutomatable(),"Missing/non-automatable parameter");check(param->getParameterIndex()==i,"Existing parameter order changed");check(c&&editor.getControlParameterIndex(*c)==i,"UI mapped to wrong parameter");
  float before=param->getValue();MouseEvent right(Desktop::getInstance().getMainMouseSource(),{5,5},ModifierKeys::rightButtonModifier,1,0,0,0,0,c,c,Time::getCurrentTime(),{5,5},Time::getCurrentTime(),1,false);c->mouseDown(right);check(host.requested==i&&host.shown==i+1,"Right-click failed to request the correct host parameter menu");check(param->getValue()==before,"Right-click unexpectedly changed a parameter");
  Observer observer;param->addListener(&observer);
  if(auto*s=dynamic_cast<Slider*>(c))s->setValue(.371,sendNotificationSync);
  else if(auto*combo=dynamic_cast<ComboBox*>(c))combo->setSelectedItemIndex((combo->getSelectedItemIndex()+1)%combo->getNumItems(),sendNotificationSync);
  else if(auto*b=dynamic_cast<Button*>(c))b->setToggleState(!b->getToggleState(),sendNotificationSync);
  param->removeListener(&observer);check(observer.changes>0,"UI change did not notify the host");
  // Host automation must update each attached UI control in both directions.
  for(float normal:{0.f,1.f}){param->setValueNotifyingHost(normal);MessageManager::getInstance()->runDispatchLoopUntil(8);
   if(auto*s=dynamic_cast<Slider*>(c))check(std::abs(s->getValue()-param->convertFrom0to1(normal))<.001,"Host-to-slider update failed");
   else if(auto*combo=dynamic_cast<ComboBox*>(c))check(combo->getSelectedItemIndex()==(normal>0?combo->getNumItems()-1:0),"Host-to-scene update failed");
   else if(auto*b=dynamic_cast<Button*>(c))check(b->getToggleState()==(normal>0),"Host-to-toggle update failed");
  }
 }
 for(int layer=0;layer<4;++layer)for(auto kind:{String("On"),String("Solo")}){auto id="card"+kind+"Action"+String(layer);auto*c=find(editor,id);auto parameter="layer"+String(layer+1)+kind;int index=Processor::indexOf(parameter);check(c&&editor.getControlParameterIndex(*c)==index,"Layer card host parameter identity");auto*param=p.state.getParameter(parameter);float before=param->getValue();MouseEvent right(Desktop::getInstance().getMainMouseSource(),{4,4},ModifierKeys::rightButtonModifier,1,0,0,0,0,c,c,Time::getCurrentTime(),{4,4},Time::getCurrentTime(),1,false);c->mouseDown(right);check(host.requested==index&&param->getValue()==before,"Layer card right-click changed state or requested wrong host menu");}
 editor.setHostContext(nullptr);
 auto*title=dynamic_cast<TextEditor*>(find(editor,"titleText"));check(title!=nullptr,"Title editor missing");title->setText("A",true);MessageManager::getInstance()->runDispatchLoopUntil(30);title->moveCaretToEnd();title->keyPressed(KeyPress(KeyPress::returnKey));title->insertTextAtCaret("B");MessageManager::getInstance()->runDispatchLoopUntil(20);if(p.words!="A\nB")std::cerr<<"TITLE UI=["<<title->getText().replace("\n","<NL>")<<"] model=["<<p.words.replace("\n","<NL>")<<"] multiline="<<title->isMultiLine()<<"\n";check(p.words=="A\nB","Multiline title entry failed");
 AudioBuffer<float> audio(2,32);audio.clear();MidiBuffer midi;
 for(int i=0;i<std::min(108,Processor::parameterCount);++i)for(int val:{0,127}){midi.addEvent(MidiMessage::controllerEvent(1,20+i,val),0);p.processBlock(audio,midi);check(std::abs(p.state.getParameter(Processor::mappedIds[i])->getValue()-val/127.f)<.001,"Direct MIDI CC mapping failed");}
 MemoryBlock saved;p.getStateInformation(saved);Processor restored;restored.setStateInformation(saved.getData(),int(saved.getSize()));for(auto*id:Processor::mappedIds)check(std::abs(p.value(id)-restored.value(id))<.001,"Mapped parameter state restore failed");
 // State made by v0.2.0 had 18 parameters. It must still load safely.
 auto old=p.state.copyState();for(int i=old.getNumChildren()-1;i>=0;--i)if(old.getChild(i)["id"].toString()=="freeze"||i>=18)old.removeChild(i,nullptr);old.setProperty("words","Legacy scene",nullptr);MemoryBlock legacy;AudioProcessor::copyXmlToBinary(*old.createXml(),legacy);Processor legacyProcessor;legacyProcessor.setStateInformation(legacy.getData(),int(legacy.getSize()));check(legacyProcessor.value("freeze")<.5f&&legacyProcessor.words=="Legacy scene","Legacy state compatibility failed");
 for(auto*id:Processor::mappedIds){auto*param=p.state.getParameter(id);param->setValueNotifyingHost(param->getDefaultValue());}
 MessageManager::getInstance()->runDispatchLoopUntil(30);
 std::cout<<"PASS: 1287 parameter IDs/order/automatable flags; 1287 correct host menus; UI-to-host notifications; host-to-UI endpoints; MIDI CC20-127 (first 108) endpoints; full state recall; v0.2.0 state compatibility; embedded Abres font\n";
}
}
