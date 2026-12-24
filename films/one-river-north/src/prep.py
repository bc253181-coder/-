import rasterio,numpy as np,mercantile,io,urllib.request,time
from rasterio.windows import from_bounds
from rasterio.enums import Resampling
from rasterio.warp import reproject,transform_bounds,transform
from rasterio.transform import from_origin,from_bounds as tfb
from PIL import Image
from scipy import ndimage as ni
from concurrent.futures import ThreadPoolExecutor
S='https://sentinel-cogs.s3.us-west-2.amazonaws.com/sentinel-s2-l2a-cogs/'
def tile(t):
    for k in range(4):
        try: return t,np.asarray(Image.open(io.BytesIO(urllib.request.urlopen(f'https://s3.amazonaws.com/elevation-tiles-prod/terrarium/{t.z}/{t.x}/{t.y}.png',timeout=20).read())).convert('RGB')).astype(np.float32)
        except Exception as e: time.sleep(1)
    raise e
def dem(b,crs,z,W,H):
    g=transform_bounds(crs,'EPSG:4326',*b);T=list(mercantile.tiles(*g,z))
    x0=min(t.x for t in T);x1=max(t.x for t in T);y0=min(t.y for t in T);y1=max(t.y for t in T)
    M=np.zeros(((y1-y0+1)*256,(x1-x0+1)*256),np.float32)
    with ThreadPoolExecutor(24) as e:
        for t,a in e.map(tile,T): M[(t.y-y0)*256:(t.y-y0+1)*256,(t.x-x0)*256:(t.x-x0+1)*256]=a[...,0]*256+a[...,1]+a[...,2]/256-32768
    ul=mercantile.xy_bounds(x0,y0,z);lr=mercantile.xy_bounds(x1,y1,z)
    o=np.zeros((H,W),np.float32)
    reproject(M,o,src_transform=tfb(ul.left,lr.bottom,lr.right,ul.top,M.shape[1],M.shape[0]),src_crs='EPSG:3857',dst_transform=from_origin(b[0],b[3],(b[2]-b[0])/W,(b[3]-b[1])/H),dst_crs=crs,resampling=Resampling.cubic)
    return o
def go(name,crs,b,scene,z):
    W=int((b[2]-b[0])/10);H=int((b[3]-b[1])/10)
    def band(n):
        with rasterio.open(S+scene+f'/{n}.tif') as s: return s.read(1,window=from_bounds(*b,s.transform),out_shape=(H,W),resampling=Resampling.bilinear).astype(np.float32)
    with ThreadPoolExecutor(6) as e:
        fd=e.submit(dem,b,crs,z,W,H); R,G,B,N,Sw=e.map(band,['B04','B03','B02','B08','B11']); h=fd.result()
    print(name,W,H,'dem',h.min(),h.max(),'refl pct',[np.percentile(x,[1,50,99]).round() for x in(R,G,B,N,Sw)])
    np.savez(f'geo/{name}_raw.npz',h=h,R=R,G=G,B=B,N=N,S=Sw)

t=time.time()
D='sentinel-s2-l2a-cogs/'
J=[('giza','EPSG:32636',(312000,3311000,327000,3325000),'36/R/UU/2022/11/S2B_36RUU_20221119_1_L2A',13),
('luxor','EPSG:32636',(448000,2834000,472000,2858000),'36/R/VP/2022/11/S2B_36RVP_20221106_0_L2A',13),
('aswan','EPSG:32636',(477000,2637000,499000,2660000),'36/Q/VM/2024/12/S2B_36QVM_20241215_0_L2A',13)]
if __name__=='__main__':
    with ThreadPoolExecutor(3) as e: list(e.map(lambda a:go(*a),J))
    print(time.time()-t)
