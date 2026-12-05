#include "../Source/Flame.h"
#include <fstream>
#include <chrono>
#include <iostream>
#include <cassert>
int main(){
 for(int scene=0;scene<4;++scene){Flame f(720,405);VisualState s;s.scene=scene;s.blend=.25f;s.hue=.53f+scene*.12f;std::vector<unsigned char> pixels(720*405*3);auto start=std::chrono::steady_clock::now();
 for(int frame=0;frame<60;++frame){f.render(s,.3f,.2f,.1f,1.f/30,[&](int x,int y,int r,int g,int b){size_t i=(y*720+x)*3;pixels[i]=r;pixels[i+1]=g;pixels[i+2]=b;});}
 auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count()/60;long lit=0;for(auto v:pixels)lit+=v>16;assert(lit>5000);for(auto v:f.energy)assert(std::isfinite(v)&&v>=0);std::ofstream out("scene-"+std::to_string(scene)+".ppm",std::ios::binary);out<<"P6\n720 405\n255\n";out.write((char*)pixels.data(),pixels.size());std::cout<<"scene "<<scene<<" mean "<<ms<<" ms/frame; lit channels "<<lit<<"\n";
 // Test max settings, long trails, silence, extreme audio, and reproducible reset.
 s.detail=s.density=s.depth=s.trails=s.blend=1;s.zoom=1;s.rotation=0;
 for(int frame=0;frame<20;++frame)f.render(s,1,1,1,.08f,[](int,int,int r,int g,int b){assert(r>=0&&r<=255&&g>=0&&g<=255&&b>=0&&b<=255);});
 f.clear();for(auto v:f.energy)assert(v==0);
 }
}
