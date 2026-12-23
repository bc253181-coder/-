import numpy as np
from scipy import ndimage as ni
from PIL import Image
from concurrent.futures import ThreadPoolExecutor
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
gf=lambda a,s:ni.gaussian_filter(a,s).astype(np.float32)
def run(name,az,el,smooth):
    d=np.load(f'geo/{name}_raw.npz');h=d['h'];R,G,B,N,S=[d[k]/1e4 for k in'RGBNS']
    nd=(G-N)/(G+N+1e-4);hs=gf(h,1.5);gy,gx=np.gradient(hs,10);gy=-gy
    sl=np.hypot(gx,gy)
    if name=='altai':
        w=(nd>0.12)&(sl<0.12)&(S<0.08); w=ni.binary_opening(w,iterations=1)
        lab,n=ni.label(w);sz=np.bincount(lab.ravel());keep=sz>60;keep[0]=False;w=keep[lab];w=ni.binary_fill_holes(w)
        # 每个湖面压平
        lab,n=ni.label(w)
        med=ni.median(h,lab,np.arange(n+1));fl=med[lab].astype(np.float32);h=np.where(w,fl,h)
        wm=gf(w.astype(np.float32),0.7)
        h=gf(h,0.8)*(1-wm)+h*wm
    else:
        nn=gf(N,0.3);bg=gf(N,12);wm=ss(0.12,0.34,1-nn/bg)*(nd>-0.62); wm=wm.astype(np.float32)
        lab,n=ni.label(wm>0.3,structure=np.ones((3,3)));sz=np.bincount(lab.ravel());keep=sz>150;keep[0]=False;wm*=ni.binary_dilation(keep[lab],iterations=1)
        wm=gf(wm,0.5);h=gf(h,smooth)
    sn=ss(0.25,0.5,(G-S)/(G+S+1e-3))*ss(0.12,0.3,G)*(1-wm) if name=='altai' else np.zeros_like(h)
    nv=(N-R)/(N+R+1e-4)
    fo=ss(0.38,0.55,nv)*ss(2450,2250,h) *ss(0.33,0.24,N)*(1-wm) if name=='altai' else ss(0.55,0.75,nv)*(1-wm)
    fo=gf(fo.astype(np.float32),1)
    a,e=np.radians(az),np.radians(el);l=(np.sin(a)*np.cos(e),np.cos(a)*np.cos(e),np.sin(e))
    c=(-gx*l[0]-gy*l[1]+l[2])/np.sqrt(1+gx*gx+gy*gy)/l[2]
    k=1/np.clip(0.3+0.7*c,0.45,1.5)
    if name!='altai':k=1/np.clip(0.3+0.7*c,0.8,1.2)
    k=k*(1-wm)+wm
    alb=np.clip(np.stack([R*k,G*k,B*k],-1)*2,0,1)  # 0..0.5 存
    alb[sn>0.5]=np.clip(alb[sn>0.5],0,1)
    H,W=h.shape;h.astype('<f4').tofile(f'geo/{name}.h');(np.sqrt(alb)*255).astype(np.uint8).tofile(f'geo/{name}.rgb')
    np.stack([wm,sn,fo,np.clip(nv,0,1)],-1).__mul__(255).clip(0,255).astype(np.uint8).tofile(f'geo/{name}.msk')
    s=(slice(None,None,4),)*2 if name=='altai' else (slice(None),)*2
    v=np.stack([sn,fo,wm],-1)[s];v2=np.sqrt(alb)[s];Image.fromarray((np.hstack([v2,v])*255).clip(0,255).astype(np.uint8)).save(f'{name}_m.png')
    i=np.unravel_index(h.argmax(),h.shape);print(name,W,H,'max',h.max(),'at',i[1]*10,(H-i[0])*10,'water',wm.mean())
with ThreadPoolExecutor(2) as e: list(e.map(lambda a:run(*a),[('altai',168,39,0.8),('hulun',150,60,4)]))
