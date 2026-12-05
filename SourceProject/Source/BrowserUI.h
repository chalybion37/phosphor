#pragma once
#include "LayerInfo.h"
#include "ModUI.h"
namespace suiteui {
class LayerCard:public UiPanel {
 Processor&p;int index;layerinfo::Info info;bool selected=false;std::function<void()>begin,choose;HostButton on,solo;
public:
 LayerCard(Processor&pr,int n,std::function<void()>b,std::function<void()>c,modui::Binder bind):p(pr),index(n),begin(b),choose(c){addAndMakeVisible(on);addAndMakeVisible(solo);auto prefix="layer"+juce::String(index+1);bind(on,on.popup,prefix+"On");bind(solo,solo.popup,prefix+"Solo");on.getProperties().set("hostParameter",prefix+"On");solo.getProperties().set("hostParameter",prefix+"Solo");on.setComponentID("cardOnAction"+juce::String(index));solo.setComponentID("cardSoloAction"+juce::String(index));on.setButtonText("ON");solo.setButtonText("S");on.setTooltip("Enable / disable this layer");solo.setTooltip("Solo this layer to identify its output");on.onClick=[this]{if(begin)begin();auto id="layer"+juce::String(index+1)+"On";p.set(id.toRawUTF8(),p.value(id.toRawUTF8())>.5f?0.f:1.f);refresh(p.mediaSnapshot(),selected);};solo.onClick=[this]{if(begin)begin();auto id="layer"+juce::String(index+1)+"Solo";p.set(id.toRawUTF8(),p.value(id.toRawUTF8())>.5f?0.f:1.f);refresh(p.mediaSnapshot(),selected);};}
 void refresh(const juce::ValueTree&assets,bool isSelected){info=layerinfo::get(p,index,assets);selected=isSelected;on.setButtonText(info.enabled?"ON":"OFF");on.setToggleState(info.enabled,juce::dontSendNotification);solo.setToggleState(info.solo,juce::dontSendNotification);repaint();}
 void overrideTitle(const juce::String&title,const juce::String&detail){info.title=title;info.detail=detail;repaint();}
 juce::String title()const{return info.title;}
 void resized()override{on.setBounds(getWidth()-74,3,42,18);solo.setBounds(getWidth()-29,3,26,18);}
 void mouseDown(const juce::MouseEvent&e)override{if(e.mods.isLeftButtonDown()&&choose)choose();}
 void paint(juce::Graphics&g)override{using namespace juce;g.setColour(Colour(selected?0xff18383e:0xff131f29));g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(1),5);g.setColour(Colour(selected?0xff85ead6:0xff2c424f));g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1),5,selected?1.4f:1.f);g.setFont(uiFont(10.f));g.setColour(Colour(0xff85ead6));g.drawText("L"+String(index+1)+"   STACK "+String(info.order+1),7,3,getWidth()-86,17,Justification::centredLeft);g.setFont(getHeight()<40?10.f:12.f);g.setColour(info.enabled?Colour(0xffe0edf2):Colour(0xff81929b));g.drawFittedText(info.title,7,getHeight()<40?20:22,getWidth()-14,getHeight()<40?12:16,Justification::centredLeft,1);g.setFont(uiFont(9.5f));g.setColour(Colour(0xff91aab6));if(getHeight()>=54)g.drawText(info.detail,7,39,getWidth()-14,15,Justification::centredLeft);}
};
class SymbolTile:public UiPanel {
 int id;Processor&p;sacred::Shape shape;std::function<void()>activate;
public:
 SymbolTile(Processor&pr,int n,std::function<void()>fn):id(n),p(pr),shape(n>=35?platonic::project(n-34):symbols::build(n)),activate(fn){}
 void mouseDown(const juce::MouseEvent&e)override{if(e.mods.isLeftButtonDown()&&activate)activate();}
 void paint(juce::Graphics&g)override{using namespace juce;int current=int(p.value("artCatalog"));current=current?current-1:int(p.value("artSymbol"));if(p.value("artSolid")>.5f)current=34+int(p.value("artSolid"));bool selected=current==id;g.setColour(Colour(selected?0xff1c4145:0xff121e28));g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(2),4);g.setColour(Colour(selected?0xff85ead6:0xff2c414b));g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(2),4,1);float size=std::min(27.f,(getWidth()-14)*.32f),cx=getWidth()*.5f,cy=28;Path path;for(auto s:shape){path.startNewSubPath(cx+s.x1*size,cy-s.y1*size);path.lineTo(cx+s.x2*size,cy-s.y2*size);}g.setColour(Colour(0xff85ead6));g.strokePath(path,PathStrokeType(1.7f));if(id==21){g.setFont(uiFont(12.f));g.drawText("SVG / PNG",0,12,getWidth(),26,Justification::centred);}g.setFont(uiFont(10.f));g.setColour(Colour(0xffd4e3e9));g.drawFittedText(symbols::browserName(id),4,53,getWidth()-8,22,Justification::centred,2);}
};
}
