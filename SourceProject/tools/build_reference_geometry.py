"""Vectorize only the 17 drawings in user-provided reference sheets.
Run with the two source PNG paths; captions/background outside the crops are excluded.
Zhang-Suen skeleton -> junction graph -> RDP polylines, normalized to a flat plane.
"""
from pathlib import Path
import sys, numpy as np
from PIL import Image

def thin(a):
 a=np.pad(a,1)
 for _ in range(100):
  changed=False
  for step in (0,1):
   p=[a[:-2,1:-1],a[:-2,2:],a[1:-1,2:],a[2:,2:],a[2:,1:-1],a[2:,:-2],a[1:-1,:-2],a[:-2,:-2]]
   neighbors=sum(x.astype(np.uint8) for x in p)
   changes=sum((~p[i]&p[(i+1)%8]).astype(np.uint8) for i in range(8))
   if step==0:keep=(~(p[0]&p[2]&p[4]))&(~(p[2]&p[4]&p[6]))
   else:keep=(~(p[0]&p[2]&p[6]))&(~(p[0]&p[4]&p[6]))
   delete=a[1:-1,1:-1]&(neighbors>=2)&(neighbors<=6)&(changes==1)&keep
   if delete.any():a[1:-1,1:-1][delete]=False;changed=True
  if not changed:break
 return a[1:-1,1:-1]

def simplify(points,eps):
 if len(points)<3:return [points[0],points[-1]]
 p=np.asarray(points,float);d=p[-1]-p[0];length=np.hypot(*d)
 dist=np.abs((p[:,0]-p[0,0])*d[1]-(p[:,1]-p[0,1])*d[0])/length if length>0 else np.linalg.norm(p-p[0],axis=1)
 i=int(dist.argmax())
 if dist[i]<=eps:return [points[0],points[-1]]
 return simplify(points[:i+1],eps)[:-1]+simplify(points[i:],eps)

def smooth(path):
 if len(path)<6:return simplify(path,1.)
 p=np.asarray(path,float);center=p.mean(axis=0);_,_,v=np.linalg.svd(p-center,full_matrices=False);distance=np.abs((p-center)@v[1])
 if np.quantile(distance,.95)<.75:return [path[0],path[-1]]
 matrix=np.column_stack((2*p[:,0],2*p[:,1],np.ones(len(p))))
 cx,cy,c=np.linalg.lstsq(matrix,(p*p).sum(axis=1),rcond=None)[0];radius=np.sqrt(max(0,c+cx*cx+cy*cy));error=np.abs(np.linalg.norm(p-[cx,cy],axis=1)-radius)
 angles=np.unwrap(np.arctan2(p[:,1]-cy,p[:,0]-cx));span=angles[-1]-angles[0]
 if 3<radius<5000 and np.quantile(error,.95)<.75 and abs(span)>.15:
  count=min(512,max(2,int(np.ceil(abs(span)*np.sqrt(radius/.3)))))
  middle=[(cx+radius*np.cos(a),cy+radius*np.sin(a)) for a in np.linspace(angles[0],angles[-1],count+1)[1:-1]]
  return [path[0]]+middle+[path[-1]]
 return simplify(path,1.)

def trace(image,box,colored=False):
 rgb=np.asarray(image.crop(box).convert('RGB'));mask=((np.max(rgb,axis=2).astype(int)-np.min(rgb,axis=2).astype(int)>45)&(np.min(rgb,axis=2)<210)) if colored else np.min(rgb,axis=2)>85
 ys,xs=np.where(mask);x0,x1,y0,y1=xs.min(),xs.max(),ys.min(),ys.max();mask=mask[y0:y1+1,x0:x1+1]
 skel=thin(mask);pixels={(int(x),int(y)) for y,x in np.argwhere(skel)}
 adj={}
 for x,y in pixels:
  near=[]
  for dy in (-1,0,1):
   for dx in (-1,0,1):
    if not(dx or dy) or (x+dx,y+dy) not in pixels:continue
    if dx and dy and ((x+dx,y) in pixels or (x,y+dy) in pixels):continue
    near.append((x+dx,y+dy))
  adj[x,y]=near
 visited=set();paths=[]
 def walk(start,next):
  chain=[start,next];visited.add(tuple(sorted((start,next))))
  while len(adj[chain[-1]])==2:
   end=adj[chain[-1]][0] if adj[chain[-1]][0]!=chain[-2] else adj[chain[-1]][1]
   edge=tuple(sorted((chain[-1],end)))
   if edge in visited:break
   visited.add(edge);chain.append(end)
  paths.append(chain)
 for p in sorted(pixels):
  if len(adj[p])!=2:
   for q in adj[p]:
    if tuple(sorted((p,q))) not in visited:walk(p,q)
 for p in sorted(pixels):
  for q in adj[p]:
   if tuple(sorted((p,q))) not in visited:walk(p,q)
 scale=max(mask.shape)/1.88;cx=(mask.shape[1]-1)/2;cy=(mask.shape[0]-1)/2
 out=[]
 for path in paths:
  if len(path)<2:continue
  for a,b in zip((v:=smooth(path)),v[1:]):
   if a==b:continue
   out.extend(round(t*10000) for t in ((a[0]-cx)/scale,(cy-a[1])/scale,(b[0]-cx)/scale,(cy-b[1])/scale))
 return out

if __name__=='__main__':
 sources=[Image.open(p) for p in sys.argv[1:3]]
 boxes=[[(6,9,80,76),(103,9,176,87),(199,9,272,87),(292,9,371,85),(389,9,467,87)],[(140,60,515,455),(585,65,965,450),(1010,55,1380,440),(1480,60,1840,435),(130,505,515,940),(580,500,970,940),(995,500,1390,895),(1480,510,1840,905),(150,1005,510,1360),(585,1010,965,1360),(1000,960,1385,1360),(1460,925,1875,1365)]]
 shapes=[trace(image,box) for image,group in zip(sources,boxes) for box in group]
 out=['#pragma once','#include "SacredGeometry.h"','#include <cstdint>','// Centerline vector reconstructions of the 17 supplied drawings. Flat: z=0.','namespace referencegeometry {','inline constexpr int count=17;','inline const sacred::Shape& shape(int index){static const auto all=[] {std::array<sacred::Shape,17>out;']
 for i,coords in enumerate(shapes):
  out.append('{static constexpr int16_t xy[]={'+','.join(map(str,coords))+'};for(size_t j=0;j<std::size(xy);j+=4)out['+str(i)+'].push_back({xy[j]/10000.f,xy[j+1]/10000.f,xy[j+2]/10000.f,xy[j+3]/10000.f});}')
 out+=['return out;}();return all[size_t(std::clamp(index,0,16))];}','}']
 Path(__file__).resolve().parents[1].joinpath('Source/ReferenceGeometry.h').write_text('\n'.join(out)+'\n')
 print('segments per figure:',[len(s)//4 for s in shapes])
