#pragma once
#include "Canvas.h"
namespace renderpolicy {
inline constexpr int exportFps=60;
inline canvas::Dimensions fit(canvas::Dimensions aspect,int w,int h){double scale=std::min(double(w)/aspect.width,double(h)/aspect.height);return {std::max(2,2*int(std::lround(aspect.width*scale/2))),std::max(2,2*int(std::lround(aspect.height*scale/2)))};}
inline canvas::Dimensions live(canvas::Dimensions aspect,int preset){int scale=preset==2?2:1;return aspect.width>=aspect.height?fit(aspect,1920*scale,1080*scale):fit(aspect,1080*scale,1920*scale);}
inline canvas::Dimensions video(int mode,canvas::Dimensions native){switch(mode){case 1:return {1920,1080};case 2:return {1080,1920};case 4:return {3840,2160};case 5:return {2160,3840};case 6:return {7680,4320};case 7:return {4320,7680};default:return native;}}
}
