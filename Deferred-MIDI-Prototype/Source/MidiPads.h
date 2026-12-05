#pragma once
#include <array>
#include <atomic>
namespace midipads {
inline juce::ValueTree node(juce::ValueTree media,int lane,bool create=false){auto root=media.getChildWithName("MIDI_PADS");if(!root.isValid()&&create){root=juce::ValueTree("MIDI_PADS");media.addChild(root,-1,nullptr);}auto n=root.getChildWithProperty("lane",lane);if(!n.isValid()&&create){n=juce::ValueTree("PAD");n.setProperty("lane",lane,nullptr);root.addChild(n,-1,nullptr);}return n;}
struct Config{std::atomic<bool>enabled{false},velocity{true},trace{false};std::atomic<int>note{36},channel{0},mode{1};std::atomic<float>attack{.01f},decay{.05f},sustain{1.f},release{.35f},hold{.1f};std::atomic<unsigned>reset{0};};
class Engine {
 std::array<juce::ADSR,8>voices;std::array<juce::ADSR::Parameters,8>cached;std::array<bool,8>cachedValid{},held{},released{},wasEnabled{};std::array<unsigned,8>seenReset{};std::array<double,8>age{};std::array<float,8>velocity{};double sampleRate=44100;std::atomic<bool>panic{false};
 void resetVoice(int i){voices[i].reset();held[i]=released[i]=false;age[i]=0;velocity[i]=1;level[i].store(config[i].enabled.load()?0.f:1.f);ageSeconds[i].store(0);}
public:
 std::array<Config,8>config;std::array<std::atomic<float>,8>level,ageSeconds;std::array<std::atomic<unsigned>,8>traceEpoch;
 std::atomic<int>learnTarget{-1},learnedLane{-1},learnedNote{-1},learnedChannel{0};std::atomic<unsigned>learnGeneration{0};
 Engine(){for(int i=0;i<8;++i){config[i].note.store(36+i);level[i].store(1);ageSeconds[i].store(0);traceEpoch[i].store(0);}}
 bool enabled(int i)const{return config[i].enabled.load();}bool anyEnabled()const{for(const auto&c:config)if(c.enabled.load())return true;return false;}
 void requestPanic(){panic.store(true);for(int i=0;i<8;++i)if(enabled(i))level[i].store(0);}
 void prepare(double rate){sampleRate=std::max(1.,rate);for(int i=0;i<8;++i){voices[i].setSampleRate(sampleRate);cachedValid[i]=false;seenReset[i]=config[i].reset.load();wasEnabled[i]=enabled(i);resetVoice(i);}}
 void refresh(const juce::ValueTree&media){for(int i=0;i<8;++i){auto n=node(media,i);auto&c=config[i];bool on=bool(n.getProperty("enabled",false)),old=c.enabled.exchange(on);int note=juce::jlimit(0,127,int(n.getProperty("note",36+i))),channel=juce::jlimit(0,16,int(n.getProperty("channel",0))),mode=juce::jlimit(0,2,int(n.getProperty("mode",1)));bool changed=old!=on;changed|=c.note.exchange(note)!=note;changed|=c.channel.exchange(channel)!=channel;changed|=c.mode.exchange(mode)!=mode;c.velocity.store(bool(n.getProperty("velocity",true)));c.trace.store(bool(n.getProperty("trace",false)));c.attack.store(juce::jlimit(0.f,10.f,float(n.getProperty("attack",.01f))));c.decay.store(juce::jlimit(0.f,10.f,float(n.getProperty("decay",.05f))));c.sustain.store(juce::jlimit(0.f,1.f,float(n.getProperty("sustain",1.f))));c.release.store(juce::jlimit(0.f,20.f,float(n.getProperty("release",.35f))));c.hold.store(juce::jlimit(0.f,30.f,float(n.getProperty("hold",.1f))));if(changed){c.reset.fetch_add(1);level[i].store(on?0.f:1.f);}}}
 void process(const juce::MidiBuffer&messages,int samples){
  if(!anyEnabled()&&learnTarget.load()<0&&!panic.load())return;
  std::array<bool,8>on;std::array<int,8>notes,channels,modes;std::array<float,8>shotDuration;for(int i=0;i<8;++i){auto&c=config[i];on[i]=c.enabled.load();notes[i]=c.note.load();channels[i]=c.channel.load();modes[i]=c.mode.load();shotDuration[i]=c.attack.load()+c.decay.load()+c.hold.load();auto reset=c.reset.load();if(reset!=seenReset[i]||on[i]!=wasEnabled[i]){seenReset[i]=reset;wasEnabled[i]=on[i];resetVoice(i);}if(!on[i])continue;juce::ADSR::Parameters params{c.attack.load(),c.decay.load(),c.sustain.load(),c.release.load()};auto&old=cached[i];if(!cachedValid[i]||old.attack!=params.attack||old.decay!=params.decay||old.sustain!=params.sustain||old.release!=params.release){voices[i].setParameters(params);old=params;cachedValid[i]=true;}}
  if(panic.exchange(false))for(int i=0;i<8;++i)resetVoice(i);
  auto advance=[&](int count){for(int i=0;i<8;++i){if(!on[i]){level[i].store(1);continue;}float value=0;for(int n=0;n<count&&voices[i].isActive();++n){if(modes[i]==1&&held[i]&&!released[i]&&age[i]>=shotDuration[i]){voices[i].noteOff();released[i]=true;held[i]=false;}value=voices[i].getNextSample();age[i]+=1/sampleRate;}if(count>0){level[i].store(juce::jlimit(0.f,1.f,value*velocity[i]));ageSeconds[i].store(float(age[i]));}}};
  int cursor=0;for(const auto event:messages){int position=juce::jlimit(cursor,samples,event.samplePosition);advance(position-cursor);cursor=position;auto msg=event.getMessage();if(msg.isNoteOn()){int target=learnTarget.exchange(-1);if(target>=0&&target<8){learnedLane.store(target);learnedNote.store(msg.getNoteNumber());learnedChannel.store(msg.getChannel());learnGeneration.fetch_add(1);}}
   for(int i=0;i<8;++i){if(!on[i]||(channels[i]!=0&&channels[i]!=msg.getChannel()))continue;if(msg.isAllSoundOff()){resetVoice(i);continue;}if(msg.isAllNotesOff()){voices[i].noteOff();held[i]=false;released[i]=true;continue;}if((!msg.isNoteOn()&&!msg.isNoteOff())||msg.getNoteNumber()!=notes[i])continue;if(msg.isNoteOn()){if(modes[i]==2&&held[i]){voices[i].noteOff();held[i]=false;released[i]=true;}else{voices[i].reset();voices[i].noteOn();held[i]=true;released[i]=false;age[i]=0;ageSeconds[i].store(0);velocity[i]=config[i].velocity.load()?msg.getFloatVelocity():1.f;traceEpoch[i].fetch_add(1);}}else if(modes[i]==0){voices[i].noteOff();held[i]=false;released[i]=true;}}
  }advance(samples-cursor);
 }
};
}
