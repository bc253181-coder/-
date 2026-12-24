# Overture/OSM 轮廓 + 哨兵影像 + 高程 -> 渲染器读的二进制
import json,numpy as np,sys
from PIL import Image,ImageDraw
from scipy import ndimage as ni
from shapely.geometry import Polygon
from rasterio.warp import transform
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
gf=lambda a,s:ni.gaussian_filter(a.astype(np.float32),s)
src=open('prep.py').read();J={j[0]:j for j in eval(src[src.index('J=[')+2:src.index("\nif __name__")])}
N=2000;PX=2.0;rng=np.random.default_rng(7)
# 局部坐标: 原点, 转角(度); 清空区(局部矩形 x0,x1,y0,y1,是否清建筑,是否清树)
LOC=dict(taj=(-4,-13.7,1.5),akd=(8.2,-20.6,30.),haw=(22,2,-14.3),tnj=(-44,-26.3,19.4))
CLR=dict(taj=[(-165,165,-62,70,1,1),(-165,165,-385,-50,1,1),(-60,60,-420,-340,1,1)],akd=[(-135,135,-135,135,1,1)],haw=[(-62,30,-44,44,1,1),(0,34,-300,300,0,1)],tnj=[(-95,240,-66,70,1,1)])
def go(k):
    _,crs,b,*_=J[k];ox,oy=(b[0]+b[2])/2,(b[1]+b[3])/2;ix,iy=b[0],b[1]
    def tr(L):
        L=np.array([p[:2] for p in L]);x,y=transform('EPSG:4326',crs,L[:,0],L[:,1]);return np.stack([x,y],1)-(ox,oy)
    polys=lambda g:[[tr(r) for r in g['coordinates']]] if g['type']=='Polygon' else [[tr(r) for r in p] for p in g['coordinates']] if g['type']=='MultiPolygon' else []
    lines=lambda g:[tr(g['coordinates'])] if g['type']=='LineString' else [tr(p) for p in g['coordinates']] if g['type']=='MultiLineString' else []
    lx,ly,la=LOC[k];ca,sa=np.cos(np.radians(la)),np.sin(np.radians(la))
    loc=lambda x,y:((x-lx)*ca+(y-ly)*sa,-(x-lx)*sa+(y-ly)*ca)
    def inz(x,y,w):
        X,Y=loc(x,y);m=np.zeros(np.shape(x),bool)
        for z in CLR[k]:
            if z[w]:m|=(X>z[0])&(X<z[1])&(Y>z[2])&(Y<z[3])
        return m
    d=np.load(f'geo/{k}_raw.npz');H,W=d['h'].shape;R,G,B,NI=[d[c]/1e4 for c in'RGBN'];nv=(NI-R)/(NI+R+1e-4);alb=np.clip(np.stack([R,G,B],-1)*1.9,0,1)
    Jn=lambda t:json.load(open(f'geo/{k}_{t}.json'))
    wat,bld,road=[Image.new('L',(N,N)) for _ in range(3)];dw,db,dr=map(ImageDraw.Draw,(wat,bld,road))
    f=lambda P:[(x/PX+N/2,N/2-y/PX) for x,y in P]
    for o in Jn('water'):
        if o['c'] in('lake','river','canal','water','reservoir','pond','tank'):
            for p in polys(o['g']):
                if Polygon(p[0]).area<400:continue
                m=Image.new('L',(N,N));q=ImageDraw.Draw(m);q.polygon(f(p[0]),fill=255)
                for h in p[1:]:q.polygon(f(h),fill=0)
                wat.paste(255,(0,0),m)
    WD=dict(motorway=16,trunk=15,primary=13,secondary=10,tertiary=8,residential=5,service=4,unclassified=5,pedestrian=5,footway=2,living_street=4)
    for o in Jn('segment'):
        w=WD.get(o['c'],0)
        if w:
            for l in lines(o['g']):dr.line(f(l),fill=255 if w>=5 else 140,width=max(1,round(w/PX)))
    BL=[]
    for o in Jn('building'):
        for p in polys(o['g']):
            P=p[0];c=P.mean(0)
            if len(P)<4 or abs(P).max()>1990 or inz(c[0],c[1],4):continue
            db.polygon(f(P),fill=255);BL.append((o,P,c))
    wat,bld,road=[np.asarray(m) for m in(wat,bld,road)]
    yy,xx=np.mgrid[0:N,0:N];x=(xx+.5-N/2)*PX;y=(N/2-yy-.5)*PX;u=(x+ox-ix)/10-.5;v=H-(y+oy-iy)/10-.5
    S=lambda a:ni.map_coordinates(a.astype(np.float32),[v,u],order=1,mode='nearest')
    nd=S(nv);col=np.stack([S(alb[...,c]) for c in range(3)],-1)
    h=np.zeros((N,N),np.float32);w1=np.zeros((N,N),bool);nw=np.full((N,N),1e3)
    if k in('taj','akd','tnj'):
        w1=ni.binary_opening(wat>0,iterations=2)
        if k in('tnj','akd'):w1&=~inz(x,y,5)
        X,Y=loc(x,y)
        if k=='taj':w1&=~((abs(X)<200)&(Y<66));w1|=(abs(X)<230)&(Y>70)&(Y<140)   # 冬季水线到台基脚下
        dist=ni.distance_transform_edt(w1)*PX;nw=ni.distance_transform_edt(~w1)*PX
        lv=dict(taj=-8.5,akd=-3,tnj=-3)[k]
        bank=np.minimum(0,lv+.4+nw*(.07 if k=='taj' else .4)+(gf(rng.standard_normal((N,N)),6)*4 if k=='taj' else 0))
        if k=='taj':bank=np.where((abs(X)<158)&(Y<60)&(Y>-460),0,bank);bank=np.where((abs(X)<158)&(Y>=60)&(Y<72)&~w1,lv-.6,bank)
        h=np.where(w1,lv-.6-np.minimum(dist*.2,4),bank).astype(np.float32)
    if k=='akd':X,Y=loc(x,y);h=np.where((X>-84)&(X<43)&(abs(Y)<72),-4,h).astype(np.float32)
    veg=ss(.22,.50,nd)*(~w1);nb=ni.distance_transform_edt(bld==0)*PX;nr=ni.distance_transform_edt(road==0)*PX
    if k=='tnj':
        nz=gf(rng.standard_normal((N,N)),14);nz/=nz.std();veg=np.maximum(veg,ss(-1.0,.3,nz)*.9*(road==0)*(bld==0)*(~w1)*(np.hypot(x,y)<900))
    sp=dict(taj=8,akd=8.5,haw=9,tnj=7.5)[k];n=int(N*PX/sp);gx,gy=np.meshgrid(np.arange(n),np.arange(n));px=((gx+rng.random((n,n)))*sp-N*PX/2).ravel();py=((gy+rng.random((n,n)))*sp-N*PX/2).ravel()
    i=np.clip((px/PX+N/2).astype(int),0,N-1);j=np.clip((N/2-py/PX).astype(int),0,N-1)
    p=dict(taj=ss(.25,.6,nd)*.55,akd=ss(.22,.5,nd)*.7,haw=ss(.15,.5,nd)*.5,tnj=ss(.14,.42,nd)*.95)[k][j,i]
    if k=='tnj':p=np.maximum(p,(veg[j,i]>.5)*(np.hypot(px,py)<900)*.42)
    ok=(rng.random(len(px))<p)&(nb[j,i]>1.8)&(nr[j,i]>1.5)&(nw[j,i]>14)&~inz(px,py,5);px,py,i,j=px[ok],py[ok],i[ok],j[ok];r=rng.random(len(px))
    T=np.where(r<dict(taj=.02,akd=.03,haw=.05,tnj=.42)[k],4,0)   # 0 阔叶 3 柱柏 4 椰子
    tree=np.stack([px,py,h[j,i],T,.7+.5*rng.random(len(px)),rng.random(len(px))*6.283],1).astype('<f4')
    tree.tofile(f'geo/{k}.tree');h.astype('<f4').tofile(f'geo/{k}.hgt')
    np.concatenate([(np.sqrt(col)*255),np.stack([w1*255,road,veg*255],-1)],-1).clip(0,255).astype(np.uint8).tofile(f'geo/{k}.cls')
    with open(f'geo/{k}.bld','w') as F:
        for o,P,c in BL:
            ar=Polygon(P).area;hh=o['h'] or (o['f'] or 0)*3.2 or 0
            F.write(f"- {c[0]:.2f} {c[1]:.2f} 0 0 0 {hh:.1f} {ar:.1f} {len(P)-1} "+' '.join(f'{v:.2f}' for v in P[:-1].ravel())+'\n')
    if k=='haw':   # 远山 50m 网格: 纳哈加尔/斋格尔的阿拉瓦利山
        s=5;m=gf(d['h'],1.5)[::s,::s]-432;cc=alb[::s,::s];hh,ww=m.shape;m=np.maximum(m,0)*ss(12,40,m);qy,qx=np.mgrid[0:hh,0:ww]
        X=qx*50+5+ix-ox;Y=(H-qy*s)*10-5+iy-oy;np.array([hh,ww],'<i4').tofile(f'geo/{k}.fdim');np.stack([X,Y,m,*(np.sqrt(cc[...,c]) for c in range(3))],-1).astype('<f4').tofile(f'geo/{k}.far')
        print('dem center',d['h'][H//2-20:H//2+20,W//2-20:W//2+20].mean(),'far max',m.max())
    print(k,'trees',len(tree),'bld',len(BL),'h',h.min(),h.max(),'nd',np.percentile(nd,[10,50,90]).round(2),'water',w1.mean().round(3))
    im=(np.clip(col*1.5,0,1)**.6*255).astype(np.uint8);im[w1]=(40,80,160);im[bld>0]=im[bld>0]//2+(100,40,20);Image.fromarray(im[600:1400,600:1400]).save(f'map_{k}.png')
for k in sys.argv[1:]:go(k)
