# 釉砖纹样 (RGB, 存 sqrt(线性)): c0 菊花饰带  c1 王座殿立柱  c2 棕叶饰带
import numpy as np,math
from PIL import Image,ImageDraw
BL,DB,LB,YE,WH,BK,OR=[(.020,.070,.270),(.012,.040,.165),(.085,.300,.440),(.600,.360,.060),(.640,.620,.530),(.020,.020,.026),(.45,.20,.05)]
c=lambda t:tuple(int(255*math.sqrt(v)) for v in t)
def leaf(d,x,y,a,L,w,f,rd=.75):
    P=[]
    for s in(1,-1):
        for k in(range(13) if s>0 else range(12,-1,-1)):
            t=k/12;q=w*(math.sin(math.pi*min(1,t**rd*1.0)))*s if rd<1 else w*(t**.6)*(1 if t<.8 else math.sqrt(max(0,1-((t-.8)/.2)**2)))*s;P.append((x+math.cos(a)*t*L-math.sin(a)*q,y+math.sin(a)*t*L+math.cos(a)*q))
    d.polygon(P,fill=f)
def daisy(d,x,y,r,n=14,pet=WH,mid=YE):
    for k in range(n):leaf(d,x,y,k*2*math.pi/n,r,r*.19,c(pet),2)
    d.ellipse((x-r*.30,y-r*.30,x+r*.30,y+r*.30),fill=c(BK));d.ellipse((x-r*.25,y-r*.25,x+r*.25,y+r*.25),fill=c(mid))
def save(i,im,W,H):
    im=im.resize((W,H),Image.LANCZOS);np.asarray(im).tofile(f'geo/c{i}.raw');return im
# c0: 高 1 宽 1 两朵
S=1536;im=Image.new('RGB',(S,S),c(DB));d=ImageDraw.Draw(im)
def stripes(d,W,y,h,up=1):
    q=[(YE,.0,.20),(BK,.20,.26),(WH,.26,.42),(BK,.42,.48),(LB,.48,.80),(BK,.80,.88)]
    for col,a,b in q:
        y0,y1=(y+a*h,y+b*h) if up>0 else (y-b*h,y-a*h);d.rectangle((0,y0,W,y1),fill=c(col))
    n=16
    for k in range(n): # 黑白齿
        x=W/n*k;a=(y+.26*h) if up>0 else (y-.42*h);d.rectangle((x,a,x+W/n/2,a+.16*h),fill=c(BK))
stripes(d,S,0,S*.21,1);stripes(d,S,S,S*.21,-1)
for k in(0,1):daisy(d,S*(.25+.5*k),S*.5,S*.225)
A0=save(0,im,512,512)
# c1: 宽 4.2m 高 8.4m
W,H=2048,4096;im=Image.new('RGB',(W,H),c(BL));d=ImageDraw.Draw(im);m=W/4.2;X0=W/2
def col(cx):
    # 柱身: 黄, 白边, 浅蓝芯
    top=H-6.0*m
    for w,k in((.40,WH),(.33,BK),(.29,YE),(.10,OR)):d.rectangle((cx-w*m,top-.2*m,cx+w*m,H),fill=c(k))
    for z in np.arange(.25,6.0,.52):d.rectangle((cx-.29*m,H-z*m-.03*m,cx+.29*m,H-z*m+.03*m),fill=c(BK))
    # 三层卷涡柱头
    for j,(z,s) in enumerate(((5.25,.80),(5.95,1.0),(6.70,1.22))):
        y=H-z*m
        for sg in(-1,1):
            x=cx+sg*.52*s*m;R=.34*s*m
            for r,k in((1.0,BK),(.90,WH),(.66,BK),(.58,LB if j%2 else YE),(.30,BK),(.20,WH)):d.ellipse((x-R*r,y-R*r,x+R*r,y+R*r),fill=c(k))
            d.polygon([(cx,y+.62*s*m),(cx+sg*.10*s*m,y-.30*s*m),(x,y-R),(x-sg*R*.2,y-R*.2),(cx+sg*.12*s*m,y+.62*s*m)],fill=c(WH))
        for t,k in((.17,BK),(.12,YE)):d.polygon([(cx-t*s*m,y+.6*s*m),(cx+t*s*m,y+.6*s*m),(cx+t*s*m*1.7,y-.35*s*m),(cx-t*s*m*1.7,y-.35*s*m)],fill=c(k))
    y=H-7.05*m
    for k in range(9):
        a=-math.pi/2+(k-4)*.33;leaf(d,cx,y,a,1.02*m*(1-.03*abs(k-4)),.105*m,c(WH),2);leaf(d,cx,y,a,.95*m*(1-.03*abs(k-4)),.065*m,c((YE,LB)[k%2]),2)
    d.ellipse((cx-.20*m,y-.16*m,cx+.20*m,y+.24*m),fill=c(BK));d.ellipse((cx-.15*m,y-.11*m,cx+.15*m,y+.19*m),fill=c(YE))
# 花蕾链 (跨越瓦片边缘)
def bud(x,y,s,k):
    leaf(d,x,y,-math.pi/2,.62*s*m,.15*s*m,c(BK),.75);leaf(d,x,y-.02*m,-math.pi/2,.55*s*m,.11*s*m,c(k),.75);leaf(d,x,y,-math.pi/2-.5,.40*s*m,.075*s*m,c(WH),.75);leaf(d,x,y,-math.pi/2+.5,.40*s*m,.075*s*m,c(WH),.75)
P=[]
for k in range(-2,60):
    t=k/40.;x=X0+(t-.5)*W*1.0+0;P.append((x,H-(6.0+.42*math.cos(2*math.pi*(t-.5)))*m))
for o in(-W,0,W):
    q=[(a+o,b) for a,b in P[:43]];d.line(q,fill=c(BK),width=int(.13*m));d.line(q,fill=c(WH),width=int(.07*m))
for o in(-W,0,W):
    for t,s in((-.5,1.15),(-.34,.85),(.34,.85),(.5,1.15)):
        bud(X0+t*W+o,H-(6.0+.42*math.cos(2*math.pi*t))*m,s,YE if abs(t)>.4 else LB)
col(X0)
A1=save(1,im,1024,2048)
# c2: 双棕叶饰带 1.2x1.2m
S=1536;im=Image.new('RGB',(S,S),c(BL));d=ImageDraw.Draw(im);stripes(d,S,0,S*.16,1);stripes(d,S,S,S*.16,-1)
for cx,k1 in((S*.25,YE),(S*.75,WH)):
    for up in(1,-1):
        for k in range(7):
            a=-up*math.pi/2+(k-3)*.42;L=S*(.30-.012*abs(k-3));leaf(d,cx,S*.5-up*S*.02,a,L,S*.036,c(BK),2);leaf(d,cx,S*.5-up*S*.02,a,L*.93,S*.026,c(k1 if k%2 else (WH if k1==YE else LB)),2)
    d.ellipse((cx-S*.06,S*.44,cx+S*.06,S*.56),fill=c(BK));d.ellipse((cx-S*.045,S*.455,cx+S*.045,S*.545),fill=c(OR))
A2=save(2,im,512,512)
C=Image.new('RGB',(1500,1000));C.paste(A0.resize((490,490)),(0,0));C.paste(A2.resize((490,490)),(0,500));C.paste(A1.resize((500,1000)),(500,0));C.paste(A1.resize((500,1000)),(1000,0));C.save('q.png')
