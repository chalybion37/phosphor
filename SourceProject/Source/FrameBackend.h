#pragma once
#include "Plugin.h"
namespace framebackend {
struct Layer {
 bool holding=false;
 int lane=0,sourceType=0,blend=0,mask=0,alphaMode=0,shaftSamples=8;
 float opacity=1,x=.5f,y=.5f,scale=1,angle=0,cut=0,soft=.002f,maskSize=.5f,maskSoft=.5f,hue=0,shafts=0,shaftX=.5f,shaftY=.15f;
 std::array<float,8>grade{0,1,1,0,0,0,0,1};
};
class Renderer {
public:
 virtual ~Renderer()=default;
 virtual bool begin(Processor&,int,int)=0;
 virtual bool held(const Layer&){return false;}
 virtual bool geometrySupported(const VisualState&,const Layer&)const=0;
 virtual bool geometry(VisualEngine&,const VisualState&,const Layer&,float)=0;
 virtual bool image(const juce::Image&,const Layer&)=0;
 virtual juce::Image finish(const Processor::ModFrame&,double)=0;
 virtual bool presentationOnly()const{return false;}
 virtual void clear()=0;
 virtual void close()=0;
};
}
