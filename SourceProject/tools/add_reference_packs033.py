"""Append native hexagrams and caption-free reference stamps without changing legacy IDs."""
from pathlib import Path
from PIL import Image,ImageDraw
from scipy import ndimage
import numpy as np,json,hashlib,argparse
p=argparse.ArgumentParser();p.add_argument('--reiki',type=Path,required=True);p.add_argument('--cuneiform',type=Path,required=True);p.add_argument('--root',type=Path,default=Path('project'));a=p.parse_args()
def rows(s):return [json.loads('['+l.strip().rstrip(',')[1:-1]+']') for l in s.splitlines() if l.startswith('{')]
gp=a.root/'Source/GlyphCatalog.h';ip=a.root/'Source/InkCatalog.h';gt=gp.read_text();it=ip.read_text();glyphs=rows(gt);inks=dict(rows(it));families=['I Ching','Reiki reference','Cuneiform reference'];assert not any(g[1] in families for g in glyphs),'Already appended; restore input catalogue before rerunning.'
folder=a.root/'Assets/ReferencePacks033';folder.mkdir(parents=True,exist_ok=True);manifest=[]
def append(name,family,contour,ink,alpha,box=None,source=None):
 idx=len(glyphs);glyphs.append([name,family,','.join(map(str,contour))]);inks[idx]=','.join(map(str,ink));filename=f'{idx}-{family.split()[0].lower()}.png';image=Image.new('RGBA',(alpha.shape[1],alpha.shape[0]),(0,0,0,0));image.putalpha(Image.fromarray(np.rint(alpha*255).astype('uint8')));image.save(folder/filename);manifest.append({'catalog_id':idx,'name':name,'family':family,'crop':filename,'source_box':box,'source_sha256':source,'ink_segments':len(ink)//6,'outline_segments':len(contour)//4});return idx
# Six lines, bit zero at the bottom. All 64 unique binary combinations; no raster source.
for mask in range(64):
 ink=[];contour=[];im=Image.new('L',(200,200));d=ImageDraw.Draw(im)
 for row in range(6):
  y=-.65+row*.26
  for x1,x2 in ([(-.86,.86)] if mask&(1<<row) else [(-.86,-.17),(.17,.86)]):
   ink.extend(round(v*10000) for v in [x1,y,x2,y,.115,1])
   points=[(x1,y-.0575),(x2,y-.0575),(x2,y+.0575),(x1,y+.0575)]
   for n in range(4):contour.extend(round(v*1000) for v in (*points[n],*points[(n+1)%4]))
   d.rectangle((round(100+x1*90),round(100-(y+.0575)*90),round(100+x2*90),round(100-(y-.0575)*90)),fill=255)
 append(f'Hexagram {mask+1:02d} / {mask:06b}','I Ching',contour,ink,np.asarray(im)/255.)

def stamp(source,box,name,family):
 grey=np.asarray(Image.open(source).convert('L'))[box[1]:box[3],box[0]:box[2]].astype(float);alpha=np.clip((195-grey)/165,0,1);alpha[grey>=195]=0
 labels,_=ndimage.label(alpha>.1);counts=np.bincount(labels.ravel());alpha[(labels==0)|(counts[labels]<2)]=0;yy,xx=np.where(alpha>.1);assert len(xx)>15,(name,box)
 alpha=alpha[yy.min():yy.max()+1,xx.min():xx.max()+1];h,w=alpha.shape;scale=1.8/max(w,h);ink=[]
 for y,line in enumerate(alpha):
  level=np.rint(line*7).astype(int);x=0
  while x<w:
   if not level[x]:x+=1;continue
   end=x+1
   while end<w and level[end]==level[x]:end+=1
   ink.extend(round(v*10000) for v in [(x-w/2)*scale,(h/2-y-.5)*scale,(end-w/2)*scale,(h/2-y-.5)*scale,scale*1.06,level[x]/7]);x=end
 mask=alpha>.35;contour=[]
 for y,x in zip(*np.where(mask)):
  for x1,y1,x2,y2,visible in [(x,y,x+1,y,y==0 or not mask[y-1,x]),(x+1,y,x+1,y+1,x==w-1 or not mask[y,x+1]),(x+1,y+1,x,y+1,y==h-1 or not mask[y+1,x]),(x,y+1,x,y,x==0 or not mask[y,x-1])]:
   if visible:contour.extend(round(v*1000) for v in [(x1-w/2)*scale,(h/2-y1)*scale,(x2-w/2)*scale,(h/2-y2)*scale])
 append(name,family,contour,ink,alpha,list(box),hashlib.sha256(source.read_bytes()).hexdigest())
reiki_names=['Cho Ku Rei','Sei He Ki','Hon Sha Ze Sho Nen','Dai Ko Myo','Tibetan Dai Ko Mo 1','Dumo','Raku','Tibetan Dai Ko Mo 2','Om','Vasudha','Narayani','Motor Zanon','Dai Kiro','Lavender flame','Crystalline cross','Infinity','Antahkarana','Halu 1','Halu 2','Raram','Iava 1','Iava 2','Shanti 1','Shanti 2']
for row,(top,bottom) in enumerate([(89,143),(171,222),(246,299),(319,369),(393,436),(457,503)]):
 for col,(left,right) in enumerate([(148,211),(222,280),(294,349),(365,424)]):stamp(a.reiki,(left,top,right,bottom),reiki_names[row*4+col],'Reiki reference')
for row,(top,bottom) in enumerate([(51,117),(195,262),(340,400),(482,550),(618,695)]):
 for col,(left,right) in enumerate([(55,125),(147,219),(236,318),(341,415),(423,516)]):stamp(a.cuneiform,(left,top,right,bottom),f'Cuneiform {row+1:02d}-{col+1:02d}','Cuneiform reference')
for path,text,entries in [(gp,gt,glyphs),(ip,it,[[i,v] for i,v in sorted(inks.items())])]:
 start=text.index('inline const Entry entries[]={')+len('inline const Entry entries[]={');end=text.index('\n};',start);path.write_text(text[:start]+'\n'+'\n'.join('{'+','.join(json.dumps(v,ensure_ascii=True) for v in row)+'},' for row in entries)+text[end:])
(folder/'manifest.json').write_text(json.dumps({'legacy_count':819,'new_count':len(glyphs),'symbols':manifest},indent=2))
for family,cols in [('I Ching',8),('Reiki reference',4),('Cuneiform reference',5)]:
 items=[x for x in manifest if x['family']==family];sheet=Image.new('RGB',(cols*120,((len(items)+cols-1)//cols)*125),'#101a23');d=ImageDraw.Draw(sheet)
 for i,item in enumerate(items):
  source=Image.open(folder/item['crop']);thumb=Image.new('RGBA',source.size,(225,208,166,0));thumb.putalpha(source.getchannel('A'));thumb.thumbnail((92,90));x=(i%cols)*120+(120-thumb.width)//2;y=(i//cols)*125+4;sheet.paste(thumb,(x,y),thumb);d.text(((i%cols)*120+4,(i//cols)*125+100),item['name'][:19],fill='#b6d1d3')
 sheet.save(a.root/'Assets'/('033-'+family.split()[0]+'.png'))
print(json.dumps({'catalogue_total':len(glyphs),'new_symbols':len(manifest),'families':{f:sum(x['family']==f for x in manifest) for f in families}}))
