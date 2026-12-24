import numpy as np
from scipy import ndimage as ni
from PIL import Image
from rasterio.warp import transform
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
gf=lambda a,s:ni.gaussian_filter(a.astype(np.float32),s).astype(np.float32)
O=dict(giza=(312000,3311000),luxor=(448000,2834000),aswan=(477000,2637000))
P=dict(khufu=(29.97917,31.13417),khafre=(29.97604,31.13090),menk=(29.97250,31.12820),sphinx=(29.97526,31.13758))
L={}
for k,(a,o) in P.items():
    e,n=transform('EPSG:4326','EPSG:32636',[o],[a]);L[k]=(e[0]-O['giza'][0],n[0]-O['giza'][1])
print(L)
for name,sm in(('giza',3.0),('luxor',1.2),('aswan',0.9)):
    d=np.load(f'geo/{name}_raw.npz');h=d['h'];R,G,B,N,S=[d[k]/1e4 for k in'RGBNS'];H,W=h.shape
    yy,xx=np.mgrid[0:H,0:W];X=xx*10+5.;Y=(H-yy)*10-5.
    nd=(G-N)/(G+N+1e-4);nv=(N-R)/(N+R+1e-4);w=(nd>0.05)&(S<0.10)&(N<.12)
    if name=='giza':w&=False
    w=ni.binary_opening(w,iterations=1);lab,n=ni.label(w);sz=np.bincount(lab.ravel());kp=sz>400;kp[0]=False;w=ni.binary_fill_holes(kp[lab]) if name!='aswan' else kp[lab]
    lab,n=ni.label(w);
    if n:
        for i in range(1,n+1):
            m=lab==i;q=np.percentile(h[m],20)
            if sz.size and m.sum()>3000:print(name,'water',i,m.sum(),round(q,1),'x',X[m].min(),X[m].max(),'y',Y[m].min(),Y[m].max())
            if name=='luxor':h=np.where(m,np.minimum(h,ni.minimum_filter(h,15)),h)
            else:h=np.where(m,q,h)
    wm=gf(w,.7);hs=gf(h,sm)
    if name=='luxor':
        flat=gf(h,5);r=ss(8,30,ni.maximum_filter(h,25)-ni.minimum_filter(h,25));hs=hs*r+flat*(1-r)
        hs=np.where(gf(w,1.5)>.02,np.minimum(hs,flat),hs)
    if name=='aswan':hs=hs*(1-wm)+h*wm
    if name=='aswan':
        from scipy.interpolate import splprep,splev
        DP=np.array([(9080,14760),(9170,14560),(9335,14200),(9585,14030),(9835,13900),(10175,13810),(10545,13820),(10925,13920),(11255,14050),(11675,14220),(12085,14325),(12505,14440)],float)
        tk,_=splprep(DP.T,s=6*12*6);PX,PY=splev(np.linspace(0,1,160),tk)
        def dist(X,Y):
            D=np.full(X.shape,1e9);ST=np.zeros(X.shape);L=0
            for i in range(159):
                ax,ay=PX[i],PY[i];bx,by=PX[i+1]-ax,PY[i+1]-ay;l=np.hypot(bx,by);t=np.clip(((X-ax)*bx+(Y-ay)*by)/l**2,0,1);ex=X-ax-bx*t;ey=Y-ay-by*t;d=np.hypot(ex,ey);m=d<abs(D);D=np.where(m,np.where(bx*ey-by*ex>0,d,-d),D);ST=np.where(m,L+t*l,ST);L+=l
            return D,ST
        gx,gy=np.meshgrid(8900+10.*np.arange(381),13500+10.*np.arange(151));np.stack(dist(gx,gy)).astype('<f4').tofile('geo/dam.bin')
        D=np.full(X.shape,1e4);ST=np.zeros(X.shape);sl=(slice(2300-1500,2300-1350),slice(890,1270));D[sl],ST[sl]=dist(X[sl],Y[sl])
        prof=np.interp(D,[-75,-24,24,110,118,205,213,300,308,370],[172,196,196,170,170,146,146,122,122,107]);core=ss(720,1000,ST)*(1-ss(2150,2400,ST));crest=np.interp(np.abs(D),[0,24,80],[196,196,170])
        a=core*(D>-75)*(1-ss(340,380,D));hs=hs*(1-a)+np.maximum(prof,108-2)*a;b=ss(480,760,ST)*(1-ss(3350,3600,ST));hs=np.maximum(hs,np.where(b>.02,hs*(1-b)+crest*b,hs));wm=np.where((np.abs(D)<62)|((a>.5)&(D>0)&(D<350)),0,wm);wm=gf(wm,.6)
    if name=='giza':
        for k,rad in(('khufu',210),('khafre',200),('menk',120)):
            r=np.hypot(X-L[k][0],Y-L[k][1]);ring=(r>rad)&(r<rad+60);z=np.median(hs[ring]);t=1-ss(rad*.8,rad+40,r);hs=hs*(1-t)+z*t;print(k,'base',round(float(z),1))
        dx=X-L['sphinx'][0];dy=Y-L['sphinx'][1];t=(1-ss(48,120,np.abs(dy)))*ss(-75,-42,dx)*(1-ss(160,260,dx));zs=20.;hs=hs*(1-t)+zs*t
        print('sphinx dem',h[int(H-L['sphinx'][1]/10),int(L['sphinx'][0]/10)])
        for k in L:
            r=np.hypot(X-L[k][0],Y-L[k][1])<dict(khufu=190,khafre=185,menk=110,sphinx=70)[k]
            med=[np.median(c[(np.hypot(X-L['khafre'][0],Y-L['khafre'][1])<600)&~r]) for c in(R,G,B)]
            t=gf(r,2)
            for c,mm in zip((R,G,B),med):c[:]=c*(1-t)+mm*t
    alb=np.clip(np.stack([R,G,B],-1)*2,0,1)
    hs.astype('<f4').tofile(f'geo/{name}.h');(np.sqrt(alb)*255).astype(np.uint8).tofile(f'geo/{name}.rgb')
    lum=(R+G+B)/3;tx=np.sqrt(np.maximum(gf(lum**2,1.6)-gf(lum,1.6)**2,0));city=ss(.22,.17,gf(lum,1.5))*ss(.26,.16,gf(nv,1.5))*(1-ss(.0,.05,wm));city*=(ss(48,36,hs)*(X>8350) if name=='giza' else (ss(100,88,hs) if name=='luxor' else 0*lum))
    np.stack([wm,city,ss(.12,.3,nv)*(1-wm),np.clip(nv,0,1)],-1).__mul__(255).clip(0,255).astype(np.uint8).tofile(f'geo/{name}.msk')
    print(name,W,H,hs.min(),hs.max())
    np.savez_compressed(f'geo/{name}_v.npz',a=(np.sqrt(alb)*255).astype(np.uint8))
from PIL import Image
g=Image.fromarray(np.load('geo/giza_v.npz')['a']).crop((560,600,960,900)).resize((1000,750))
l=Image.fromarray(np.load('geo/luxor_v.npz')['a']).crop((1000,700,1800,1700)).resize((800,1000))
a=Image.fromarray(np.load('geo/aswan_v.npz')['a']).crop((800,700,1400,1050)).resize((1200,700))
C=Image.new('RGB',(2000,1760));C.paste(g,(0,0));C.paste(l,(1200,0));C.paste(a,(0,1050-290));C.save('z.png')
