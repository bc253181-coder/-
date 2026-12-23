# 把 Overture/OSM 轮廓、哨兵影像、高程整理成渲染器读的二进制
import json,numpy as np,sys
from PIL import Image,ImageDraw
from scipy import ndimage as ni
from shapely.geometry import Polygon,Point
from rasterio.warp import transform
gf=lambda a,s:ni.gaussian_filter(a.astype(np.float32),s)
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
def tr(L):
    L=np.array([p[:2] for p in L]);x,y=transform('EPSG:4326','EPSG:32650',L[:,0],L[:,1]);return np.stack([x,y],1)
def polys(g):
    t=g['type'];c=g['coordinates'];return [[tr(r) for r in c]] if t=='Polygon' else [[tr(r) for r in p] for p in c] if t=='MultiPolygon' else []
def lines(g):
    t=g['type'];c=g['coordinates'];return [tr(c)] if t=='LineString' else [tr(p) for p in c] if t=='MultiLineString' else []
def obb(R):
    r=Polygon(R).minimum_rotated_rectangle;c=np.array(r.exterior.coords)[:4];e1=c[1]-c[0];e2=c[2]-c[1];a,b=np.hypot(*e1),np.hypot(*e2)
    if a<b:e1,a,b=e2,b,a
    an=np.arctan2(e1[1],e1[0]);an=(an+np.pi/2)%np.pi-np.pi/2;return c.mean(0),a,b,an
