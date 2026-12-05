from pathlib import Path
import concurrent.futures,subprocess,os
flags=['modulation0555','parameter0554','presentation0554','performance0553','crt-on0553','repair0551','builtin0552','expansion055','crt-export055','live-gpu052','playlist051','performance050','vectors049','performance048','typography047','performance046','workspace046','tracing045','expansion045','scan044','effects043','expansion042','references041','connections040','workspace039','performance038','fields037','look036','live035','expansion035','automation035','assets035','builder034','motion034','depth021','studio022','ink023','rings024','rings025','video026','image027','rings028','export029','video-layer029','trace030','cues031','automation032','symbols033']
env=os.environ.copy();env['LD_LIBRARY_PATH']=str(Path('toolchain/root/usr/lib/x86_64-linux-gnu').resolve())
def run(flag):
 out=Path(flag+'-0555-checks.txt')
 with out.open('w') as f:r=subprocess.run(['./build-native/native_test','--'+flag],env=env,stdout=f,stderr=subprocess.STDOUT)
 return flag,r.returncode,out.read_text()[-600:]
with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
 for flag,code,tail in pool.map(run,flags):
  print(flag,code,tail.strip(),flush=True)
