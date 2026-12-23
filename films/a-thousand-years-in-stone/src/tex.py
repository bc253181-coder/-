# 可平铺纹理: 0 卷草镶嵌 1 经文带 2 神庙浮雕(高度) 3 镂空石窗 4 莲瓣带(高度)
import numpy as np,math
from PIL import Image,ImageDraw,ImageFont
from scipy import ndimage as ni
rng=np.random.default_rng(3);S=2048
def wrap(fn):
    im=Image.new('L',(3*S,S*3));d=ImageDraw.Draw(im)
    for i in range(3):
        for j in range(3):fn(d,i*S,j*S,im)
    return im.crop((S,S,2*S,2*S))
def leaf(d,x,y,a,L,w,f=255):
    P=[];n=10
    for s in(1,-1):
        for k in(range(n+1) if s>0 else range(n,-1,-1)):
            t=k/n;q=w*math.sin(math.pi*t**.8)*s;P.append((x+math.cos(a)*t*L-math.sin(a)*q,y+math.sin(a)*t*L+math.cos(a)*q))
    d.polygon(P,fill=f)
def flower(d,x,y,r,n=8):
    for k in range(n):leaf(d,x,y,k*2*math.pi/n,r,r*.26)
    d.ellipse((x-r*.2,y-r*.2,x+r*.2,y+r*.2),fill=0);d.ellipse((x-r*.12,y-r*.12,x+r*.12,y+r*.12),fill=255)
def arab(d,ox,oy,_):
    h=S//2
    for a in range(2):
        for b in range(2):
            sg=1 if (a+b)%2 else -1;cx,cy=ox+a*h+h/2,oy+b*h+h/2;pr=None
            for k in range(0,200):
                t=k/200;r=h*.50*(1-t)**.75+h*.10*t;an=sg*(t*2.6*2*math.pi)+(0 if a else math.pi)+b*math.pi/2;p=(cx+math.cos(an)*r,cy+math.sin(an)*r)
                if pr:d.line((pr,p),fill=255,width=26)
                if k%13==6:
                    for s in(1,-1):leaf(d,p[0],p[1],an+sg*math.pi/2+s*1.0,h*.115,h*.030)
                pr=p
            flower(d,cx,cy,h*.13)
    for a in range(3):
        for b in range(3):flower(d,ox+a*h,oy+b*h,h*.12,6)
t0=wrap(arab)
# 经文带
F=ImageFont.truetype(__import__('glob').glob('f3/package/700Bold/*.ttf')[0],300,layout_engine=ImageFont.Layout.RAQM)
s='يس وَالْقُرْآنِ الْحَكِيمِ إِنَّكَ لَمِنَ الْمُرْسَلِينَ عَلَىٰ صِرَاطٍ مُسْتَقِيمٍ تَنزِيلَ الْعَزِيزِ الرَّحِيمِ'
w=int(F.getlength(s,direction='rtl'))+80;im=Image.new('L',(w,900));ImageDraw.Draw(im).text((w-40,450),s,font=F,fill=255,anchor='rm',direction='rtl');bb=im.getbbox();im=im.crop((0,bb[1]-10,w,bb[3]+10)).resize((4096,256),Image.LANCZOS);t1=im
# 浮雕: 壁柱龛内人物 + 卷草 + 联珠
Z=np.zeros((S,S),np.float32)
def bl(cx,cy,rx,ry,h,a=0.):
    global Z
    x0,x1,y0,y1=int(cx-max(rx,ry)-2),int(cx+max(rx,ry)+3),int(cy-max(rx,ry)-2),int(cy+max(rx,ry)+3);yy,xx=np.mgrid[y0:y1,x0:x1];dx,dy=xx-cx,yy-cy;c,q=math.cos(a),math.sin(a);u=(dx*c+dy*q)/rx;v=(-dx*q+dy*c)/ry;e=1-u*u-v*v;z=np.sqrt(np.clip(e,0,1))*h;iy,ix=yy%S,xx%S;Z[iy,ix]=np.maximum(Z[iy,ix],z)
