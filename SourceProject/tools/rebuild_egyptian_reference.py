"""Extract the supplied 14x14 reference as source-ink stamps; retain existing catalogue IDs."""
from pathlib import Path
from PIL import Image,ImageDraw
from scipy import ndimage
import argparse,json,hashlib
import numpy as np
p=argparse.ArgumentParser();p.add_argument('reference',type=Path);p.add_argument('--source-root',type=Path,default=Path('Source'));p.add_argument('--assets-root',type=Path,default=Path('Assets'));p.add_argument('--preview',type=Path,default=Path('Egyptian-Reference-Contact-Sheet.png'));args=p.parse_args()
glyph_path=args.source_root/'GlyphCatalog.h';ink_path=args.source_root/'InkCatalog.h'
glyph_text=glyph_path.read_text();ink_text=ink_path.read_text()
def rows(text):return [json.loads('['+line.strip().rstrip(',')[1:-1]+']') for line in text.splitlines() if line.startswith('{')]
glyphs=rows(glyph_text);inks=dict(rows(ink_text));old=[i for i,g in enumerate(glyphs) if g[1]=='Egyptian ink'];assert len(old)>=36
# First 36 existing Egyptian slots retain their identities. Re-running replaces appended reference slots too.
slots=old.copy();source=Image.open(args.reference).convert('L');grey=np.asarray(source)
folder=args.assets_root/'EgyptianReferenceCrops';folder.mkdir(parents=True,exist_ok=True);manifest=[];sheet=Image.new('RGB',(14*68,14*82),'#101a23');draw=ImageDraw.Draw(sheet)
for row in range(14):
 for col in range(14):
  box=(round(col*source.width/14),round(row*source.height/14),round((col+1)*source.width/14),round((row+1)*source.height/14));a=grey[box[1]:box[3],box[0]:box[2]].astype(float)
  alpha=np.clip((190-a)/158,0,1);alpha[a>=190]=0
  labels,num=ndimage.label(alpha>.1);counts=np.bincount(labels.ravel());alpha[(labels==0)|(counts[labels]<2)]=0
  yy,xx=np.where(alpha>.08);assert len(xx)>8,(row,col)
  alpha=alpha[yy.min():yy.max()+1,xx.min():xx.max()+1];h,w=alpha.shape;scale=1.8/max(w,h)
  # Scanline envelopes retain the supplied filled shapes and antialiased edge opacity.
  ink=[]
  for y,line in enumerate(alpha):
   level=np.rint(line*7).astype(int);x=0
   while x<w:
    if not level[x]:x+=1;continue
    end=x+1
    while end<w and level[end]==level[x]:end+=1
    ink.extend(round(v*10000) for v in [(x-w/2)*scale,(h/2-y-.5)*scale,(end-w/2)*scale,(h/2-y-.5)*scale,scale*1.12,level[x]/7]);x=end
  # Exact boundary segments are used by the thin-line fallback.
  mask=alpha>.3;contour=[]
  for y,x in zip(*np.where(mask)):
   for a,b,c,d,visible in [(x,y,x+1,y,y==0 or not mask[y-1,x]),(x+1,y,x+1,y+1,x==w-1 or not mask[y,x+1]),(x+1,y+1,x,y+1,y==h-1 or not mask[y+1,x]),(x,y+1,x,y,x==0 or not mask[y,x-1])]:
    if visible:contour.extend(round(v*1000) for v in [(a-w/2)*scale,(h/2-b)*scale,(c-w/2)*scale,(h/2-d)*scale])
  index=row*14+col
  if index<len(slots):idx=slots[index]
  else:idx=len(glyphs);slots.append(idx);glyphs.append(['','',''])
  name=f'Egyptian ref {row+1:02d}-{col+1:02d}';glyphs[idx]=[name,'Egyptian ink',','.join(map(str,contour))];inks[idx]=','.join(map(str,ink))
  png=Image.new('RGBA',(w,h),(0,0,0,0));png.putalpha(Image.fromarray(np.rint(alpha*255).astype('uint8')));filename=f'egyptian-{row+1:02d}-{col+1:02d}.png';png.save(folder/filename)
  thumb=Image.new('RGBA',(w,h),(225,208,166,0));thumb.putalpha(png.getchannel('A'));thumb.thumbnail((58,58));sheet.paste(thumb,(col*68+(68-thumb.width)//2,row*82+(60-thumb.height)//2),thumb);draw.text((col*68+10,row*82+63),f'{row+1:02d}-{col+1:02d}',fill='#b6d1d3')
  manifest.append({'catalog_id':idx,'name':name,'source_box':box,'crop':filename,'width':w,'height':h,'ink_segments':len(ink)//6,'outline_segments':len(contour)//4})
for path,text,entries in [(glyph_path,glyph_text,glyphs),(ink_path,ink_text,[[i,data] for i,data in sorted(inks.items())])]:
 start=text.index('inline const Entry entries[]={')+len('inline const Entry entries[]={');end=text.index('\n};',start)
 lines=['{'+','.join(json.dumps(v,ensure_ascii=True) for v in entry)+'},' for entry in entries]
 path.write_text(text[:start]+'\n'+'\n'.join(lines)+text[end:])
(args.assets_root/'EgyptianReferenceCrops.json').write_text(json.dumps({'source_sha256':hashlib.sha256(args.reference.read_bytes()).hexdigest(),'grid':[14,14],'symbols':manifest},indent=2))
sheet.save(args.preview);print(json.dumps({'egyptian_symbols':len(manifest),'catalogue_total':len(glyphs),'retained_slots':old[:36],'appended':len(glyphs)-659}))
