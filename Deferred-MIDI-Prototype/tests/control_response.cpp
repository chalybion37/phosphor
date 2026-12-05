#include "../Source/VisualEngine.h"
#include <iostream>
#include <stdexcept>
using Pixels=std::vector<unsigned char>;
Pixels render(VisualEngine&e,const VisualState&s,int frames){Pixels p(e.w*e.h*3);for(int n=0;n<frames;++n)e.render(s,.6f,.35f,.2f,1.f/30,[&](int x,int y,int r,int g,int b){auto i=(y*e.w+x)*3;p[i]=r;p[i+1]=g;p[i+2]=b;});return p;}
int main(){VisualState base;base.scene=6;base.hue=.12f;VisualEngine engine(216,384);render(engine,base,12);
 struct Control{const char*name;float VisualState::*member;};
 Control controls[]={{"flow",&VisualState::flow},{"density",&VisualState::density},{"detail",&VisualState::detail},{"depth",&VisualState::depth},{"zoom",&VisualState::zoom},{"rotation",&VisualState::rotation},{"hue",&VisualState::hue},{"fluidScale",&VisualState::fluidScale},{"fluidFeed",&VisualState::fluidFeed},{"fluidKill",&VisualState::fluidKill},{"fluidFlow",&VisualState::fluidFlow},{"fluidRelief",&VisualState::fluidRelief},{"fluidRoughness",&VisualState::fluidRoughness},{"fluidLight",&VisualState::fluidLight},{"fxGlitch",&VisualState::fxGlitch},{"fxRGB",&VisualState::fxRGB},{"fxScan",&VisualState::fxScan},{"fxGrain",&VisualState::fxGrain},{"fxBloom",&VisualState::fxBloom},{"fxWarp",&VisualState::fxWarp},{"fxMirror",&VisualState::fxMirror},{"fxVignette",&VisualState::fxVignette}};
 for(auto c:controls){VisualEngine left=engine,right=engine;auto a=base,b=base;a.*(c.member)=.05f;b.*(c.member)=.95f;auto pa=render(left,a,12),pb=render(right,b,12);double difference=0;for(size_t i=0;i<pa.size();++i)difference+=std::abs(int(pa[i])-int(pb[i]));difference/=pa.size();std::cout<<c.name<<": mean channel change "<<difference<<"/255\n";if(difference<.25)throw std::runtime_error(std::string("Weak/no visible control response: ")+c.name);}
 std::cout<<"PASS: scene, liquid and effect controls change rendered output\n";
}
