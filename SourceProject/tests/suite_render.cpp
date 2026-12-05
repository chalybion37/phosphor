#include "../Source/VisualEngine.h"
#include "../Source/Spectrum.h"
#include <fstream>
#include <iostream>
#include <cassert>
#include <chrono>
using Bytes=std::vector<unsigned char>;
Bytes frame(VisualEngine&v,VisualState&s,float dt){Bytes p(v.w*v.h*3);v.render(s,.45f,.25f,.12f,dt,[&](int x,int y,int r,int g,int b){assert(r>=0&&r<=255&&g>=0&&g<=255&&b>=0&&b<=255);auto i=(y*v.w+x)*3;p[i]=r;p[i+1]=g;p[i+2]=b;});return p;}
void write(const std::string&name,int w,int h,const Bytes&p){std::ofstream f(name,std::ios::binary);f<<"P6\n"<<w<<" "<<h<<"\n255\n";f.write((const char*)p.data(),p.size());}
int main(int argc,char**argv){
 if(argc>1){int scene=std::stoi(argv[1]);VisualEngine v(argc>2?std::stoi(argv[2]):360,argc>3?std::stoi(argv[3]):640);VisualState s;s.scene=scene;s.hue=argc>4?std::stof(argv[4]):.12f;s.trails=.65f;for(int k=0;k<90;++k){v.spectrum.fill(.45f);float bass=.2f+.65f*std::pow(.5f+.5f*std::cos(k*6.283185f/15),10.f);Bytes p(v.w*v.h*3);v.render(s,bass,.3f,.2f,1.f/30,[&](int x,int y,int r,int g,int b){auto i=(y*v.w+x)*3;p[i]=r;p[i+1]=g;p[i+2]=b;});char name[64];std::snprintf(name,sizeof(name),"motion-%03d.ppm",k);write(name,v.w,v.h,p);}return 0;}
 for(int j=0;j<12;++j){VisualEngine v;v.spectrum.fill(.6f);for(int k=0;k<256;++k)v.waveform[k]=.5f*std::sin(k*.1f);VisualState s;s.scene=j;auto start=std::chrono::steady_clock::now();Bytes p;
  for(int n=0;n<30;++n)p=frame(v,s,1.f/30);
  size_t lit=0;for(auto c:p)lit+=c>20;assert(lit>500);for(auto f:v.previous)assert(std::isfinite(f)&&f>=0&&f<=1);
  auto before=p;auto still=frame(v,s,0);assert(before==still);write("suite-"+std::to_string(j)+".ppm",v.w,v.h,p);
  VisualEngine fresh;fresh.spectrum.fill(.6f);for(int k=0;k<256;++k)fresh.waveform[k]=.5f*std::sin(k*.1f);for(int n=0;n<30;++n)p=frame(fresh,s,1.f/30);assert(p==before);
  v.clear();for(int n=0;n<30;++n)p=frame(v,s,1.f/30);assert(p==before);
  s.detail=s.depth=s.trails=s.zoom=s.density=1;s.rotation=0;frame(v,s,.1f);
  std::cout<<"Scene "<<j<<": finite, bounded, deterministic, reset, hold; "<<std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count()/91<<" ms/frame\n";
 }
 Spectrum sp;for(int i=0;i<4096;++i)sp.push(.4f*std::sin(i*6.2831853f*1000/48000));auto bands=sp.read(48000);int peak=int(std::max_element(bands.begin(),bands.end())-bands.begin());float frequency=30*std::pow(600.f,(peak+.5f)/64);assert(frequency>800&&frequency<1200);sp.push(NAN);for(auto v:sp.read(48000))assert(std::isfinite(v));
 VisualEngine native(1080,1920);VisualState s;s.scene=6;auto p=frame(native,s,1.f/30);assert(p.size()==1080*1920*3);write("native-ferrofluid.ppm",1080,1920,p);
 std::cout<<"PASS: 12 scenes, 1080x1920 native frame, FFT 1kHz separation and non-finite input\n";
}
