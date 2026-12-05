#pragma once
#include "WordmarkFont.h"
#include "LegacyWordmarkFont.h"
#include "InterfaceTypography.h"
#include <vector>
// Branding font is embedded, so the wordmark doesn't depend on installed fonts.
inline juce::Typeface::Ptr wordmarkTypeface(){static auto type=juce::Typeface::createSystemTypefaceFor(WordmarkFont::data,WordmarkFont::size);return type;}
inline juce::Typeface::Ptr legacyArtTypeface(){static auto type=juce::Typeface::createSystemTypefaceFor(LegacyWordmarkFont::data,LegacyWordmarkFont::size);return type;}
inline juce::LookAndFeel& interfaceLookAndFeel();
inline void accentGlow(juce::Graphics&g,const juce::Path&p,float opacity=.25f,int radius=7){juce::DropShadow(juce::Colour(0xff79bbb5).withAlpha(opacity),radius,{}).drawForPath(g,p);}
template<class Base>class HostControl:public Base{
public:using Base::Base;std::function<void()>popup,onEditBegin;
 void paintOverChildren(juce::Graphics&g)override{Base::paintOverChildren(g);if(bool(this->getProperties()["automationAssigned"])){g.setColour(juce::Colour(0xffffbb72));g.drawRect(this->getLocalBounds().reduced(1),1);}}
 void mouseDown(const juce::MouseEvent&e)override{if(e.mods.isPopupMenu()&&popup){popup();return;}if(onEditBegin)onEditBegin();Base::mouseDown(e);}
 bool keyPressed(const juce::KeyPress&key)override{if(onEditBegin)onEditBegin();return Base::keyPressed(key);}
};
inline void showNumericValue(juce::Slider&slider,std::function<void()>begin={}){auto*window=new juce::AlertWindow("Enter control value","Enter the displayed units.",juce::AlertWindow::NoIcon);window->setLookAndFeel(&interfaceLookAndFeel());window->addTextEditor("value",slider.getTextFromValue(slider.getValue()));window->getTextEditor("value")->setFont(uiFont(14.f));window->addButton("Set",1,juce::KeyPress(juce::KeyPress::returnKey));window->addButton("Cancel",0,juce::KeyPress(juce::KeyPress::escapeKey));juce::Component::SafePointer<juce::Slider>weak(&slider);window->enterModalState(true,juce::ModalCallbackFunction::create([weak,window,begin](int result){if(result==1&&weak){if(begin)begin();if(weak->onDragStart)weak->onDragStart();weak->setValue(weak->getValueFromText(window->getTextEditorContents("value")),juce::sendNotificationSync);if(weak->onDragEnd)weak->onDragEnd();}}),true);}
class HostSlider:public HostControl<juce::Slider>,public juce::DragAndDropTarget{
 bool hovering=false;
public:
 std::function<void(int)>onLfoDrop;std::function<void()>onModulationClick;
 struct ModIndicator{int source=0;float low=0,high=0;bool bipolar=true;};
 std::vector<ModIndicator>modIndicators;
 float modulationLow=0,modulationHigh=0,livePosition=0;juce::Colour modulationColor;
 juce::Rectangle<int> modulationBadge()const{int w=std::min(38,std::max(14,int(modIndicators.size())*9+2));return {std::max(0,getWidth()-w),0,w,14};}
 void mouseDoubleClick(const juce::MouseEvent&)override{auto*window=new juce::AlertWindow("Enter parameter value","Enter the displayed units. Normalized controls also accept a percent suffix.",juce::AlertWindow::NoIcon);window->setLookAndFeel(&interfaceLookAndFeel());window->addTextEditor("value",getTextFromValue(getValue()));window->getTextEditor("value")->setFont(uiFont(14.f));window->addButton("Set",1,juce::KeyPress(juce::KeyPress::returnKey));window->addButton("Cancel",0,juce::KeyPress(juce::KeyPress::escapeKey));juce::Component::SafePointer<HostSlider>weak(this);window->enterModalState(true,juce::ModalCallbackFunction::create([weak,window](int result){if(result==1&&weak){if(weak->onEditBegin)weak->onEditBegin();weak->setValue(weak->getValueFromText(window->getTextEditorContents("value")),juce::sendNotificationSync);}}),true);}
 void mouseDown(const juce::MouseEvent&e)override{if(!e.mods.isPopupMenu()&&!modIndicators.empty()&&modulationBadge().contains(e.getPosition())&&onModulationClick){onModulationClick();return;}HostControl<juce::Slider>::mouseDown(e);}
 bool isInterestedInDragSource(const SourceDetails&d)override{return onLfoDrop&&(d.description.toString().startsWith("lfo:")||d.description.toString().startsWith("audio:"));}
 void itemDragEnter(const SourceDetails&)override{hovering=true;repaint();}void itemDragExit(const SourceDetails&)override{hovering=false;repaint();}
 void itemDropped(const SourceDetails&d)override{hovering=false;if(isInterestedInDragSource(d))onLfoDrop(d.description.toString().fromFirstOccurrenceOf(":",false,false).getIntValue());repaint();}
 void paintOverChildren(juce::Graphics&g)override{using namespace juce;if(hovering){g.setColour(Colour(0xff79bbb5).withAlpha(.8f));g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(2),5,2);}if(bool(getProperties()["automationAssigned"])){g.setColour(Colour(0xffffbb72));g.setFont(uiFont(10.f));g.drawText("A",1,0,13,14,Justification::centred);if(getSliderStyle()==Slider::RotaryHorizontalVerticalDrag){auto a=getLocalBounds().toFloat();if(getTextBoxPosition()==Slider::TextBoxBelow)a=a.withTrimmedBottom(float(getTextBoxHeight()));float radius=jmax(2.f,jmin(a.getWidth(),a.getHeight())-20)*.5f+2;auto centre=a.getCentre();auto r=getRotaryParameters();float angle=r.startAngleRadians+(r.endAngleRadians-r.startAngleRadians)*jlimit(0.f,1.f,livePosition);g.fillEllipse(centre.x+std::sin(angle)*radius-2,centre.y-std::cos(angle)*radius-2,4,4);}}if(modIndicators.empty())return;
 static const uint32 colors[]={0xff79bbb5,0xffffbb72,0xffbb9bff,0xff78c9ff};auto badge=modulationBadge();g.setColour(Colour(0xff14232d));g.fillRoundedRectangle(badge.toFloat(),3);g.setFont(uiFont(9.f));int count=0;for(auto&i:modIndicators){if(count>=4)break;g.setColour(modulationSourceColor(i.source));g.drawText(i.source<4?String(i.source+1):String(envelopeNumberForSource(i.source)+1),badge.getX()+count*9,badge.getY(),9,14,Justification::centred);++count;}
 if(getSliderStyle()!=Slider::RotaryHorizontalVerticalDrag){for(size_t n=0;n<modIndicators.size();++n){auto&i=modIndicators[n];g.setColour(modulationSourceColor(i.source));g.drawLine(i.low*getWidth(),float(getHeight()-2-int(n)*2),i.high*getWidth(),float(getHeight()-2-int(n)*2),2);}return;}
 auto area=getLocalBounds().toFloat();if(getTextBoxPosition()==Slider::TextBoxBelow)area=area.withTrimmedBottom(float(getTextBoxHeight()));float diameter=jmax(2.f,jmin(area.getWidth(),area.getHeight())-12);auto centre=area.getCentre();auto rotary=getRotaryParameters();auto angle=[&](float v){return rotary.startAngleRadians+(rotary.endAngleRadians-rotary.startAngleRadians)*jlimit(0.f,1.f,v);};
 for(size_t n=0;n<modIndicators.size();++n){auto&i=modIndicators[n];float radius=diameter*.5f-1+float(n)*1.2f;g.setColour(modulationSourceColor(i.source));if(i.high>i.low){Path arc;arc.addCentredArc(centre.x,centre.y,radius,radius,0,angle(i.low),angle(i.high),true);g.strokePath(arc,PathStrokeType(2));}float a=angle(livePosition);g.fillEllipse(centre.x+std::sin(a)*radius-1.6f,centre.y-std::cos(a)*radius-1.6f,3.2f,3.2f);}
 }

};
using HostCombo=HostControl<juce::ComboBox>;
using HostToggle=HostControl<juce::ToggleButton>;
using HostButton=HostControl<juce::TextButton>;
class Skin:public juce::LookAndFeel_V4{
 static juce::Colour cyan(){return juce::Colour(0xff79bbb5);}
public:
 Skin(){using namespace juce;setColour(Slider::thumbColourId,cyan());setColour(Slider::rotarySliderFillColourId,cyan());setColour(Slider::rotarySliderOutlineColourId,Colour(0xff253442));setColour(Slider::textBoxTextColourId,Colour(0xffbaf6e7));setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack);setColour(TextButton::buttonColourId,Colour(0xff1c2225));setColour(TextButton::buttonOnColourId,Colour(0xff253635));setColour(TextButton::textColourOffId,Colour(0xffd4e3e9));setColour(TextButton::textColourOnId,cyan());setColour(ToggleButton::tickColourId,cyan());setColour(ToggleButton::tickDisabledColourId,Colour(0xff42645f));setColour(ComboBox::backgroundColourId,Colour(0xff14191c));setColour(ComboBox::outlineColourId,Colour(0xff30393d));setColour(PopupMenu::backgroundColourId,Colour(0xff14191c));}
 juce::Font getTextButtonFont(juce::TextButton&b,int h)override{return uiFont(b.getName()=="sectionTab"?11.f:juce::LookAndFeel_V4::getTextButtonFont(b,h).getHeight());}
 juce::Font getLabelFont(juce::Label&label)override{return uiFont(label.getFont().getHeight(),label.getFont().getStyleFlags());}
 juce::Font getComboBoxFont(juce::ComboBox&box)override{return uiFont(juce::jmin(14.f,box.getHeight()*.7f));}
 juce::Font getPopupMenuFont()override{return uiFont(14.f);}
 juce::Font getSliderPopupFont(juce::Slider&)override{return uiFont(13.f);}
 juce::Font getAlertWindowTitleFont()override{return uiFont(18.f);}
 juce::Font getAlertWindowMessageFont()override{return uiFont(13.f);}
 juce::Font getAlertWindowFont()override{return uiFont(13.f);}
 void drawToggleButton(juce::Graphics&g,juce::ToggleButton&button,bool over,bool down)override{float tick=juce::jmin(22.f,float(button.getHeight())-4);drawTickBox(g,button,2,button.getHeight()*.5f-tick*.5f,tick,tick,button.getToggleState(),button.isEnabled(),over,down);g.setColour(button.findColour(juce::ToggleButton::textColourId).withMultipliedAlpha(button.isEnabled()?1.f:.5f));g.setFont(uiFont(juce::jmin(13.f,button.getHeight()*.6f)));g.drawFittedText(button.getButtonText(),juce::roundToInt(tick)+6,0,button.getWidth()-juce::roundToInt(tick)-8,button.getHeight(),juce::Justification::centredLeft,2);}

 juce::Rectangle<int> getTooltipBounds(const juce::String&text,juce::Point<int>pos,juce::Rectangle<int>area)override{juce::AttributedString a;a.append(text,uiFont(12.f),juce::Colours::white);juce::TextLayout t;t.createLayoutWithBalancedLineLengths(a,440.f);return juce::Rectangle<int>(pos.x+12,pos.y+18,int(std::ceil(t.getWidth()))+16,int(std::ceil(t.getHeight()))+12).constrainedWithin(area);}
 void drawTooltip(juce::Graphics&g,const juce::String&text,int w,int h)override{g.setColour(juce::Colour(0xff14191c));g.fillRoundedRectangle(0,0,float(w),float(h),4);g.setColour(juce::Colour(0xff79bbb5));g.drawRoundedRectangle(.5f,.5f,float(w)-1,float(h)-1,4,1);juce::AttributedString a;a.append(text,uiFont(12.f),juce::Colour(0xffd4e3e9));juce::TextLayout t;t.createLayoutWithBalancedLineLengths(a,440.f);t.draw(g,juce::Rectangle<float>(8,6,float(w)-16,float(h)-12));}
 void drawRotarySlider(juce::Graphics&g,int x,int y,int width,int height,float pos,float start,float end,juce::Slider&s)override{
  using namespace juce;if(auto*host=dynamic_cast<HostSlider*>(&s))if(!host->isMouseButtonDown()&&(!host->modIndicators.empty()||bool(s.getProperties()["automationAssigned"])))pos=jlimit(0.f,1.f,host->livePosition);auto area=Rectangle<int>(x,y,width,height).toFloat();float diameter=jmax(2.f,jmin(area.getWidth(),area.getHeight())-12);auto bounds=Rectangle<float>(diameter,diameter).withCentre(area.getCentre());float radius=jmin(bounds.getWidth(),bounds.getHeight())*.5f,lineW=jmin(8.f,radius*.5f),arcR=radius-lineW*.5f,angle=start+pos*(end-start);
  Path background;background.addCentredArc(bounds.getCentreX(),bounds.getCentreY(),arcR,arcR,0,start,end,true);g.setColour(Colour(0xff394144));g.strokePath(background,PathStrokeType(1.2f));Path arc;arc.addCentredArc(bounds.getCentreX(),bounds.getCentreY(),arcR,arcR,0,start,angle,true);g.setColour(s.findColour(Slider::rotarySliderFillColourId).withMultipliedAlpha(s.isEnabled()?1.f:.35f));g.strokePath(arc,PathStrokeType(1.7f,PathStrokeType::curved,PathStrokeType::rounded));float px=bounds.getCentreX()+std::sin(angle)*arcR,py=bounds.getCentreY()-std::cos(angle)*arcR;g.fillEllipse(px-1.7f,py-1.7f,3.4f,3.4f);

 }
 void drawLinearSlider(juce::Graphics&g,int x,int y,int w,int h,float pos,float lo,float hi,const juce::Slider::SliderStyle style,juce::Slider&s)override{if(auto*host=dynamic_cast<HostSlider*>(&s))if(!host->isMouseButtonDown()&&(!host->modIndicators.empty()||bool(s.getProperties()["automationAssigned"])))pos=s.isHorizontal()?x+juce::jlimit(0.f,1.f,host->livePosition)*w:y+h-juce::jlimit(0.f,1.f,host->livePosition)*h;LookAndFeel_V4::drawLinearSlider(g,x,y,w,h,pos,lo,hi,style,s);}
 void drawTickBox(juce::Graphics&g,juce::Component&c,float x,float y,float w,float h,bool ticked,bool enabled,bool hover,bool down)override{
  LookAndFeel_V4::drawTickBox(g,c,x,y,w,h,ticked,enabled,hover,down);
 }
 void drawButtonBackground(juce::Graphics&g,juce::Button&b,const juce::Colour&c,bool over,bool down)override{
  auto bounds=b.getLocalBounds().toFloat().reduced(1);juce::Path edge;edge.addRoundedRectangle(bounds,4);g.setColour(c.brighter(down?.2f:over?.1f:0));g.fillRoundedRectangle(bounds,2);if(b.getToggleState()){g.setColour(cyan().withAlpha(.5f));g.drawLine(bounds.getX()+6,bounds.getBottom()-1,bounds.getRight()-6,bounds.getBottom()-1,1.5f);}
 }
};

inline juce::LookAndFeel& interfaceLookAndFeel(){static Skin skin;return skin;}
class UiPanel:public juce::Component{public:UiPanel(){setLookAndFeel(&interfaceLookAndFeel());}~UiPanel()override{setLookAndFeel(nullptr);}};
