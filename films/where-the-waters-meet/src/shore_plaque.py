# scene.py 之后运行：长廊走向、昆明湖岸线、三块匾额的贴图
import json,glob,numpy as np
from PIL import Image,ImageDraw,ImageFont
exec(open('scene.py').read().split('# 名称')[0])
O=(437814,4427300);row=lambda r:f'{len(r)} '+' '.join(f'{v:.2f}' for v in r.ravel())
L=[l-O for o in json.load(open('geo/yhy_segment.json')) if o['n']=='长廊' for l in lines(o['g'])]
open('geo/lang.txt','w').write('\n'.join(map(row,L)))
R=[r-O for o in json.load(open('geo/yhy_water.json')) if o['n']=='昆明湖' for p in polys(o['g']) for r in p]
open('geo/shore.txt','w').write(''.join(row(r)+'\n' for r in R))
F=glob.glob('f1/package/*/*SemiBold*.ttf')[0]
im=Image.new('L',(512,512*3),0);d=ImageDraw.Draw(im)
def plq(y,t,vert,s):
    d.rectangle((14,y+14,497,y+497),outline=200,width=16);f=ImageFont.truetype(F,s);n=len(t)
    for i,c in enumerate(t):
        cx,cy=(256,y+512*(i+.5)/n*.86+36) if vert else (512*(i+.5)/n*.88+31,y+256)
        g=Image.new('L',(s*2,s*2),0);ImageDraw.Draw(g).text((s,s),c,font=f,fill=255,anchor='mm')
        g=g.resize((int(s*2*(1.35 if vert else .46)),int(s*2*(.92 if vert else 1.45))));im.paste(255,(int(cx-g.width/2),int(cy-g.height/2)),g)
plq(0,'祈年殿',True,150);plq(512,'院部督總隸直',False,165);plq(1024,'明生公',False,220)
np.asarray(im).tofile('geo/plq.raw')
