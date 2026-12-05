#include "Plugin.h"
#include <iostream>
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <stdexcept>
#include "mapping_test.h"
#include "suite013_test.h"
#include "suite014_test.h"
#include "suite015_test.h"
#include "suite016_test.h"
#include "suite017_test.h"
#include "suite018_test.h"
#include "suite019_test.h"
#include "suite020_test.h"
#include "modulation_test.h"
#ifdef PHOSPHOR_TEST
#include <execinfo.h>
#include <signal.h>
#include <unistd.h>
#endif
using namespace juce;
#ifdef PHOSPHOR_TEST
extern bool suiteExportSmokeTest();
extern bool suiteEditingSmokeTest();
extern bool suiteFeedbackSmokeTest();
extern bool suiteSurfaceSmokeTest();
extern bool suiteMagneticSmokeTest();
extern bool suiteScopeResetSmokeTest();
extern bool suiteJourneySmokeTest();
extern bool suiteTilesCanvasSmokeTest();
extern bool suiteMixerArtSmokeTest(bool movie=false);
extern bool suiteArtLayersUISmokeTest();
extern bool suiteBrowserRecoverySmokeTest();
extern bool suitePlaylistSolidsSmokeTest();
extern bool suiteSigilSmokeTest();
extern bool suiteLayerEditingSmokeTest();
extern bool suiteMultipleScenesSmokeTest();
extern bool suiteLineWidthSmokeTest();
extern bool suiteRenderDemo();
extern bool suiteTypographySmokeTest();
extern bool suiteInspectorSnapshots(AudioProcessorEditor&,Processor&);
#endif
void require(bool v,const char*m){if(!v)throw std::runtime_error(m);}
extern bool videoLayer029SmokeTest();
extern bool trace030SmokeTest();
extern bool modulationCues031SmokeTest();
extern bool automation032SmokeTest();
extern bool symbols033SmokeTest();
extern bool builder034SmokeTest();
extern bool motion034SmokeTest();
extern bool expansion042SmokeTest();
extern bool effects043SmokeTest();
extern bool scan044SmokeTest();
extern bool expansion045SmokeTest();
extern bool tracing045SmokeTest();
extern bool workspace046SmokeTest();
extern bool performance046SmokeTest();
extern bool typography047SmokeTest();
extern bool performance048SmokeTest();
extern bool vectors049SmokeTest();
extern bool performance050SmokeTest();
extern bool playlist051SmokeTest();
extern bool analytic052SmokeTest();
extern bool soak052SmokeTest();
extern bool gpuBridge052SmokeTest();
extern bool gpuSoak052SmokeTest();
extern bool liveGpu052SmokeTest();
extern bool cpu053SmokeTest();
extern bool preset054SmokeTest(const char*);
extern bool expansion055SmokeTest();
extern bool opencrown055SmokeTest();
extern bool crtExport055SmokeTest();
extern bool repair0551SmokeTest();
extern bool builtin0552SmokeTest();
extern bool performance0553SmokeTest();
extern bool crtOn0553SmokeTest();
extern bool modulation0555Checks();
extern bool parameter0554Checks();
extern bool presentation0554SmokeTest();
extern bool presentation0554Benchmark();
extern bool references041SmokeTest();
extern bool connections040SmokeTest();
extern bool workspace039SmokeTest();
extern bool performance038SmokeTest();
extern bool fields037SmokeTest();
extern bool look036SmokeTest();
extern bool liveSet035SmokeTest();
extern bool expansion035SmokeTest();
extern bool automation035SmokeTest();
extern bool assets035SmokeTest();
extern bool export029SmokeTest();
extern bool rings028SmokeTest();
extern bool image027SmokeTest();
extern bool video026SmokeTest();
extern bool rings025SmokeTest();
extern bool rings024SmokeTest();
extern bool ink023SmokeTest();
extern bool studioSmokeTest();
extern bool depthLayerSmokeTest();
int main(int argc,char**argv){
#ifdef PHOSPHOR_TEST
 signal(SIGSEGV,[](int){void* trace[64];int n=backtrace(trace,64);backtrace_symbols_fd(trace,n,2);_exit(139);});
#endif
try{ScopedJuceInitialiser_GUI gui;
 #ifdef PHOSPHOR_TEST
 if(argc>1&&String(argv[1])=="--modulation0555")return modulation0555Checks()?0:1;
 if(argc>1&&String(argv[1])=="--parameter0554")return parameter0554Checks()?0:1;
 #endif
 if(argc>1&&String(argv[1])=="--suite020"){suite020::run();return 0;}
 if(argc>1&&String(argv[1])=="--suite019"){suite019::run();return 0;}
 if(argc>1&&String(argv[1])=="--suite018"){suite018::run();return 0;}
 if(argc>1&&String(argv[1])=="--suite017"){suite017::run();return 0;}
 if(argc>1&&String(argv[1])=="--suite016"){suite016::run();return 0;}
 if(argc>1&&String(argv[1])=="--suite015"){suite015::run();return 0;}
 if(argc>1&&String(argv[1])=="--suite014"){suite014::run();return 0;}
 if(argc>1&&String(argv[1])=="--suite013"){suite013::run();return 0;}
#ifdef PHOSPHOR_TEST
 auto& displays=const_cast<Displays&>(Desktop::getInstance().getDisplays());if(displays.displays.isEmpty()){Displays::Display d{};d.isMain=true;d.totalArea=d.userArea={0,0,1600,1200};d.scale=1;d.dpi=96;displays.displays.add(d);}
#endif
#ifdef PHOSPHOR_TEST
 if(argc>1&&String(argv[1])=="--video-layer029")return videoLayer029SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--presentation0554")return presentation0554SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--present-bench0554")return presentation0554Benchmark()?0:1;
 if(argc>1&&String(argv[1])=="--performance0553")return performance0553SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--crt-on0553")return crtOn0553SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--builtin0552")return builtin0552SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--repair0551")return repair0551SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--crt-export055")return crtExport055SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--expansion055")return expansion055SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--opencrown055")return opencrown055SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--preset054")return preset054SmokeTest(argc>2?argv[2]:nullptr)?0:1;
 if(argc>1&&String(argv[1])=="--cpu053")return cpu053SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--live-gpu052")return liveGpu052SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--gpu-soak052")return gpuSoak052SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--gpu-bridge052")return gpuBridge052SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--soak052")return soak052SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--analytic052")return analytic052SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--playlist051")return playlist051SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--performance050")return performance050SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--vectors049")return vectors049SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--performance048")return performance048SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--typography047")return typography047SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--performance046")return performance046SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--workspace046")return workspace046SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--tracing045")return tracing045SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--expansion045")return expansion045SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--scan044")return scan044SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--effects043")return effects043SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--expansion042")return expansion042SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--references041")return references041SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--connections040")return connections040SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--workspace039")return workspace039SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--performance038")return performance038SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--fields037")return fields037SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--look036")return look036SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--live035")return liveSet035SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--expansion035")return expansion035SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--automation035")return automation035SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--assets035")return assets035SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--motion034")return motion034SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--builder034")return builder034SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--symbols033")return symbols033SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--automation032")return automation032SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--cues031")return modulationCues031SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--trace030")return trace030SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--export029")return export029SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--rings028")return rings028SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--image027")return image027SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--video026")return video026SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--rings025")return rings025SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--rings024")return rings024SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--ink023")return ink023SmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--studio022")return studioSmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--depth021")return depthLayerSmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--ui020")return suiteLineWidthSmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--ui019")return suiteMultipleScenesSmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--ui018")return suiteLayerEditingSmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--ui017")return suiteSigilSmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--ui016")return suitePlaylistSolidsSmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--ui015")return suiteBrowserRecoverySmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--ui014")return suiteArtLayersUISmokeTest()?0:1;
 if(argc>1&&String(argv[1])=="--demo013")return suiteMixerArtSmokeTest(true)?0:1;
 if(argc>1&&String(argv[1])=="--ui013")return suiteMixerArtSmokeTest(false)?0:1;
 if(argc>1&&String(argv[1])=="--demo")return suiteRenderDemo()?0:1;
