#pragma once
#include <algorithm>
#include <cmath>
namespace linewidth {
// Reference pixels at a 1080-pixel short edge. Preserve the old curve above 5%.
inline float pixels(float value){value=std::clamp(value,0.f,1.f);return value<.05f?.05f*std::pow(30.f,value/.05f):.6f+value*18.f;}
inline float normalized(float px){px=std::clamp(px,.05f,18.6f);return px<1.5f?.05f*std::log(px/.05f)/std::log(30.f):(px-.6f)/18.f;}
inline float render(float value,int width,int height){return pixels(value)*std::min(width,height)/1080.f;}
}
