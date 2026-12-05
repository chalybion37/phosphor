#pragma once
#include "InterfaceFont.h"
inline juce::Typeface::Ptr interfaceTypeface(){static auto type=juce::Typeface::createSystemTypefaceFor(InterfaceFont::data,InterfaceFont::size);return type;}
inline juce::Font uiFont(float height,int flags=juce::Font::plain){(void)flags;return juce::Font(interfaceTypeface()).withHeight(height);}
class UiTextEditor:public juce::TextEditor{public:UiTextEditor(){setFont(uiFont(14.f));}};
inline int envelopeNumberForSource(int source){int index=source-4;return index<8?0:1+(index-8)%3;}
inline juce::Colour modulationSourceColor(int source){static const juce::uint32 colors[]={0xff85ead6,0xffffbb72,0xffbb9bff,0xff78c9ff};return juce::Colour(colors[juce::jlimit(0,3,source<4?source:envelopeNumberForSource(source))]);}