# 名称: 原点, 影像, 影像西南角
SITE=dict(yhy=((437814,4427300),'bj',(430000,4410000)),tt=((449260,4414400),'bj',(430000,4410000)),bd=((369116,4302250),'bd',(365000,4298000)),tj=((515596,4333815),'tj',(509000,4327000)))
N=2000;PX=2.0   # 分类栅格 4km, 2m
rng=np.random.default_rng(7)
def go(k):
    (ox,oy),im,(ix,iy)=SITE[k];d=np.load(f'geo/{im}_raw.npz');H,W=d['h'].shape
    R,G,B,NI=[d[c]/1e4 for c in'RGBN'];nv=(NI-R)/(NI+R+1e-4)
    alb=np.clip(np.stack([R,G,B],-1)*1.9,0,1)
    J=lambda t:json.load(open(f'geo/{k}_{t}.json'))
    wat=Image.new('L',(N,N));bld=Image.new('L',(N,N));road=Image.new('L',(N,N));dw,db,dr=map(ImageDraw.Draw,(wat,bld,road))
    f=lambda P:[((x-ox)/PX+N/2,(oy-y)/PX+N/2) for x,y in P]
    for o in J('water'):
        if o['c'] in('lake','river','canal','water','reservoir','basin','pond') and not(k=='tt'):
            for p in polys(o['g']):
                if k=='bd':continue
                a=Polygon(p[0]).area
                if a<150 or o['c']=='basin':continue
                m=Image.new('L',(N,N));q=ImageDraw.Draw(m);q.polygon(f(p[0]),fill=255)
                for h in p[1:]:q.polygon(f(h),fill=0)
                wat.paste(255,(0,0),m)
    WD=dict(motorway=16,trunk=16,primary=14,secondary=11,tertiary=9,residential=6,service=4,unclassified=6,pedestrian=6,footway=3,path=2,steps=3,living_street=5)
    for o in J('segment'):
        w=WD.get(o['c'],0)
        if w and not(k=='yhy' and o['n'] and '孔桥' in o['n']):
            for l in lines(o['g']):
                q=f(l);dr.line(q,fill=(255 if w>=6 else 140),width=max(1,round(w/PX)))
    BL=[]
    for o in J('building'):
        for p in polys(o['g']):
            P=p[0]-(ox,oy);
            if len(P)<4 or abs(P).max()>1990:continue
            db.polygon(f(p[0]),fill=255);c,a,b,an=obb(P);BL.append((o,P,c,a,b,an))
    wat,bld,road=[np.asarray(m) for m in(wat,bld,road)]
    # 10m 影像 -> 2m
    yy,xx=np.mgrid[0:N,0:N];X=(xx+.5-N/2)*PX+ox;Y=(N/2-yy-.5)*PX+oy;u=(X-ix)/10-.5;v=H-(Y-iy)/10-.5
    S=lambda a:ni.map_coordinates(a.astype(np.float32),[v,u],order=1,mode='nearest')
    nd=S(nv);col=np.stack([S(alb[...,c]) for c in range(3)],-1)
    # 高程
    dem=d['h'].astype(np.float32)
    if k=='yhy':
        LV=49.;h=gf(S(dem),6)-LV;lake=wat>0;hill=ss(3,14,h)
        h=h*hill+np.minimum(h,1.6)*(1-hill);h=np.maximum(h,1.5);h=h+0
    else:h=np.zeros((N,N),np.float32)
    lvl={'yhy':0.,'tj':-4.5}.get(k,-99.);w1=ni.binary_opening(wat>0,iterations=1) if lvl>-99 else np.zeros((N,N),bool)
    dist=ni.distance_transform_edt(w1)*PX;h=np.where(w1,np.where(dist>1,lvl-1-np.minimum(dist*.3,4),lvl-.5),h).astype(np.float32)
    # 植被/树
    veg=ss(.30,.55,nd)*(1-(w1>0));tree=[]
    nb=ni.distance_transform_edt(bld==0)*PX;nr=ni.distance_transform_edt(road==0)*PX;nw=ni.distance_transform_edt(~w1)*PX
    sp=dict(yhy=6.4,tt=6.2,bd=9,tj=9)[k];n=int(N*PX/sp);gx,gy=np.meshgrid(np.arange(n),np.arange(n));px=((gx+rng.random((n,n)))*sp-N*PX/2).ravel();py=((gy+rng.random((n,n)))*sp-N*PX/2).ravel()
    i=np.clip((px/PX+N/2).astype(int),0,N-1);j=np.clip((N/2-py/PX).astype(int),0,N-1)
    p=dict(yhy=ss(.33,.50,nd),tt=ss(.36,.52,nd),bd=ss(.25,.6,nd)*.5,tj=ss(.25,.55,nd)*.6)[k][j,i]
    ok=(rng.random(len(px))<p)&(nb[j,i]>2.6)&(nr[j,i]>1.5)&(nw[j,i]>5)&(~w1[j,i])
    px,py,i,j=px[ok],py[ok],i[ok],j[ok];r=rng.random(len(px));T=np.zeros(len(px))
    if k=='tt':T=np.where(r<.72,1,0)          # 1 柏 0 阔叶 2 柳
    if k=='yhy':T=np.where((h[j,i]>6)&(r<.62),1,0);T=np.where((nw[j,i]<16)&(h[j,i]<4),2,T)
    if k=='bd':T=np.where(r<.35,1,0)
    if k=='tj':T=np.where((nw[j,i]<22),2,0)
    sc=.75+.5*rng.random(len(px));tree=np.stack([px,py,h[j,i],T,sc,rng.random(len(px))*6.283],1).astype('<f4')
    # 沿岸柳树
    if k=='yhy':
        sh=(nw>6)&(nw<9)&(bld==0)&(h<4);jj,ii=np.nonzero(sh);q=rng.permutation(len(jj));keep=[];occ=set()
        for a in q:
            c=(ii[a]//6,jj[a]//6)
            if c in occ:continue
            occ.add(c);keep.append(a)
        x=(ii[keep]+.5-N/2)*PX;y=(N/2-jj[keep]-.5)*PX;m=~((abs(x+295)<95)&(y>250));x,y=x[m],y[m];tree=np.concatenate([tree,np.stack([x,y,0*x+1.6,0*x+2,.8+.4*rng.random(len(x)),6.28*rng.random(len(x))],1).astype('<f4')])
    tree.tofile(f'geo/{k}.tree')
    h.astype('<f4').tofile(f'geo/{k}.hgt')
    # 栅格: rgb(sqrt), water, road, veg
    np.concatenate([(np.sqrt(col)*255),np.stack([w1*255,road,veg*255],-1)],-1).clip(0,255).astype(np.uint8).tofile(f'geo/{k}.cls')
    # 建筑
    with open(f'geo/{k}.bld','w') as F:
        for o,P,c,a,b,an in BL:
            hh=o['h'] or (o['f'] or 0)*3.2 or 0;ar=Polygon(P).area
            F.write(f"{(o['n'] or '-').replace(' ','_')} {c[0]:.2f} {c[1]:.2f} {a:.2f} {b:.2f} {an:.4f} {hh:.1f} {ar:.1f} {len(P)} "+' '.join(f'{v:.2f}' for v in P.ravel())+'\n')
    # 远景 50m 网格 (仅北京西山)
    if im=='bj':
        s=5;m=gf(dem,2)[::s,::s]-dict(yhy=49,tt=42)[k];cc=alb[::s,::s];hh,ww=m.shape
        m=np.maximum(m,0)*(ss(6,30,m) if k=="yhy" else ss(60,130,m));gy,gx=np.mgrid[0:hh,0:ww];x=gx*50+5+ix-ox;y=(H-gy*s)*10-5+iy-oy
        np.array([hh,ww],'<i4').tofile(f'geo/{k}.fdim');np.stack([x,y,m,*(np.sqrt(cc[...,c]) for c in range(3))],-1).astype('<f4').tofile(f'geo/{k}.far')
    print(k,'trees',len(tree),'bld',len(BL),'h',h.min(),h.max(),'nd',np.percentile(nd,[10,50,90]).round(2),'max at',[(int(v)) for v in ((h.argmax()%N-N/2)*PX,(N/2-h.argmax()//N)*PX)])
    if k=='yhy':print('tower z',h[int(N/2-472/PX),int(-301/PX+N/2)],'zhihuihai',h[int(N/2-518/PX),int(-301/PX+N/2)],'peak W',m.max())
for k in sys.argv[1:] or SITE:go(k)
