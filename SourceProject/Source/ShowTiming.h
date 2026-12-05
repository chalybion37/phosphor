#pragma once
#include <juce_core/juce_core.h>
namespace showtime {
inline constexpr double maxSeconds=14400.;
inline juce::String clock(double value){auto seconds=juce::jmax(0,int(std::round(value)));return juce::String(seconds/3600).paddedLeft('0',2)+":"+juce::String((seconds/60)%60).paddedLeft('0',2)+":"+juce::String(seconds%60).paddedLeft('0',2);}
inline double parse(juce::String text){auto parts=juce::StringArray::fromTokens(text.trim(),":","");double seconds=0;if(parts.size()==1)return parts[0].getDoubleValue();for(auto&part:parts)seconds=seconds*60+part.getDoubleValue();return seconds;}
}
