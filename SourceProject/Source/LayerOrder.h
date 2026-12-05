#pragma once
#include "Plugin.h"
namespace layerorder {
inline std::array<int,8> indices(Processor&p){std::array<int,8>order{0,1,2,3,4,5,6,7};std::stable_sort(order.begin(),order.end(),[&](int a,int b){return p.value(("layer"+juce::String(a+1)+"Order").toRawUTF8())<p.value(("layer"+juce::String(b+1)+"Order").toRawUTF8());});return order;}
inline void swap(Processor&p,int a,int b){if(a<0||a>=8||b<0||b>=8||a==b)return;auto order=indices(p);int ai=int(std::find(order.begin(),order.end(),a)-order.begin()),bi=int(std::find(order.begin(),order.end(),b)-order.begin());std::swap(order[ai],order[bi]);for(int i=0;i<8;++i)p.set(("layer"+juce::String(order[i]+1)+"Order").toRawUTF8(),float(i));}
}
class OrderTab:public juce::TextButton,public juce::DragAndDropTarget {bool dragging=false;public:int lane=0;std::function<void(int,int)>exchange;
 void mouseDown(const juce::MouseEvent&e)override{dragging=false;juce::TextButton::mouseDown(e);}
 void mouseDrag(const juce::MouseEvent&e)override{if(!dragging&&e.getDistanceFromDragStart()>6)if(auto*parent=juce::DragAndDropContainer::findParentDragContainerFor(this)){dragging=true;parent->startDragging("layer-order:"+juce::String(lane),this);}juce::TextButton::mouseDrag(e);}
 void mouseUp(const juce::MouseEvent&e)override{if(!dragging)juce::TextButton::mouseUp(e);else setState(juce::Button::buttonNormal);}
 bool isInterestedInDragSource(const SourceDetails&d)override{return d.description.toString().startsWith("layer-order:");}
 void itemDropped(const SourceDetails&d)override{if(exchange&&isInterestedInDragSource(d))exchange(d.description.toString().fromFirstOccurrenceOf(":",false,false).getIntValue(),lane);}
};
