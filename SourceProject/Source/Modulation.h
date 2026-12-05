#pragma once
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdint>
namespace modulation {
constexpr int sources=4,routes=256,points=16;
inline constexpr double periods[]={.0625,.125,.25,.5,1,2,4,8,16};
inline constexpr const char* divisions[]={"1/64","1/32","1/16","1/8","1/4","1/2","1 bar","2 bars","4 bars"};
inline double hz(float rate){return .02*std::pow(1000.,rate);}
inline int division(float rate){return std::clamp(int(std::round(rate*8)),0,8);}
inline double phase(double seconds,double beats,float rate,float offset,bool sync){double cycles=(sync?beats/periods[division(rate)]:seconds*hz(rate))+offset;return cycles-std::floor(cycles);}
inline float wave(double phase,int shape,const std::array<float,points>&curve){
 float x=float(phase-std::floor(phase));switch(shape){
 case 0:return 1-4*std::abs(x-.5f);
 case 1:return std::sin(x*6.283185307f);
 case 2:return 2*x-1;
 case 3:return x<.5f?1.f:-1.f;
 case 4:{uint32_t hash=uint32_t(std::floor(phase*8)+1024)*747796405u;hash=(hash^(hash>>16))*2246822519u;return float(hash&65535)/32767.5f-1;}
 default:{float pos=x*(points-1);int i=std::min(points-2,int(pos));float frac=pos-i;return curve[i]*(1-frac)+curve[i+1]*frac;}
 }
}
inline uint32_t encode(int source,int target,bool bipolar){return target<255?uint32_t(target+1)|(uint32_t(source+1)<<8)|(bipolar?1u<<16:0):(1u<<31)|uint32_t(target+1)|(uint32_t(source+1)<<16)|(bipolar?1u<<24:0);}
inline int source(uint32_t code){return int((code>>((code>>31)?16:8))&255)-1;}
inline int target(uint32_t code){return int(code&((code>>31)?65535:255))-1;}
inline bool bipolar(uint32_t code){return (code&(1u<<((code>>31)?24:16)))!=0;}
}
