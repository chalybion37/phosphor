#pragma once
#include <algorithm>
#include <cmath>
namespace tracetime {
// Existing normalized automation stays intact; the lower end now allows ten minutes.
inline double seconds(float speed){return std::exp(std::log(600.)*(1.-std::clamp(double(speed),0.,1.)));}
inline double rate(float speed){return 1./seconds(speed);}
}
