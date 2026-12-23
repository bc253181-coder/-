import wave,numpy as np
from scipy.signal import resample_poly,butter,sosfilt
from piper import PiperVoice,SynthesisConfig
from vo import L
m=PiperVoice.load('vo/kareem_medium.onnx');SR=48000;T=np.zeros(77*SR)
for i,(t,a) in enumerate(L):
    f=f'vo/n{i}.wav'
    with wave.open(f,'wb') as w: m.synthesize_wav(a,w,syn_config=SynthesisConfig(length_scale={0:1.0,2:.96,4:1.0}.get(i,1.06),noise_scale=.5,noise_w_scale=.4))
    with wave.open(f) as w: r=w.getframerate();x=np.frombuffer(w.readframes(w.getnframes()),np.int16)/32768
    k=np.where(np.abs(x)>.012)[0];x=x[max(0,k[0]-600):k[-1]+2600];x=resample_poly(x,320,147) if r==22050 else x
    x=sosfilt(butter(2,75,'hp',fs=SR,output='sos'),x);n=480;x[:n]*=np.linspace(0,1,n);x[-2400:]*=np.linspace(1,0,2400)
    x*=.1/np.sqrt(np.mean(x[np.abs(x)>.02]**2));p=int(t*SR);T[p:p+len(x)]+=x
    print(i,t,'len',round(len(x)/SR,2),'gap',round((L[i+1][0] if i<8 else 76)-t-len(x)/SR,2))
from scipy.io import wavfile
wavfile.write('voice_raw.wav',SR,np.stack([T,T],1).astype(np.float32))
