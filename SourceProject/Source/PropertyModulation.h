#pragma once
#include <map>
#include <memory>
namespace propertymod {
constexpr int maxTargets=8192;
enum Scope {design=0,tone=1,global=2,envelope=3,slot=4};
struct Target {juce::String id,name,key;int scope=0,lane=0,env=0;float low=0,high=1,initial=0,step=0,base=0;};
inline juce::String id(int scope,int lane,const juce::String&key,int env=0){return "prop:"+juce::String(scope)+":"+juce::String(lane)+":"+juce::String(env)+":"+key;}
inline juce::ValueTree node(juce::ValueTree media,const Target&t,bool create=false){
 auto child=[&](juce::ValueTree parent,const juce::String&type){auto n=parent.getChildWithName(type);if(!n.isValid()&&create){n=juce::ValueTree(type);parent.addChild(n,-1,nullptr);}return n;};
 if(t.scope==global)return child(media,"GLOBAL_FINISH");if(t.scope==slot)return child(media,"SLOT"+juce::String(t.lane+1));
 if(t.scope==design)return child(child(media,"SIGIL_STUDIO"),"LAYER"+juce::String(t.lane+1));
 auto root=child(media,t.scope==tone?"COLOR_GRADES":"AUDIO_BANDS");for(int i=0;i<root.getNumChildren();++i){auto n=root.getChild(i);if(int(n.getProperty("lane",-1))==t.lane&&(t.scope==tone||int(n.getProperty("env",0))==t.env))return n;}if(!create)return {};juce::ValueTree n(t.scope==tone?"GRADE":"BAND");n.setProperty("lane",t.lane,nullptr);if(t.scope==envelope)n.setProperty("env",t.env,nullptr);root.addChild(n,-1,nullptr);return n;
}
inline juce::ValueTree valueNode(juce::ValueTree root,const juce::String&key,juce::String&leaf){leaf=key;if(!key.startsWithChar('@'))return root;int split=key.indexOfChar(':');if(split<2)return {};leaf=key.substring(split+1);return root.getChildWithProperty("id",key.substring(1,split));}
inline float baseValue(juce::ValueTree root,const Target&t){juce::String leaf;auto n=valueNode(root,t.key,leaf);return n.getProperty(leaf=="scanSize"?juce::String("scanSpacing"):leaf,t.initial);}
inline float normalized(const Target&t,float v){return std::clamp((v-t.low)/(t.high-t.low),0.f,1.f);}
inline float physical(const Target&t,float v){float raw=t.low+std::clamp(v,0.f,1.f)*(t.high-t.low);return t.step>0?std::clamp(t.low+std::round((raw-t.low)/t.step)*t.step,t.low,t.high):raw;}
struct Registry {std::vector<Target>targets;std::map<juce::String,int>indices;std::array<std::vector<int>,8>designs,tones,slots;std::vector<int>globals,audio;};
// Private evaluated nodes are cloned once per source revision, not every frame.
inline bool geometryKey(const juce::String&key){if(key.startsWithChar('@'))return true;for(auto prefix:{"radius","bandGap","sections","sectionGap","offset","shape","petals","petalDepth","petalWidth","petalRow","decor","pattern","inner","spiral","asset","rings","nest","group","symmetr"})if(key.startsWith(prefix))return true;return false;}
struct NodeCache {bool geometryActive=false;juce::ValueTree base,copy;template<class Frame>juce::ValueTree apply(const juce::ValueTree&source,const Frame&frame,int scope,int lane){geometryActive=false;auto r=frame.propertyRegistry;if(!r)return source;const auto&ids=scope==design?r->designs[size_t(lane)]:scope==tone?r->tones[size_t(lane)]:r->slots[size_t(lane)];bool active=false;for(int i:ids)if(frame.properties[size_t(i)]!=r->targets[size_t(i)].base){active=true;geometryActive|=geometryKey(r->targets[size_t(i)].key);}if(!active)return source;if(base!=source||!copy.isValid()){base=source;copy=source.isValid()?source.createCopy():juce::ValueTree(scope==tone?"GRADE":"LAYER"+juce::String(lane+1));}copy.copyPropertiesFrom(source,nullptr);std::vector<juce::String>resetChildren;for(int i:ids){const auto&t=r->targets[size_t(i)];if(t.key.startsWithChar('@')){int split=t.key.indexOfChar(':');auto id=t.key.substring(1,split);if(std::find(resetChildren.begin(),resetChildren.end(),id)==resetChildren.end()){resetChildren.push_back(id);auto dst=copy.getChildWithProperty("id",id),src=source.getChildWithProperty("id",id);if(dst.isValid()&&src.isValid())dst.copyPropertiesFrom(src,nullptr);}}}for(int i:ids){const auto&t=r->targets[size_t(i)];float delta=frame.properties[size_t(i)]-t.base;if(delta==0)continue;float raw=baseValue(source,t);juce::String leaf;auto destination=valueNode(copy,t.key,leaf);float value=physical(t,normalized(t,raw)+delta);if(t.key=="scanSize"){float width=source.getProperty("scanWidth",1.f);copy.setProperty("scanSpacing",value,nullptr);copy.setProperty("scanWidth",std::clamp(width*value/std::max(2.f,raw),.1f,value*.95f),nullptr);}else if(destination.isValid())destination.setProperty(leaf,value,nullptr);}return copy;}};
}