#endif
Processor p; p.prepareToPlay(48000,512);AudioBuffer<float>b(2,512);MidiBuffer m;
 for(int block=0;block<100;++block){for(int i=0;i<512;++i)for(int c=0;c<2;++c)b.setSample(c,i,.1f*std::sin(float((block*512+i)*2*3.14159265*80/48000)));auto original=b;p.processBlock(b,m);for(int c=0;c<2;++c)for(int i=0;i<512;++i)require(b.getSample(c,i)==original.getSample(c,i),"Audio pass-through changed a sample");}
 require(p.bass.load()>.15f,"Low frequency analysis failed");require(p.bass.load()>p.high.load(),"Band separation failed");
 p.set("hue",.72f);p.set("scene",2);{const ScopedLock l(p.mediaLock);p.words="Roundtrip smoke test";p.artwork=Image(Image::RGB,16,16,true);p.artwork.setPixelAt(3,3,Colours::red);}
 MemoryBlock saved;p.getStateInformation(saved);Processor restored;restored.setStateInformation(saved.getData(),int(saved.getSize()));require(std::abs(restored.value("hue")-.72f)<.001,"Parameter state failed");require(int(restored.value("scene"))==2,"Scene state failed");require(restored.words=="Roundtrip smoke test","Text state failed");require(restored.artwork.getPixelAt(3,3)==Colours::red,"Image state failed");
 m.addEvent(MidiMessage::controllerEvent(1,20,127),0);b.clear();p.processBlock(b,m);require(p.value("flow")>.99,"MIDI mapping failed");
 b.setSize(2,0);p.processBlock(b,m);restored.setStateInformation("bad",3);require(restored.words=="Roundtrip smoke test","Invalid state corrupted data");
 for(int cycle=0;cycle<5;++cycle){std::unique_ptr<AudioProcessorEditor>probe(p.createEditor());require(probe!=nullptr,"Editor construction failed");for(auto size:{Point<int>{1000,720},Point<int>{1240,860},Point<int>{1500,1100}}){probe->setSize(size.x,size.y);Image testFrame(Image::RGB,size.x,size.y,true);Graphics g(testFrame);probe->paintEntireComponent(g,true);}}
 std::unique_ptr<AudioProcessorEditor>editor(p.createEditor());require(editor->getWidth()>=1000,"Editor size failed");int virtualIndex=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,15,0);
 require(virtualIndex>=0,"Virtual controller could not attach");auto*j=SDL_JoystickOpen(virtualIndex);require(j!=nullptr,"Virtual joystick open failed");
 auto*manager=MessageManager::getInstance();mapping_test::run(p,*editor);modulation_test::run(p,*editor);manager->runDispatchLoopUntil(1200);
 float rotation=p.value("rotation");SDL_JoystickSetVirtualAxis(j,SDL_CONTROLLER_AXIS_LEFTX,24000);manager->runDispatchLoopUntil(250);require(p.value("rotation")>rotation+.01f,"Controller stick mapping failed");
 SDL_JoystickSetVirtualAxis(j,SDL_CONTROLLER_AXIS_LEFTX,0);p.set("scene",11);int initialScene=int(p.value("scene"));SDL_JoystickSetVirtualButton(j,SDL_CONTROLLER_BUTTON_DPAD_RIGHT,1);manager->runDispatchLoopUntil(100);require(int(p.value("scene"))==(initialScene+1)%12,"Controller scene button failed");
 SDL_JoystickSetVirtualButton(j,SDL_CONTROLLER_BUTTON_DPAD_RIGHT,0);SDL_JoystickClose(j);SDL_JoystickDetachVirtual(virtualIndex);manager->runDispatchLoopUntil(100);
 p.set("scene",5);p.set("flow",.45f);p.set("hue",.52f);{const ScopedLock lock(p.mediaLock);p.words="";p.artwork={};}manager->runDispatchLoopUntil(250);
 Image screen(Image::RGB,editor->getWidth(),editor->getHeight(),true);{Graphics g(screen);editor->paintEntireComponent(g,true);}File screenshot=File::getCurrentWorkingDirectory().getChildFile("Phosphor-interface.png");{screenshot.deleteFile();auto out=screenshot.createOutputStream();require(out!=nullptr,"Screenshot stream failed");PNGImageFormat().writeImageToStream(screen,*out);}
 #ifdef PHOSPHOR_TEST
 require(suiteTypographySmokeTest(),"Typography rendering controls did not change output");require(suiteInspectorSnapshots(*editor,p),"Inspector snapshots failed");
