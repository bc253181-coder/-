# 纯人声音轨：无配乐、无混响，句间完全静音 → voice.wav
import numpy as np,pyloudnorm as pyln
from scipy.io import wavfile
from scipy.signal import butter,sosfilt
from lines import L
SR=48000;o=np.zeros(77*SR);f=lambda x,t,c,n=2:sosfilt(butter(n,c,t,fs=SR,output='sos'),x)
for i,(a,*_) in enumerate(L):
    x=wavfile.read(f'vo/mix_{i}.wav')[1].astype(np.float64);p=int(a*SR);x=f(x,'high',80);x=x+f(x,'band',[2600,5200],1)*.22;x[-480:]*=np.linspace(1,0,480);o[p:p+len(x)]+=x
    print(i,a,'→',round(a+len(x)/SR,2),'距下句',round((L[i+1][0] if i+1<len(L) else 77)-a-len(x)/SR,2))
M=pyln.Meter(SR);k=np.maximum(np.abs(o),1e-9);e=np.exp(np.convolve(np.log(np.maximum(k,1e-4)),np.ones(960)/960,'same'))
o*=np.minimum(1,(np.maximum(e,1e-4)/.03)**-.25)                     # 轻压缩，保证手机上听清
for _ in range(3):
    o*=10**((-16-M.integrated_loudness(o))/20);pk=np.abs(o).max();o=o if pk<.81 else np.sign(o)*np.where(np.abs(o)>.6,.6+.21*np.tanh((np.abs(o)-.6)/.21),np.abs(o))
wavfile.write('voice.wav',SR,np.stack([o,o],1).astype(np.float32));print('I',round(M.integrated_loudness(o),1),'峰值',round(20*np.log10(np.abs(o).max()),1),'静音采样占比',round((o==0).mean(),2))
