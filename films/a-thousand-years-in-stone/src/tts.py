import sys,types,numpy as np,torch,warnings;warnings.filterwarnings('ignore')
torch.set_num_threads(2)
import misaki
for _n in('en',):
    _m=types.ModuleType('misaki.'+_n);_m.MToken=object;_m.G2P=lambda *a,**k:None;sys.modules['misaki.'+_n]=_m;setattr(misaki,_n,_m)
from kokoro import KModel,KPipeline
from scipy.signal import resample_poly,butter,sosfilt
from scipy.io import wavfile
from lines import L
V=sys.argv[1];only=[int(x) for x in sys.argv[2].split(',')] if len(sys.argv)>2 else range(9);sp=float(sys.argv[3]) if len(sys.argv)>3 else .88
m=KModel(repo_id='hexgrad/Kokoro-82M',config='vo/config.json',model='vo/kokoro-v1_0.pth').eval()
p=KPipeline(lang_code='h',repo_id='hexgrad/Kokoro-82M',model=m);v=torch.load(f'vo/{V}.pt',weights_only=True);SR=48000
for i in only:
    rs=list(p(L[i][1],voice=v,speed=sp));x=np.concatenate([r.audio.numpy() for r in rs])
    k=np.where(np.abs(x)>.01)[0];x=x[max(0,k[0]-500):k[-1]+2400];x=resample_poly(x,2,1);x=sosfilt(butter(2,75,'hp',fs=SR,output='sos'),x)
    n=480;x[:n]*=np.linspace(0,1,n);x[-2400:]*=np.linspace(1,0,2400);x*=.1/np.sqrt(np.mean(x[np.abs(x)>.02]**2))
    wavfile.write(f'vo/{V}_{i}.wav',SR,x.astype(np.float32));print(V,i,round(len(x)/SR,2),rs[0].phonemes[:60],flush=True)
