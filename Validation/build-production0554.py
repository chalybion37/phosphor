from pathlib import Path
import shlex,subprocess
s=Path('build-native/CMakeFiles/native_test.dir/flags.make').read_text()
opts=[]
for k in ['CXX_DEFINES','CXX_INCLUDES','CXX_FLAGS']:
 opts+=shlex.split(next(x.split(' = ',1)[1] for x in s.splitlines() if x.startswith(k+' = ')))
subprocess.run(['c++',*opts,'-I.','-Iproject/Source','production0554-bench.cpp','-o','production0554-bench','-Ltoolchain/root/usr/lib/x86_64-linux-gnu','-Wl,-rpath,'+str(Path('toolchain/root/usr/lib/x86_64-linux-gnu').resolve()),'build-native/libnative_engine.a',*('-l'+x for x in ['SDL2','X11','Xext','Xinerama','Xrandr','Xcursor','freetype','asound','fontconfig','dl','pthread','rt'])],check=True)