def bx(x0,x1,y0,y1,h):
    yy,xx=np.mgrid[int(y0):int(y1),int(x0):int(x1)];Z[yy%S,xx%S]=np.maximum(Z[yy%S,xx%S],h)
def fig(cx,cy,H,m):  # cy 脚底
    k=H/8.;o=m*.35*k
    bl(cx-.45*k,cy-1.6*k,.42*k,1.9*k,.55,.05*m);bl(cx+.55*k+o*.5,cy-1.6*k,.42*k,1.9*k,.55,-.12*m);bl(cx+o,cy-3.5*k,1.0*k,.8*k,.7);bl(cx,cy-4.7*k,.75*k,1.2*k,.75);bl(cx-.35*k,cy-5.1*k,.5*k,.5*k,.85);bl(cx+.35*k,cy-5.1*k,.5*k,.5*k,.85)
    bl(cx-o*.4,cy-6.6*k,.55*k,.65*k,.95);bl(cx-o*.4,cy-7.6*k,.42*k,.8*k,.85)
    for s in(1,-1):bl(cx+s*1.25*k,cy-4.9*k,.28*k,1.0*k,.6,s*-.5);bl(cx+s*1.7*k,cy-5.6*k,.25*k,.8*k,.6,s*.35);bl(cx+s*1.2*k,cy-3.7*k,.25*k,.9*k,.6,s*.5)
R=S//2
for r in range(2):
    y0=r*R;bx(0,S,y0,y0+R*.045,.8)
    for i in range(32):bl((i+.5)*S/32,y0+R*.085,S/80,S/80,.7)
    bx(0,S,y0+R*.12,y0+R*.15,.65)
    n=4
    for i in range(n):
        x=(i+.5)*S/n;W=S/n
        for s in(1,-1):bx(x+s*W*.36-W*.045,x+s*W*.36+W*.045,y0+R*.24,y0+R*.90,.62);bx(x+s*W*.36-W*.075,x+s*W*.36+W*.075,y0+R*.22,y0+R*.27,.8);bx(x+s*W*.36-W*.07,x+s*W*.36+W*.07,y0+R*.86,y0+R*.91,.75)
        for a in np.linspace(0,math.pi,15):bl(x+math.cos(a)*W*.30,y0+R*.36-math.sin(a)*R*.13,W*.045,W*.045,.75)
        fig(x,y0+R*.88,R*.56,1 if (i+r)%2 else -1)
        for q in range(9):bl(x+W*.5+(q%3-1)*W*.035,y0+R*(.30+.065*q),W*.036,W*.03,.45)
    bx(0,S,y0+R*.92,y0+R*.95,.7)
t2=Image.fromarray((np.clip(ni.gaussian_filter(Z,2.2,mode='wrap'),0,1)*255).astype('u1'))
# 镂空石窗: 六角星格
yy,xx=np.mgrid[0:S,0:S]/S*4*2*np.pi;r3=np.sqrt(3)
v=np.minimum.reduce([np.abs(np.sin(xx*.5*2)),np.abs(np.sin((xx+2*yy)*.5)),np.abs(np.sin((xx-2*yy)*.5))])
t3=Image.fromarray(((v<.42)*255).astype('u1'))
# 莲瓣
Z=np.zeros((S,S),np.float32)
for r in range(4):
    for i in range(8):
        cx=(i+.5*(r%2))*S/8;cy=(r+.62)*S/4;bl(cx,cy,S/18,S/8.2,.9);bl(cx,cy,S/30,S/11,1.0)
t4=Image.fromarray((ni.gaussian_filter(np.clip(Z,0,1),2.,mode='wrap')*255).astype('u1'))
L=[t.resize((1024,1024),Image.LANCZOS) if t.size[0]==S else t for t in(t0,t1,t2,t3,t4)]
for i,t in enumerate(L):np.asarray(t).tofile(f'geo/t{i}.raw');print(i,t.size,np.asarray(t).mean()/255)
C=Image.new('L',(1540,1290));[C.paste(t.resize((512,512)),(i%3*514,i//3*514)) for i,t in enumerate([L[0],L[2],L[3],L[4]])];C.paste(L[1].resize((1540,96)),(0,1100));C.save('q.png')
