# 古城(anc)与今天的遗址(now) -> 渲染器读的二进制. 坐标系: 原点=塔心, +y=古城北, 相对正北转 15.2 度
import json,numpy as np
from PIL import Image,ImageDraw
from scipy import ndimage as ni
from rasterio.warp import transform
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
gf=lambda a,s:ni.gaussian_filter(a.astype(np.float32),s)
N=2000;PX=2.0;rng=np.random.default_rng(11)
yy,xx=np.mgrid[0:N,0:N];X=(xx+.5-N/2)*PX;Y=(N/2-yy-.5)*PX
def fbm(s,seed=0):
    r=np.random.default_rng(seed);o=np.zeros((N,N),np.float32);a=1
    for k in range(4):g=gf(r.standard_normal((N,N)),max(s/2**k,.6));o+=a*g/g.std();a*=.5
    return o/o.std()
def save(k,h,col,w,road,veg,T):
    h.astype('<f4').tofile(f'geo/{k}.hgt');np.concatenate([(np.sqrt(np.clip(col/.55,0,1))*255),np.stack([w*255,road*255,veg*255],-1)],-1).clip(0,255).astype(np.uint8).tofile(f'geo/{k}.cls')
    np.concatenate(T).astype('<f4').tofile(f'geo/{k}.tree')
    im=(np.clip(col*2.2,0,1)**.6*255).astype('u1');im[w>.5]=(30,70,120);return im