#endif
 editor->setSize(1000,720);editor.reset();
 #ifdef PHOSPHOR_TEST
 
 require(suiteFeedbackSmokeTest(),"Feedback UI smoke test failed");
 require(suiteEditingSmokeTest(),"Editing smoke test failed");
 require(suiteExportSmokeTest(),"Offline frame export failed");require(suiteScopeResetSmokeTest(),"Scope / reset smoke test failed");require(suiteJourneySmokeTest(),"Journey smoke test failed");require(suiteTilesCanvasSmokeTest(),"Tiling/canvas smoke test failed");require(suiteMixerArtSmokeTest(),"Mixer / art UI smoke test failed");require(suiteArtLayersUISmokeTest(),"Art layers UI smoke test failed");require(suiteBrowserRecoverySmokeTest(),"Browser / recovery smoke test failed");require(suitePlaylistSolidsSmokeTest(),"Playlist / solids UI smoke test failed");require(suiteSigilSmokeTest(),"Sigil UI smoke test failed");require(suiteLayerEditingSmokeTest(),"Layer editing UI smoke test failed");require(suiteMultipleScenesSmokeTest(),"Multiple-scenes UI smoke test failed");require(suiteLineWidthSmokeTest(),"Pixel line width UI smoke test failed");
#endif
 suite013::run();suite014::run();suite015::run();suite016::run();suite017::run();suite018::run();suite019::run();suite020::run();
 std::cout<<"PASS: 102400 unchanged audio samples, band analysis, MIDI CC, parameter/text/image persistence, invalid state, empty audio block, editor create/resize/destroy, virtual controller stick/button/disconnect\n";
 return 0;}catch(const std::exception&e){std::cerr<<e.what()<<"\n";return 1;}}
