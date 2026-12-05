from pathlib import Path
import os,subprocess
E=os.environ.copy();E['LD_LIBRARY_PATH']=str(Path('toolchain/root/usr/lib/x86_64-linux-gnu').resolve())
for command,name in [(['./production0554-bench'],'production0554-preset-results.txt'),(['./production0554-bench','stress'],'production0554-stress-results.txt'),(['./build-native/native_test','--present-bench0554'],'presentation0554-benchmark.txt')]:
 with Path(name).open('w') as f:r=subprocess.run(command,env=E,stdout=f,stderr=subprocess.STDOUT)
 print(name,r.returncode,Path(name).read_text()[-1800:],flush=True)
 if r.returncode:raise SystemExit(r.returncode)
