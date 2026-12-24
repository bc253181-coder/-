import sys,numpy as np,torch,warnings;warnings.filterwarnings('ignore')
torch.set_num_threads(2)
import types,misaki
for _n in('en','espeak'):
    _m=types.ModuleType('misaki.'+_n);_m.MToken=object;_m.G2P=lambda *a,**k:None;_m.EspeakFallback=lambda *a,**k:None;_m.EspeakG2P=object;sys.modules['misaki.'+_n]=_m;setattr(misaki,_n,_m)
from kokoro import KModel,KPipeline
from scipy.signal import resample_poly,butter,sosfilt
from scipy.io import wavfile
from lines import L
V=sys.argv[1];only=[int(x) for x in sys.argv[2].split(',')] if len(sys.argv)>2 else range(9)
m=KModel(repo_id='hexgrad/Kokoro-82M-v1.1-zh',config='vo/config.json',model='vo/kokoro-v1_1-zh.pth').eval()
p=KPipeline(lang_code='z',repo_id='hexgrad/Kokoro-82M-v1.1-zh',model=m)
v=torch.load(f'vo/{V}.pt',weights_only=True)
SR=48000
for i in only:
    x=np.concatenate([r.audio.numpy() for r in p(L[i][1].replace('慢慢转','慢慢赚'),voice=v,speed=.85)])
    k=np.where(np.abs(x)>.01)[0];x=x[max(0,k[0]-500):k[-1]+2400];x=resample_poly(x,2,1);x=sosfilt(butter(2,75,'hp',fs=SR,output='sos'),x)
    n=480;x[:n]*=np.linspace(0,1,n);x[-2400:]*=np.linspace(1,0,2400);x*=.1/np.sqrt(np.mean(x[np.abs(x)>.02]**2))
    wavfile.write(f'vo/{V}_{i}.wav',SR,x.astype(np.float32));print(V,i,round(len(x)/SR,2),flush=True)