#---------------------------------------------------------------- 古代
def xc(y):return -172-260*np.maximum(0,(y-850)/1000)**2-200*np.maximum(0,(-450-y)/1000)**2
WX0,WX1,WY0,WY1=-880,1250,-790,724
def anc():
    d=np.abs(X-xc(Y))-60;n1=fbm(40,1);w=d<0
    inside=(X>WX0)&(X<WX1)&(Y>WY0)&(Y<WY1)
    moat=((np.abs(Y-(WY1+52))<13)&(X>-60)&(X<WX1+66)&(np.abs(X-345)>19))|((np.abs(X-(WX1+52))<13)&(Y<WY1+66)&(Y>WY0-66))|((np.abs(Y-(WY0-52))<13)&(X>-100)&(X<WX1+66))
    dm=ni.distance_transform_edt(~moat)*PX;db=ni.distance_transform_edt(~(w|moat))*PX
    quay=(np.abs(Y-100)<760)
    bank=np.where(quay,0,np.minimum(0,-4.6+db*.22))
    h=np.where(w|moat,-6.5-np.minimum(ni.distance_transform_edt(w|moat)*PX*.15,3),bank)+np.where(w|moat,0,np.where(inside,0,n1*.25))
    # 外郊田块
    a=.28;u=X*np.cos(a)+Y*np.sin(a);v=-X*np.sin(a)+Y*np.cos(a);cu=np.floor(u/240);cv=np.floor((v+cu%2*70)/170);hh=(np.sin(cu*127.1+cv*311.7)*43758.5453)%1
    su=np.floor((u%240)/np.where(hh<.5,24,240));sv=np.floor(((v+cu%2*70)%170)/np.where(hh<.5,170,21));q=(np.sin(cu*12.9+cv*78.2+su*37.7+sv*91.1)*43758.5453)%1
    C=np.array([[.115,.150,.045],[.085,.125,.035],[.30,.235,.10],[.26,.20,.13],[.145,.165,.06],[.20,.15,.095]]);ci=np.digitize(q,[.26,.50,.64,.78,.92]);fld=C[ci]*(1+.18*n1[...,None]*.6)
    edge=(np.minimum(u%240,240-u%240)<2.5)|(np.minimum((v+cu%2*70)%170,170-(v+cu%2*70)%170)<2.5)
    fld[edge]=(.17,.145,.09)
    can=(np.abs((u%960)-480)<4)&~inside;fld[can]=(.03,.05,.045)
    grove=ss(.35,.75,fbm(70,3)-.0+1.0*(np.abs(d-60)<70)*(~inside))
    veg=np.where(inside,0,np.where(ci==2,.2,np.where(ci==3,.1,np.where(ci==5,.1,.75))))
    fld=fld*(1-.35*grove[...,None])+np.array([.07,.085,.03])*.35*grove[...,None];
    ground=np.array([.40,.30,.195])*(1+.10*n1[...,None]);col=np.where(inside[...,None],ground,fld)
    # 街道
    road=np.zeros((N,N),bool);road|=(np.abs(X-345)<10)&(Y>-226)&(Y<1150);road|=(np.abs(Y+215)<10)&(X>-112)&(X<WX1)
    ST=[('x',520,5),('x',700,4),('x',880,5),('x',1070,4),('y',420,5),('y',150,4),('y',-60,4),('y',-480,5),('y',-640,4),('x',-420,5),('x',-640,4),('x',110,4)]
    for a_,c,r in ST:road|=((np.abs(X-c)<r) if a_=='x' else (np.abs(Y-c)<r))&inside
    # 大建筑占地 (x0,x1,y0,y1)
    BIG=[(-112,336,505,770),(-108,356,-226,345),(-75,75,-400,-240),(80,150,-400,-300),(325,365,-230,1200),(385,440,628,690),(560,625,250,320),(740,800,-20,40),(930,990,480,540),(-600,-540,120,190),(-720,-665,-300,-240),(560,620,-420,-360),(880,960,-560,-490)]
    def blk(x,y,m=0):
        b=np.zeros(x.shape,bool)
        for x0,x1,y0,y1 in BIG:b|=(x>x0-m)&(x<x1+m)&(y>y0-m)&(y<y1+m)
        return b
    # 民居地块
    H=[];LX,LY=17.6,15.6
    iy=np.arange(int(WY0/LY)-1,int(WY1/LY)+2);ix=np.arange(int(WX0/LX)-1,int(WX1/LX)+2);gx,gy=np.meshgrid(ix,iy);x=gx*LX+np.floor(gx/6)*3.4;y=gy*LY+np.floor(gy/2)*3.6;x+=rng.normal(0,.25,x.shape);y+=rng.normal(0,.25,y.shape);x,y=x.ravel(),y.ravel();r=rng.random(len(x))
    ok=(x>WX0+34)&(x<WX1-34)&(y>WY0+34)&(y<WY1-34)&~blk(x,y,8)&(np.abs(x-xc(y))>60+24)&(np.abs(x-345)>21)&~((np.abs(y+215)<20)&(x>-112))
    for a_,c,q_ in ST:ok&=np.abs((x if a_=='x' else y)-c)>q_+8
    ok&=(np.hypot(x,y)<2600);emp=ok&(r<.055);hs=ok&(r>=.055);n=hs.sum()
    H=np.stack([x[hs],y[hs],np.zeros(n),10+np.floor(rng.random(n)*6),.93+.09*rng.random(n),np.floor(rng.random(n)*4)*np.pi/2+rng.normal(0,.012,n)],1)
    # 树
    T=[H]
    k=emp.sum();e=np.repeat(np.stack([x[emp],y[emp]],1),5,0)+rng.normal(0,4.2,(k*5,2));T.append(np.stack([e[:,0],e[:,1],0*e[:,0],np.where(rng.random(len(e))<.72,4,0),.75+.4*rng.random(len(e)),rng.random(len(e))*6.28],1))
    sp=8.2;m=int(N*PX/sp);a,b=np.meshgrid(np.arange(m),np.arange(m));px=((a+rng.random((m,m)))*sp-N*PX/2).ravel();py=((b+rng.random((m,m)))*sp-N*PX/2).ravel();i=np.clip((px/PX+N/2).astype(int),0,N-1);j=np.clip((N/2-py/PX).astype(int),0,N-1)
    dd=np.abs(px-xc(py))-60;out=~((px>WX0-40)&(px<WX1+90)&(py>WY0-90)&(py<WY1+90));riv=(dd>7)&(dd<46)&((px<-172)|(py>830)|(py<-820))
    p=np.where(out,grove[j,i]*.85+.012,0);p=np.where(riv&((px<-172)|out),.62,p);p=np.where(edge[j,i]&out,np.maximum(p,.14),p)
    k=(rng.random(len(px))<p)&(db[j,i]>5)&~road[j,i]&~((px<WX0+45)&(px>WX0-30))&(np.abs(px-345)>26)&((px>-150)|(np.abs(py+215)>14))&~can[j,i];px,py,j,i=px[k],py[k],j[k],i[k]
    T.append(np.stack([px,py,h[j,i],np.where(rng.random(len(px))<.86,4,0),.8+.45*rng.random(len(px)),rng.random(len(px))*6.28],1))
    im=save('anc',h,col,(w|moat).astype(float),road.astype(float),veg,T);im[road]=(200,190,170)
    for q in H[:,:2]:
        a,b=int(q[0]/PX+N/2),int(N/2-q[1]/PX);im[max(b-3,0):b+4,max(a-3,0):a+4]=(150,105,70)
    Image.fromarray(im).save('map_anc.png');print('houses',len(H),'trees',len(px))
