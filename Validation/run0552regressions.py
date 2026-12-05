from pathlib import Path
import concurrent.futures,subprocess,os
flags=['repair0551','expansion055','crt-export055','depth021','workspace046','export029','video026','trace030','video-layer029']
env=os.environ.copy();env['LD_LIBRARY_PATH']=str(Path('toolchain/root/usr/lib/x86_64-linux-gnu').resolve())
def run(flag):
 out=Path(flag+'-0552-checks.txt')
 with out.open('w') as f:r=subprocess.run(['./build-native/native_test','--'+flag],env=env,stdout=f,stderr=subprocess.STDOUT)
 return flag,r.returncode,out.read_text()[-600:]
with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
 for flag,code,tail in pool.map(run,flags):
  print(flag,code,tail.strip(),flush=True)
