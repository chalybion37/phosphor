#pragma once
#include <array>
#include <atomic>
#include <cmath>
#include <algorithm>
namespace audiobands {
inline constexpr int index(int lane,int env){return env==0?lane:8+lane*3+env-1;}
inline constexpr int lane(int index){return index<8?index:(index-8)/3;}
inline constexpr int envelope(int index){return index<8?0:1+(index-8)%3;}
inline juce::String name(int source,bool layer=true){int i=source-4;return "ENV "+juce::String(envelope(i)+1)+(layer?" / layer "+juce::String(lane(i)+1):juce::String{});}
inline juce::ValueTree node(juce::ValueTree media,int lane,int env,bool create=false){auto root=media.getChildWithName("AUDIO_BANDS");if(!root.isValid()&&create){root=juce::ValueTree("AUDIO_BANDS");media.addChild(root,-1,nullptr);}for(auto n:root)if(int(n.getProperty("lane",-1))==lane&&int(n.getProperty("env",0))==env)return n;if(!create)return {};juce::ValueTree n("BAND");n.setProperty("lane",lane,nullptr);n.setProperty("env",env,nullptr);root.addChild(n,-1,nullptr);return n;}

// Two cascaded high/low one-poles form an inexpensive analysis band, never an
// insert EQ. Coefficients/config are sampled once per audio block; no audio locks.
struct Detector {std::atomic<int> input{0};std::atomic<float> lowHz{20},highHz{20000},gain{4},attackMs{20},releaseMs{250},level{0};std::atomic<bool> useForLayer{false};float highState[2]{},lowState[2]{},envelope=0,a=0,b=0,attack=0,release=0,sensitivity=4;
 void clear(){for(auto&v:highState)v=0;for(auto&v:lowState)v=0;envelope=0;level.store(0);}
 void begin(double sampleRate){float sr=float(std::max(1.,sampleRate)),lo=std::clamp(lowHz.load(),20.f,sr*.45f),hi=std::clamp(highHz.load(),lo,sr*.49f);a=1-std::exp(-6.2831853f*lo/sr);b=1-std::exp(-6.2831853f*hi/sr);attack=1-std::exp(-1/(sr*std::max(1.f,attackMs.load())*.001f));release=1-std::exp(-1/(sr*std::max(1.f,releaseMs.load())*.001f));sensitivity=std::clamp(gain.load(),.25f,32.f);}
 void push(float x){for(int i=0;i<2;++i){highState[i]+=a*(x-highState[i]);x-=highState[i];lowState[i]+=b*(x-lowState[i]);x=lowState[i];}float target=std::min(1.f,std::abs(x)*sensitivity);envelope+=(target-envelope)*(target>envelope?attack:release);}
 void end(){if(!std::isfinite(envelope))clear();level.store(std::clamp(envelope,0.f,1.f));}
};
}
