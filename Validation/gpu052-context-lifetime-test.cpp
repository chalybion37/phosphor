#include "project/Source/GpuFrame.h"
#include <cstdio>
int main(){gpudevice::Frame a,b;if(!a.initialise(true)||!b.initialise(true))return 1;if(!a.begin(64,64)||a.read().size()!=64*64*3)return 2;a.close();if(!b.begin(64,64)||b.read().size()!=64*64*3)return 3;b.close();puts("PASS: two independent GL contexts rebind correctly; closing one leaves the other usable.");}
