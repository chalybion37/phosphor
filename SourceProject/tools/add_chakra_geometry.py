from pathlib import Path
from PIL import Image
import sys
from build_reference_geometry import trace
image=Image.open(sys.argv[1]);boxes=[(35,20,177,162),(207,12,355,171),(383,21,534,167),(560,20,709,165),(734,20,884,164),(908,28,1083,155),(1111,12,1269,171)]
names=['Muladhara / Root','Svadhisthana / Sacral','Manipura / Solar plexus','Anahata / Heart','Vishuddha / Throat','Ajna / Brow','Sahasrara / Crown']
p=Path(__file__).resolve().parents[1]/'Source/GlyphCatalog.h';s=p.read_text();marker='};\ninline constexpr int count='
assert '"Chakra"' not in s
rows=[]
for name,box in zip(names,boxes):
 coords=trace(image,box,True);data=','.join(str(round(x/10)) for x in coords);rows.append('{"'+name+'","Chakra","'+data+'"},');print(name,len(coords)//4)
s=s.replace(marker,'\n'.join(rows)+'\n'+marker);p.write_text(s)
