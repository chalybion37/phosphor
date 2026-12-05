#pragma once
#include "VisualMotion.h"
#include <array>
#include <vector>
class SpectrogramHD {
 static constexpr int bins=512,rows=1024;std::vector<float>history=std::vector<float>(bins*rows,0);int head=0;double fractional=0;float low=-1,high=-1;std::array<float,512>previousFrame{};bool havePrevious=false;
public:
 void clear(){std::fill(history.begin(),history.end(),0);head=0;fractional=0;low=high=-1;havePrevious=false;}
 template<class State>void render(std::vector<float>&out,int w,int h,const State&s,const std::array<float,512>&frame,float dt,float zoom){auto p=s.spectrogram;if(p.low!=low||p.high!=high){clear();low=p.low;high=p.high;}fractional+=std::max(0.f,dt)*rows/(2+p.speed*28);int steps=std::min(rows,int(fractional));fractional-=steps;if(steps==0&&head==0)std::copy(frame.begin(),frame.end(),history.begin());for(int step=0;step<steps;++step){head=(head+1)%rows;float blend=float(step+1)/std::max(1,steps);for(int bin=0;bin<bins;++bin)history[head*bins+bin]=havePrevious?previousFrame[bin]+(frame[bin]-previousFrame[bin])*blend:frame[bin];}if(dt>0||!havePrevious){previousFrame=frame;havePrevious=true;}out.resize(size_t(w)*h*3);auto sample=[&](float bin,float age){age=std::clamp(age,0.f,float(rows-1));int x=std::clamp(int(bin),0,bins-1),xx=std::min(bins-1,x+1),y=int(age),yy=std::min(rows-1,y+1);float a=bin-x,b=age-y;auto at=[&](int j,int k){return history[((head-j+rows)%rows)*bins+k];};return (at(y,x)*(1-a)+at(y,xx)*a)*(1-b)+(at(yy,x)*(1-a)+at(yy,xx)*a)*b;};float floor=-100+p.floor*70,gain=(p.gain-.5f)*48;
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){float u=(x/float(std::max(1,w-1))-.5f)/zoom+.5f,v=(y/float(std::max(1,h-1))-.5f)/zoom+.5f,energy=0;if(u>=0&&u<=1&&v>=0&&v<=1){float amplitude=sample(u*(bins-1),v*(rows-1)-float(fractional)),db=20*std::log10(std::max(1e-8f,amplitude))+gain;energy=std::pow(std::clamp((db-floor)/-floor,0.f,1.f),.5f+p.contrast*2)*s.response;}float hue=s.hue+energy*p.spread*.55f;size_t i=(size_t(y)*w+x)*3;for(int c=0;c<3;++c)out[i+c]=energy*(.55f+.45f*std::cos(6.2831853f*(hue-c*.3333333f)));}}
};