#---------------------------------------------------------------- 今天
def now():
    ox,oy=445610,3600030;TH=np.radians(15.2);cx,cy=27.7,-1.0;c,s=np.cos(TH),np.sin(TH)
    toc=lambda x,y:((x-cx)*c+(y-cy)*s,-(x-cx)*s+(y-cy)*c);mx=X*c-Y*s+cx;my=X*s+Y*c+cy
    d=np.load('geo/now_raw.npz');Hh,W=d['h'].shape;u=(mx+4500)/10-.5;v=Hh-(my+4500)/10-.5;S=lambda a:ni.map_coordinates(a.astype(np.float32),[v,u],order=3,mode='nearest')
    R,G,B,NI=[S(d[k])/1e4 for k in'RGBN'];col=np.clip(np.stack([R,G,B],-1)*1.35,0.01,1);nd=(NI-R)/(NI+R+1e-4);dem=gf(S(d['h']),6);dem-=dem[N//2,N//2]
    f=lambda P:[(a/PX+N/2,N/2-b/PX) for a,b in P];Jn=lambda t:json.load(open(f'geo/now_{t}.json'))
    def rings(g):
        for pol in([g['coordinates']] if g['type']=='Polygon' else g['coordinates'] if g['type']=='MultiPolygon' else []):
            o=[]
            for r in pol:
                P=np.array([q[:2] for q in r]);x,y=transform('EPSG:4326','EPSG:32638',P[:,0],P[:,1]);o.append(np.stack(toc(np.array(x)-ox,np.array(y)-oy),1))
            yield o
    riv=Image.new('L',(N,N));sq=Image.new('L',(N*4,N*4));bl=Image.new('L',(N,N));rd=Image.new('L',(N,N));f4=lambda P:[(a*4,b*4) for a,b in f(P)]
    for o in Jn('water'):
        for r in rings(o['g']):
            if o['c']=='water' and abs(r[0].mean(0)).max()<80:
                ImageDraw.Draw(sq).polygon(f4(r[0]),fill=255);ImageDraw.Draw(sq).polygon(f4(r[1]),fill=0);np.savetxt('geo/moat.txt',r[0],'%.2f')
            else:
                q=ImageDraw.Draw(riv);q.polygon(f(r[0]),fill=255)
                for z in r[1:]:q.polygon(f(z),fill=0)
    sq=np.asarray(sq.resize((N,N),Image.BOX))>127;riv=np.asarray(riv)>0;BL=[]
    for o in Jn('building'):
        for r in rings(o['g']):
            P=r[0]
            if len(P)<4 or abs(P).max()>1990:continue
            ImageDraw.Draw(bl).polygon(f(P),fill=255);BL.append((o,P))
    for o in Jn('segment'):
        g=o['g'];L=[g['coordinates']] if g['type']=='LineString' else g['coordinates'] if g['type']=='MultiLineString' else []
        for l in L:
            P=np.array([q[:2] for q in l]);x,y=transform('EPSG:4326','EPSG:32638',P[:,0],P[:,1]);ImageDraw.Draw(rd).line(f(np.stack(toc(np.array(x)-ox,np.array(y)-oy),1)),fill=255 if o['c'] in('primary','secondary','tertiary','residential') else 120,width=3)
    bl,rd=[np.asarray(a) for a in(bl,rd)];w=sq|riv;ds=ni.distance_transform_edt(~sq)*PX;dr=ni.distance_transform_edt(~riv)*PX;n1=fbm(10,5);n2=fbm(45,6)
    r=np.maximum(np.abs(X),np.abs(Y));base=dem*.0+n1*.16+n2*.35+1.1*np.exp(-((ds-13)/7.)**2)*(r>40)*(.7+.3*n1)   # 沟外翻出的土垄
    base=np.where(r<30,1.2*ss(30,14,r)-.5+n1*.12,base)          # 中央残留的土坯芯
    h=np.where(ds<7,np.minimum(base,-1.75+ds*.42),base);h=np.where(dr<30,np.minimum(h,-4+dr*.14),h)
    h=np.where(sq,-2.6-np.minimum(ni.distance_transform_edt(sq)*PX*.12,.8),h);h=np.where(riv,-7,h)
    veg=ss(.16,.42,nd)*(~w);veg=np.maximum(veg,ss(7,1,ds)*.9*(~w))
    T=[];sp=7.5;m=int(N*PX/sp);a,b=np.meshgrid(np.arange(m),np.arange(m));px=((a+rng.random((m,m)))*sp-N*PX/2).ravel();py=((b+rng.random((m,m)))*sp-N*PX/2).ravel();i=np.clip((px/PX+N/2).astype(int),0,N-1);j=np.clip((N/2-py/PX).astype(int),0,N-1);nb=ni.distance_transform_edt(bl==0)*PX
    p=ss(.26,.50,nd)[j,i]*.62;k=(rng.random(len(px))<p)&(nb[j,i]>2)&(ds[j,i]>30)&(dr[j,i]>9)&(rd[j,i]==0);px,py,i,j=px[k],py[k],i[k],j[k]
    T.append(np.stack([px,py,h[j,i],np.where(rng.random(len(px))<.7,4,0),.7+.4*rng.random(len(px)),rng.random(len(px))*6.28],1))
    # 沟边芦苇(20) 与柽柳丛(21)
    cand=np.argwhere((ds>0)&(ds<3.2));k=rng.random(len(cand))<.85;q=np.repeat(cand[k],2,0)+rng.random((k.sum()*2,2));x=(q[:,1]-N/2)*PX;y=(N/2-q[:,0])*PX;T.append(np.stack([x,y,np.full(len(x),-1.9),np.full(len(x),20.),.7+.6*rng.random(len(x)),rng.random(len(x))*6.28],1))
    x=rng.uniform(-420,420,5200);y=rng.uniform(-420,420,5200);i=(x/PX+N/2).astype(int);j=(N/2-y/PX).astype(int);k=(ds[j,i]>5)&(rng.random(len(x))<.10+.8*ss(.3,1.3,n2[j,i])*.6+.5*(ds[j,i]<18))&(rd[j,i]==0)&(dr[j,i]>8);x,y,i,j=x[k],y[k],i[k],j[k];T.append(np.stack([x,y,h[j,i],np.full(len(x),21.),.45+.7*rng.random(len(x))**2,rng.random(len(x))*6.28],1))
    im=save('now',h.astype(np.float32),col,w.astype(float),rd/255.,veg,T)
    with open('geo/now.bld','w') as F:
        for o,P in BL:
            cc=P.mean(0);hh=o['h'] or (o['f'] or 0)*3.2 or 3.6+4*rng.random();F.write(f"- {cc[0]:.2f} {cc[1]:.2f} 0 0 0 {hh:.1f} 0 {len(P)-1} "+' '.join(f'{v:.2f}' for v in P[:-1].ravel())+'\n')
    im[bl>0]=(230,120,60);Image.fromarray(im).save('map_now.png');print('now trees',[len(t) for t in T],'bld',len(BL),'moat',sq.sum()*4,'m2')
anc();now()
