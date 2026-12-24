import sys,types,numpy as np,torch,warnings;warnings.filterwarnings('ignore')
torch.set_num_threads(2)
import misaki
_m=types.ModuleType('misaki.en');_m.MToken=object;_m.G2P=lambda *a,**k:None;sys.modules['misaki.en']=_m;misaki.en=_m
from kokoro import KModel
from scipy.signal import resample_poly,butter,sosfilt
from scipy.io import wavfile
from lines import L
SR=48000;m=KModel(repo_id='hexgrad/Kokoro-82M',config='../in/vo/config.json',model='../in/vo/kokoro-v1_0.pth').eval()
for V in sys.argv[1].split(','):
    v=torch.load(f'vo/{V}.pt',weights_only=True)
    for i in ([int(x) for x in sys.argv[2].split(',')] if len(sys.argv)>2 else range(len(L))):
        t,s,p,sp=L[i]
        with torch.no_grad():x=m(p,v[len(p)-1],sp).numpy()
        k=np.where(np.abs(x)>.01)[0];x=x[max(0,k[0]-500):k[-1]+2400];x=resample_poly(x,2,1);x=sosfilt(butter(2,70,'hp',fs=SR,output='sos'),x)
        n=480;x[:n]*=np.linspace(0,1,n);x[-2400:]*=np.linspace(1,0,2400);x*=.1/np.sqrt(np.mean(x[np.abs(x)>.02]**2))
        wavfile.write(f'vo/{V}_{i}.wav',SR,x.astype(np.float32));print(V,i,round(len(x)/SR,2),flush=True)
