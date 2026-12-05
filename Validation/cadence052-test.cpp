#include "project/Source/FrameCadence.h"
#include <cassert>
int main(){FrameCadence c;double fps=0;for(int i=0;i<61;++i)fps=c.sample(i+1,i*1000./30);assert(std::abs(fps-30)<1.e-9);assert(std::abs(c.sample(61,2050)-30)<1.e-9);assert(c.rate(3101)==0);c.clear();for(int i=0;i<6;++i)fps=c.sample(i+1,i*400.);assert(std::abs(fps-2.5)<1.e-9);c.sample(1,0);assert(c.rate(0)==0);}
