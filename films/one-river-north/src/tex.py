from PIL import Image,ImageDraw,ImageFont,ImageFilter
import numpy as np,random,math
F='hf/package/400Regular/NotoSansEgyptianHieroglyphs_400Regular.ttf';f=ImageFont.truetype(F,52)
G=[0x13080,0x13171,0x131CB,0x132F9,0x13216,0x1319D,0x13191,0x1317F,0x1309D,0x130C0,0x133CF,0x1337F,0x133E1,0x13254,0x132AA,0x13269,0x13283,0x1307D,0x131F3,0x133BC,0x130F2,0x1308B,0x13153,0x1313F,0x13184,0x1339B,0x132F4,0x133A1,0x13302,0x1340D,0x133D9,0x131F4]
P=[0x13051,0x1305D,0x13062,0x13066,0x1306F,0x13057,0x13056,0x1304B,0x1305B,0x1306A,0x13064,0x1307A,0x1301E,0x13000,0x13010,0x13020]
im=Image.new('L',(1024,1024),0);d=ImageDraw.Draw(im)
rnd=random.Random(3)
for j in range(16):
    for i in range(16):
        c=chr(G[(j*16+i)%32] if j<12 else P[((j-12)*16+i)%16]);b=d.textbbox((0,0),c,font=f);w,h=b[2]-b[0],b[3]-b[1]
        if w<=0 or h<=0:continue
        t=Image.new('L',(w,h),0);ImageDraw.Draw(t).text((-b[0],-b[1]),c,font=f,fill=255);s=min(54/w,56/h);t=t.resize((max(1,int(w*s)),max(1,int(h*s))),3);im.paste(t,(i*64+32-t.width//2,j*64+32-t.height//2))
im=im.filter(ImageFilter.GaussianBlur(1.3));np.asarray(im).tofile('geo/glyph.raw');im.save('glyph.png')
def save(n,I):
    a=np.asarray(I.convert('RGBA')).copy();a.tofile(f'geo/{n}.tex');open(f'geo/{n}.dim','w').write(f'{I.width} {I.height}');I.save(f'tx_{n}.png')
S=3
# 费卢卡帆船 12m x 14m, 侧面
def fel(seed,flip=False,patch=True):
    W,H=1200,1500;I=Image.new('RGBA',(W,H),(120,90,60,0));d=ImageDraw.Draw(I);r=random.Random(seed)
    def bz(p0,p1,p2,n=40):return [((1-t)**2*p0[0]+2*t*(1-t)*p1[0]+t*t*p2[0],(1-t)**2*p0[1]+2*t*(1-t)*p1[1]+t*t*p2[1]) for t in [i/n for i in range(n+1)]]
    y0=1385
    d.line([(520,1300),(545,560)],fill=(70,48,30,255),width=13)              # 桅
    A=(255,1235);T=(905,40)                                                    # 斜桁下端/上端
    foot=(985,1205)
    sail=bz(A,(560,600),T)+bz(T,(1035,640),foot)+bz(foot,(620,1275),A)
    M=Image.new('L',(W,H),0);ImageDraw.Draw(M).polygon(sail,fill=255)
    yy,xx=np.mgrid[0:H,0:W];sh=np.clip(.80+.20*np.sin((xx-250)/780*math.pi)-.10*((xx-(255+(1235-yy)*.55))/600),.55,1);seam=(np.abs(((xx*.86+yy*.45)%74)-37)>35.5)*.09
    c=np.stack([236*(sh-seam),226*(sh-seam),205*(sh-seam)],-1).clip(0,255).astype(np.uint8);I.paste(Image.fromarray(c),(0,0),M)
    d=ImageDraw.Draw(I);d.line(bz(A,(560,600),T),fill=(88,62,38,255),width=13);d.line([foot,(960,1300)],fill=(60,50,40,255),width=3);d.line([(545,560),(130,1300)],fill=(60,50,40,255),width=3)
    hull=bz((95,1290),(330,1345),(600,1345))+bz((600,1345),(930,1345),(1110,1282))+bz((1110,1282),(1080,1420),(900,1452))+bz((900,1452),(500,1475),(230,1440))+bz((230,1440),(130,1400),(95,1290))
    d.polygon(hull,fill=(206,200,188,255));d.line(bz((95,1290),(330,1345),(600,1345))+bz((600,1345),(930,1345),(1110,1282)),fill=(48,84,120,255),width=17);d.line(bz((150,1395),(560,1425),(1060,1372)),fill=(150,60,40,255),width=9)
    for x in(820,900,700): d.ellipse((x-17,1228,x+17,1264),fill=(70,46,34,255));d.polygon([(x-30,1345),(x-22,1262),(x+22,1262),(x+30,1345)],fill=(215,210,200,255) if x!=900 else (60,80,120,255))
    I=I.resize((600,750),3);return I.transpose(0) if flip else I
save('fel',fel(1));save('fel2',fel(2,True))
# 棕榈岸线 1200m x 40m
def palms(seed,W=6000,H=300,dens=150):
    r=random.Random(seed);I=Image.new('RGBA',(W,H),(38,48,26,0));d=ImageDraw.Draw(I);m=5 # px/m
    y=H-26
    pts=[(0,H)]+[(x,y-10-22*abs(math.sin(x*.013+seed))-16*r.random()) for x in range(0,W+1,14)]+[(W,H)];d.polygon(pts,fill=(44,58,28,255))
    for k in range(26):
        x=r.randrange(W);w=r.randrange(34,95);h=r.randrange(20,46);c=r.randrange(95,150);d.rectangle((x,y-h,x+w,H),fill=(c+30,c+4,c-28,255))
        for q in range(x+6,x+w-6,13):d.rectangle((q,y-h+8,q+4,y-h+15),fill=(50,38,30,255))
    for k in range(dens):
        x=r.gauss(r.choice([.1,.24,.38,.55,.7,.88])*W,W*.05)%W;h=r.randrange(55,125);ln=r.uniform(-10,10);tx,ty=x+ln,y-h;d.line([(x,H-8),(x+ln*.4,y-h*.5),(tx,ty)],fill=(74,56,38,255),width=4)
        for a in range(15):
            an=-math.pi*.12+math.pi*1.24*a/14+r.uniform(-.08,.08);L=r.uniform(20,30);px=[(tx+math.cos(an)*L*t,ty-math.sin(an)*L*t*.9+L*.75*t*t*(.6+.4*abs(math.cos(an)))) for t in(0,.25,.5,.75,1)];d.line(px,fill=(46+r.randrange(18),66+r.randrange(20),26,255),width=4)
    return I
save('palm',palms(5));save('palm2',palms(9,dens=190))
# 热气球
def ball(c1,c2):
    I=Image.new('RGBA',(400,560),(*c1,0));W,H=400,560;a=np.zeros((H,W,4),np.uint8);yy,xx=np.mgrid[0:H,0:W];cy=195;R=190
    y=(yy-cy)/R;r=np.where(y<.25,np.sqrt(np.clip(1-y*y,0,1)),np.clip(.968-(y-.25)*.68-(y-.25)**2*.10,0.0,1))*(y<1.32)
    x=(xx-200)/R;m=np.abs(x)<r;lon=np.arcsin(np.clip(x/np.maximum(r,1e-3),-1,1));s=((lon/(math.pi/8)+20).astype(int)%2)
    col=np.where(s[...,None]==0,np.array(c1),np.array(c2));sh=np.clip(1.0-.35*np.abs(x)-.15*y,.3,1)[...,None]
    a[...,:3]=np.where(m[...,None],col*sh,col).clip(0,255);a[...,3]=m*255
    I=Image.fromarray(a);d=ImageDraw.Draw(I);
    for q in(-18,18):d.line([(200+q*1.6,440),(200+q,500)],fill=(60,50,40,255),width=2)
    d.rectangle((178,498,222,530),fill=(96,64,36,255));return I
save('b0',ball((214,60,38),(240,190,60)));save('b1',ball((40,90,160),(236,226,204)));save('b2',ball((226,140,40),(120,36,60)))
