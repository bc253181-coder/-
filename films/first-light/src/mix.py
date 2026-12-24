# 混音：厅堂混响、音效、旁白闪避 → score.wav（纯配乐）、mix.wav（旁白+配乐）、voice.wav（纯旁白）
import numpy as np,warnings;warnings.filterwarnings('ignore')
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,fftconvolve,lfilter
import pyloudnorm as pyln
from lines import L
SR=48000;N=77*SR;BT=17/24;rng=np.random.default_rng(8)
f=lambda x,t,c,o=2:sosfilt(butter(o,c,t,fs=SR,output='sos'),x,axis=0)
def rd(p):
    x=wavfile.read(p)[1].astype(np.float64);x=np.stack([x,x],1) if x.ndim==1 else x;o=np.zeros((N,2));n=min(N,len(x));o[:n]=x[:n];return o
def ir(T,lo,hi,pre):
    n=int(T*1.6*SR);t=np.arange(n)/SR;o=np.zeros((n+int(pre*SR),2))
    for c in range(2):
        w=rng.normal(size=n);b=0
        for a,z,k in((lo,500,1.15),(500,2500,1.),(2500,hi,.55)):b=b+f(w,'band',[a,z])*10**(-3*t/(T*k))
        b*=np.minimum(1,t/.012);o[int(pre*SR):,c]=b
        for d,g in zip(rng.uniform(.011,.075,9),rng.uniform(.3,.8,9)):o[int((pre+d)*SR),c]+=g*np.abs(b).max()*3*rng.choice([-1,1])
    return o/np.sqrt((o**2).sum(0))
hall=ir(2.9,120,8500,.024);wet=lambda x:np.stack([fftconvolve(x[:,c],hall[:,c])[:N] for c in range(2)],1)
st={k:rd(f'st/{k}.wav') for k in('pad','mel','ost','col','per')}
st['pad']=f(st['pad'],'high',32)*1.5;st['mel']=f(st['mel'],'high',45)*1.05;st['ost']=f(st['ost'],'high',38)*2.3;st['col']=f(st['col'],'high',130)*1.55;st['per']=f(st['per'],'high',28)*1.0
send=dict(pad=.45,mel=.5,ost=.28,col=.42,per=.34)
dry=sum(st.values());rev=wet(sum(st[k]*g for k,g in send.items()))
fx=np.zeros((N,2))
def put(x,t,g=1,pan=0):
    i=int(t*SR);x=x if x.ndim==2 else np.stack([x*np.cos((pan+1)*np.pi/4),x*np.sin((pan+1)*np.pi/4)],1)*1.2
    if i<0:x=x[-i:];i=0
    x=x[:N-i];fx[i:i+len(x)]+=x*g
def boom(t,g,f0=62,f1=34,T=1.6):
    n=int(T*2.2*SR);u=np.arange(n)/SR;p=2*np.pi*(f1*u+(f0-f1)*(1-np.exp(-u*14))/14);put(np.tanh(np.sin(p)*np.exp(-u*3/T)*1.6)+f(rng.normal(size=n),'low',900)*np.exp(-u*40)*.5,t,g)
def riser(t1,d,g,lo=300,hi=6500):
    n=int(d*SR);u=np.arange(n)/n;o=np.zeros((n,2))
    for c in range(2):
        w=rng.normal(size=n);acc=np.zeros(n)
        for k in range(8):
            a=lo*(hi/lo)**(k/8);acc+=f(w,'band',[a,a*1.5],1)*np.exp(-((u*8-k-.5)/1.3)**2)
        o[:,c]=acc*u**2.2
    o[-240:]*=np.linspace(1,0,240)[:,None];put(o,t1-d,g)
def whoosh(t,g,pan):
    n=int(.34*SR);u=np.arange(n)/n;put(f(rng.normal(size=n),'band',[500,4200],1)*np.sin(np.pi*u)**2,t-.2,g,pan)
