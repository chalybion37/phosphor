#pragma once
#ifdef PHOSPHOR_TEST
class Modulation0554Reference {public:Processor processor;using ModFrame=Processor::ModFrame;static constexpr int parameterCount=Processor::parameterCount;
 float legacyValue(const char*id)const{return processor.state.getRawParameterValue(id)->load();}
ModFrame legacyModulationAt(double seconds,double beats,double originSeconds,double originBeats)const{
 const auto&state=processor.state;const auto&curves=processor.curves;const auto&timeNumerator=processor.timeNumerator;const auto&timeDenominator=processor.timeDenominator;const auto&lfoLongBars=processor.lfoLongBars;const auto&routing=processor.routing;const auto&mappedIds=Processor::mappedIds;auto envelope=[&](int i)->decltype(auto){return processor.envelope(i);};auto isTarget=[](int i){return Processor::isTarget(i);};
 ModFrame frame;for(int i=0;i<parameterCount;++i)frame.values[i]=legacyValue(mappedIds[i]);
 for(int source=0;source<4;++source){auto prefix="lfo"+juce::String(source+1);auto fetch=[&](const char*suffix){return legacyValue((prefix+suffix).toRawUTF8());};bool retrigger=fetch("Retrigger")>.5f&&legacyValue("projectGridLock")<.5f;double barScale=fetch("Sync")>.5f&&modulation::division(fetch("Rate"))>=6?4./(std::max(1,timeNumerator.load())*4./std::max(1,timeDenominator.load())):1.;double phase=modulation::phase(seconds-(retrigger?originSeconds:0),(beats-(retrigger?originBeats:0))*barScale,fetch("Rate"),fetch("Phase"),fetch("Sync")>.5f);int longBars=lfoLongBars[source].load();if(fetch("Sync")>.5f&&longBars>0){double barBeats=std::max(1,timeNumerator.load())*4./std::max(1,timeDenominator.load());phase=(beats-(retrigger?originBeats:0))/(longBars*barBeats)+fetch("Phase");phase-=std::floor(phase);}
 std::array<float,16> curve;for(int j=0;j<16;++j)curve[j]=curves[source][j].load();frame.phases[source]=float(phase);frame.lfos[source]=modulation::wave(phase,int(fetch("Shape")),curve);}
 for(int i=0;i<32;++i)frame.audio[i]=envelope(i).level.load();
 for(int slot=0;slot<16;++slot){auto route=routing[slot].load();int source=modulation::source(route),target=modulation::target(route);if(!route||source<0||source>=36||!isTarget(target))continue;float depth=(legacyValue(("mod"+juce::String(slot+1)+"Depth").toRawUTF8())-.5f)*2;float signal=source<4?frame.lfos[source]:frame.audio[size_t(source-4)]*2-1;if(!modulation::bipolar(route))signal=(signal+1)*.5f;frame.values[target]+=signal*depth;}
 for(auto&v:frame.values)v=juce::jlimit(0.f,1.f,v);
 // Choice parameters contain their raw choice index, not normalized values.
 for(int i=0;i<parameterCount;++i)if(dynamic_cast<const juce::AudioParameterChoice*>(state.getParameter(mappedIds[i])))frame.values[i]=legacyValue(mappedIds[i]);
 return frame;
}
};
#endif
