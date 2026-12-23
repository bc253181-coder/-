import numpy as np;from scipy.io import wavfile;from lines import L
SR=48000;T=np.zeros(77*SR)
for i,(t,a) in enumerate(L):
    x=wavfile.read(f'vo/hm_omega_{i}.wav')[1];p=int(t*SR);T[p:p+len(x)]+=x;print(i,t,round(t+len(x)/SR,2),'gap',round((L[i+1][0] if i<8 else 77)-t-len(x)/SR,2))
wavfile.write('voice_raw.wav',SR,np.stack([T,T],1).astype(np.float32))