bar=lambda b,k=0:(b*4+k)*BT
for b,g in((6,.34),(9,.34),(12,.34),(15,.38),(22,.36)):boom(bar(b),g)
for i in range(4):boom(bar(18,i),.24,T=.6);boom(bar(22,i),.26+.03*i,T=.8);whoosh(bar(18,i),.10,(-1)**i*.5);whoosh(bar(22,i),.12,-.75+.5*i)
for i in range(1,8):whoosh(bar(19,i/2),.07,(-1)**i*.6)
for b,d,g in((6,2.2,.10),(9,1.3,.09),(12,1.3,.09),(15,1.3,.10),(18,1.8,.12),(22,1.4,.09),(24,2.6,.17)):riser(bar(b),d,g)
boom(bar(20),.5,54,27,3.2);boom(bar(24),.62,66,30,3.6)
n=int(6*SR);u=np.arange(n)/SR                                   # 片名：微光
for k,(fr,d) in enumerate(((1174.7,0),(1760,.05),(2349.3,.1),(2960,.16),(3520,.24))):put(np.sin(2*np.pi*fr*u+np.sin(2*np.pi*4.3*u+k)*.4)*np.exp(-u*1.1)*np.minimum(1,u/.5),bar(24)+d,.011,(-1)**k*.6)
mus=dry+rev*1.0+fx+wet(fx)*.16
# 快剪结束后骤停：第 20 小节起压掉余响
t=np.arange(N)/SR;q=bar(20);env=np.ones(N);env[int((q-.02)*SR):int(q*SR)]*=1
mus=f(mus,'high',26)
mus[:]=mus*(1+.0*env[:,None])
def shelf(x):return x+f(x,'high',4800,1)*.42-f(x,'low',46,1)*.38-f(x,'band',[220,420],1)*.18
mus=shelf(mus)
def comp(x,th,ra,at,re,mk):
    e=np.abs(x).max(1);d=48;e=e[:len(e)//d*d].reshape(-1,d).max(1);a,r=np.exp(-d/(at*SR)),np.exp(-d/(re*SR));o=np.empty_like(e);s=0
    for i,v in enumerate(e):s=(a if v>s else r)*s+(1-(a if v>s else r))*v;o[i]=s
    g=np.minimum(1,(np.maximum(o,1e-9)/th)**(1/ra-1));return x*np.interp(np.arange(len(x)),np.arange(len(g))*d,g)[:,None]*mk
mus=comp(mus/np.abs(mus).max()*1.6,.42,2.4,.012,.22,1)
au=[(0,4.2),(1.5,3.2),(2,2.0),(5.7,1.25),(6,.80),(8.9,.82),(9,.88),(11.9,.9),(12,.92),(14.9,.96),(15,1.0),(17.5,1.05),(18,1.32),(19.95,1.5),(20,1.0),(21.8,1.0),(22,1.05),(23,1.15),(23.95,1.3),(24,1.5),(27.2,1.6)];mus*=np.interp(t/(4*BT),*zip(*au))[:,None]
fade=np.clip((77-.15-t)/2.6,0,1)**1.4*np.minimum(1,t/1.2);mus*=fade[:,None]
vo=np.zeros((N,2));act=np.zeros(N)
for i,(a,*_) in enumerate(L):
    x=wavfile.read(f'vo/mix_{i}.wav')[1].astype(np.float64);p=int(a*SR);vo[p:p+len(x)]+=x[:,None];act[p:p+len(x)]=1
vo=f(vo,'high',85);vo=vo+f(vo,'band',[2600,5200],1)*.28-f(vo,'band',[230,380],1)*.12;vo=comp(vo,.10,2.6,.006,.14,1);vr=np.stack([fftconvolve(vo[:,c],hall[:,c])[:N] for c in range(2)],1)
k=int(.30*SR);act=np.convolve(np.pad(act,(k,k)),np.hanning(k)/np.hanning(k).sum(),'same')[k:-k];act=np.clip(np.maximum(act,np.roll(act,-int(.12*SR)))*1.15,0,1)
M=pyln.Meter(SR)
vo_=vo+vr*.055;vo_*=10**((-16.6-M.integrated_loudness(vo_))/20)
mus*=10**((-17.2-M.integrated_loudness(mus))/20)
duck=1-act*(1-10**(-7.5/20));body=f(mus,'band',[350,3800],1);mixd=mus*duck[:,None]-body*(act*.16)[:,None]+vo_
def lim(x,c=10**(-1.8/20)):
    from scipy.ndimage import minimum_filter1d,uniform_filter1d
    pk=np.abs(x).max(1);g=np.minimum(1,c/np.maximum(pk,1e-9));w=int(.006*SR);g=uniform_filter1d(minimum_filter1d(g,2*w+1),w);return x*g[:,None],20*np.log10(g.min())
for n,x,T in(('mix',mixd,-15.5),('score',mus,-16.),('voice',vo_,-16.)):
    for _ in range(3):x=x*10**((T-M.integrated_loudness(x))/20);x,gr=lim(x)
    wavfile.write(f'{n}.wav',SR,x.astype(np.float32));print(n,'I',round(M.integrated_loudness(x),1),'pk',round(20*np.log10(np.abs(x).max()),2),'limiter',round(gr,1))
wavfile.write('duck.wav',SR,(mus*duck[:,None]-body*(act*.16)[:,None]).astype(np.float32));wavfile.write('von.wav',SR,vo_.astype(np.float32))
