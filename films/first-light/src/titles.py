# 字幕层：各国文字 + 英文名 + 地点年代；片名与署名
from PIL import Image,ImageDraw,ImageFont,ImageFilter
import glob,os
os.makedirs('ti',exist_ok=True)
F=lambda k,s,w='400Regular':ImageFont.truetype(glob.glob(f'f/{k}/package/{w}/*.ttf')[0],s)
W=(255,250,240,255);G=(236,196,120,255)
def tr(d,x,y,t,f,sp,fill=W,an='l'):
    w=sum(d.textlength(c,font=f)+sp for c in t)-sp
    if an=='c':x-=w/2
    for c in t:d.text((x,y),c,font=f,fill=fill,anchor='ls');x+=d.textlength(c,font=f)+sp
    return w
def out(n,im,glow=(),gs=130,bl=80):
    g=Image.new('L',im.size,0);q=ImageDraw.Draw(g)
    for b in glow:q.ellipse(b,fill=gs)
    g=g.filter(ImageFilter.GaussianBlur(bl));k=Image.new('RGBA',im.size,(0,0,0,0));k.putalpha(g)
    a=im.split()[3];sh=a.filter(ImageFilter.GaussianBlur(7)).point(lambda v:min(255,int(v*1.2)));o=Image.new('RGBA',im.size,(0,0,0,0));o.putalpha(sh.point(lambda v:int(v*.6)))
    Image.alpha_composite(Image.alpha_composite(k,o),im).save(f'ti/{n}.png')
def new():
    im=Image.new('RGBA',(1920,1080),(255,250,240,0));return im,ImageDraw.Draw(im)
N=dict(eg=('EGYPT','\U0001318E\U00013153\U000133CF\U00013296','noto-sans-egyptian-hieroglyphs',60),bb=('BABYLON','\U0001218D\U0001202D\U0001228F\U000121A0','noto-sans-cuneiform',46),
 india=('INDIA','\U0001102A\U00011038\U0001102D\U00011022','noto-sans-brahmi',56),cn=('CHINA','中國','cactus-classical-serif',58))
for k,(e,s,fn,z) in N.items():
    im,d=new()
    if k=='india':d.text((124,752),s,font=F(fn,z),fill=G,anchor='ls')
    else:tr(d,124,752,s,F(fn,z),10,G)
    tr(d,120,836,e,F('jost',84,'300Light'),20)
    out('n_'+k,im,[(-120,620,900,980)],165)
P=dict(abu='ABU SIMBEL, 13TH CENTURY BC',sph='THE GREAT SPHINX, ABOUT 2500 BC',giz='THE PYRAMIDS OF GIZA, ABOUT 2550 BC',ish='THE ISHTAR GATE, ABOUT 575 BC',ete='ETEMENANKI, 6TH CENTURY BC',
 bri='BRIHADEESWARAR TEMPLE, AD 1010',taj='TAJ MAHAL, 17TH CENTURY',toh='THE TEMPLE OF HEAVEN, FOUNDED 1420',sum='THE SUMMER PALACE, 18TH CENTURY')
for k,t in P.items():
    im,d=new();w=tr(d,124,888,t,F('jost',28,'500Medium'),4);out('p_'+k,im,[(20,820,260+w,960)],215 if k=='toh' else 120,45)
im,d=new();tr(d,960,602,'FIRST LIGHT',F('jost',150,'300Light'),46,W,'c');im.save('ti/title.png')
im,d=new();tr(d,960,728,'THE FOUR ANCIENT CIVILISATIONS',F('jost',38,'400Regular'),13,W,'c');im.save('ti/sub.png')
im,d=new()
for i,t in enumerate(('Digital reconstructions based on elevation data, satellite imagery and published measurements.','Map data: Overture Maps, © OpenStreetMap contributors (ODbL). Contains modified Copernicus Sentinel data 2021–2025.')):tr(d,960,988+i*32,t,F('jost',22),.4,(205,205,210,240),'c')
im.save('ti/cred.png')
