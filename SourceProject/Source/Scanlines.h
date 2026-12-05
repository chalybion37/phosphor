#pragma once
#include <algorithm>
#include <cmath>
namespace scanlines {
// Resize the dark and bright bands together, retaining their width/spacing ratio.
// Shares the existing properties, so older projects and fine controls agree.
template<class Node>void setSize(Node n,float size){float old=std::clamp(float(n.getProperty("scanSpacing",2.f)),2.f,128.f),width=std::clamp(float(n.getProperty("scanWidth",1.f)),.1f,old*.95f);size=std::clamp(size,2.f,128.f);n.setProperty("scanSpacing",size,nullptr);n.setProperty("scanWidth",std::clamp(width*size/old,.1f,size*.95f),nullptr);}
inline float factor(float amount,float spacing,float width,int y,int w,int h){if(amount<=0)return 1;float scale=std::max(.001f,std::min(w,h)/1080.f),period=std::max(.25f,spacing*scale),half=std::clamp(width,.05f,spacing*.95f)*scale*.5f;float phase=std::fmod(float(y),period),distance=std::min(phase,period-phase),edge=std::max(.1f,std::min(.5f,half*.5f));float t=std::clamp((distance-half+edge)/(2*edge),0.f,1.f);float stripe=1-t*t*(3-2*t);return 1-amount*.22f*stripe;}}
