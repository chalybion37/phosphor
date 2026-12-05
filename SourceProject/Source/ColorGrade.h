#pragma once
#include "CpuRenderPool.h"
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("O3")
#endif
namespace colorgrade {
inline constexpr const char*keys[]={"brightness","contrast","gamma","shadows","highlights","temperature","tint","saturation"};
struct Settings{std::array<float,8>v{0,1,1,0,0,0,0,1};bool neutral()const{return v==Settings{}.v;}};
inline juce::ValueTree node(juce::ValueTree media,int lane,bool create=false){auto root=media.getChildWithName("COLOR_GRADES");if(!root.isValid()&&create){root=juce::ValueTree("COLOR_GRADES");media.addChild(root,-1,nullptr);}auto n=root.getChildWithProperty("lane",lane);if(!n.isValid()&&create){n=juce::ValueTree("GRADE");n.setProperty("lane",lane,nullptr);root.addChild(n,-1,nullptr);}return n;}
inline Settings settingsNode(juce::ValueTree n){Settings s;for(int i=0;i<8;++i)s.v[i]=std::clamp(float(n.getProperty(keys[i],s.v[i])),i==1||i==7?0.f:i==2?.25f:-1.f,i==1||i==7?2.f:i==2?4.f:1.f);return s;}
inline Settings settings(juce::ValueTree media,int lane){return settingsNode(node(media,lane));}
class Pass{Settings last;bool ready=false;std::array<std::array<float,256>,3>table{};public:juce::Image apply(const juce::Image&source,const Settings&s){if(s.neutral())return source;if(!ready||last.v!=s.v){for(int c=0;c<3;++c)for(int i=0;i<256;++i){float x=i/255.f;x=(x-.5f)*s.v[1]+.5f+s.v[0]*.5f;x=std::clamp(x,0.f,1.f);x+=s.v[3]*(1-x)*(1-x)*.35f+s.v[4]*x*x*.35f;x=std::pow(std::clamp(x,0.f,1.f),1/s.v[2]);float balance=c==0?s.v[5]*.5f+s.v[6]*.15f:c==1?-s.v[6]*.3f:-s.v[5]*.5f+s.v[6]*.15f;table[c][i]=std::clamp(x*std::exp2(balance),0.f,1.f);}last=s;ready=true;}int w=source.getWidth(),h=source.getHeight();auto format=source.getFormat();juce::Image out(format,w,h,false,juce::SoftwareImageType{});juce::Image::BitmapData a(source,juce::Image::BitmapData::readOnly),b(out,juce::Image::BitmapData::writeOnly);cpurender::rows(h,[&](int first,int end){for(int y=first;y<end;++y){auto*in=a.getLinePointer(y);auto*dest=b.getLinePointer(y);for(int x=0;x<w;++x){auto original=format==juce::Image::RGB?juce::Colour(in[x*a.pixelStride+juce::PixelRGB::indexR],in[x*a.pixelStride+juce::PixelRGB::indexG],in[x*a.pixelStride+juce::PixelRGB::indexB]):a.getPixelColour(x,y);float r=table[0][original.getRed()],g=table[1][original.getGreen()],bl=table[2][original.getBlue()],l=.2126f*r+.7152f*g+.0722f*bl;int rr=int(std::clamp(l+(r-l)*s.v[7],0.f,1.f)*255+.5f),gg=int(std::clamp(l+(g-l)*s.v[7],0.f,1.f)*255+.5f),bb=int(std::clamp(l+(bl-l)*s.v[7],0.f,1.f)*255+.5f);if(format==juce::Image::RGB){dest[x*b.pixelStride+juce::PixelRGB::indexR]=juce::uint8(rr);dest[x*b.pixelStride+juce::PixelRGB::indexG]=juce::uint8(gg);dest[x*b.pixelStride+juce::PixelRGB::indexB]=juce::uint8(bb);}else b.setPixelColour(x,y,juce::Colour(juce::uint8(rr),juce::uint8(gg),juce::uint8(bb),original.getAlpha()));}}});return out;}};
}
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif
