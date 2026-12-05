#pragma once
#include "Plugin.h"
namespace tracecontrol {
inline juce::ValueTree node(juce::ValueTree media,int lane,bool create=false){auto root=media.getChildWithName("TRACE_CONTROL");if(!root.isValid()&&create){root=juce::ValueTree("TRACE_CONTROL");media.addChild(root,-1,nullptr);}auto n=root.getChildWithProperty("lane",lane);if(!n.isValid()&&create){n=juce::ValueTree("LAYER");n.setProperty("lane",lane,nullptr);root.addChild(n,-1,nullptr);}return n;}
inline void driver(Processor&p,int lane,bool global){auto media=p.mediaSnapshot();node(media,lane,true).setProperty("global",global,nullptr);p.setMedia(media);}
inline void manual(Processor&p,int lane){driver(p,lane,true);p.set(("layer"+juce::String(lane+1)+"P_portalAutoTrace").toRawUTF8(),0);}
inline void replay(Processor&p,int lane){auto pre="layer"+juce::String(lane+1)+"P_";p.set("freeze",0);p.set((pre+"portalTrace").toRawUTF8(),0);p.set((pre+"portalAutoTrace").toRawUTF8(),1);auto media=p.mediaSnapshot();auto n=node(media,lane,true);n.setProperty("global",true,nullptr);n.setProperty("epoch",int(n.getProperty("epoch",0))+1,nullptr);p.setMedia(media);}
inline void showAll(Processor&p,int lane){manual(p,lane);p.set(("layer"+juce::String(lane+1)+"P_portalTrace").toRawUTF8(),1);}
}
