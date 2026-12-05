#pragma once
#include <algorithm>
#include <cmath>
namespace canvas {
struct Dimensions {int width=1080,height=1920;Dimensions preview(int shortSide,int maxLongEdge=1280)const{double ratio=double(width)/height;double w=ratio>=1?shortSide*ratio:shortSide,h=ratio>=1?shortSide:shortSide/ratio,scale=std::min(1.,double(maxLongEdge)/std::max(w,h));return {std::max(2,int(std::lround(w*scale))),std::max(2,int(std::lround(h*scale)))};}Dimensions fit(int maxWidth,int maxHeight)const{double scale=std::min({1.,double(maxWidth)/width,double(maxHeight)/height});return {std::max(2,int(width*scale)),std::max(2,int(height*scale))};}};
inline int pixels(float value){return 640+2*int(std::lround(std::clamp(std::isfinite(value)?value:0.f,0.f,1.f)*1600));}
inline Dimensions dimensions(int mode,bool portrait,float width=.1375f,float height=.4f){switch(mode){case 1:return {1080,1920};case 2:return {1920,1080};case 3:return {1080,1080};case 4:return {1080,1350};case 5:return {1440,1080};case 6:return {1080,1440};case 7:return {2520,1080};case 8:return {pixels(width),pixels(height)};default:return portrait?Dimensions{1080,1920}:Dimensions{1920,1080};}}
}
