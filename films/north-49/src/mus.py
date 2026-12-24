import numpy as np
from scipy.signal import lfilter,butter,sosfilt,fftconvolve
from scipy.io import wavfile
SR=48000;T=78;N=SR*T;rng=np.random.default_rng(49)
B=.8;BAR=3.2
nt=dict(C=0,D=2,E=4,F=5,G=7,A=9,B=11)
def f(n):
    o=int(n[-1]);s=nt[n[0]]+('#' in n);return 440*2**((s+12*(o+1)-69)/12)
def bp(x,lo,hi,o=2): return sosfilt(butter(o,[lo,hi],'band',fs=SR,output='sos'),x)
def lp(x,c,o=2): return sosfilt(butter(o,c,'low',fs=SR,output='sos'),x)
def hp(x,c,o=2): return sosfilt(butter(o,c,'high',fs=SR,output='sos'),x)
dry=np.zeros((N,2));wet=np.zeros((N,2))
def put(x,t,g,pan=0,w=.4):
    i=int(t*SR);x=x[:max(0,N-i)];l,r=np.cos((pan+1)*np.pi/4),np.sin((pan+1)*np.pi/4)
    s=np.stack([x*l,x*r],1)*g;dry[i:i+len(x)]+=s*(1-w*.5);wet[i:i+len(x)]+=s*w
def pluck(fr,d,br=.5):
    n=int(d*SR);P=SR/fr;k=int(P-.5);fra=P-.5-k;e=rng.uniform(-1,1,k);e=lfilter([br,1-br],[1],e)
    pos=max(1,int(k*.18));e=e-np.roll(e,pos)*.8;x=np.zeros(n);x[:k]=e;g=.5**(1/(fr*(.9+90/fr)))
    a=np.zeros(k+3);a[0]=1;c=.5*g;a[k]-=c*(1-fra);a[k+1]-=c*(1-fra)+c*fra;a[k+2]-=c*fra
    y=lfilter([1],a,x)
    y=y+.55*bp(y,180,420,1)+.35*bp(y,700,1300,1);t=np.arange(n)/SR
    y+=bp(rng.normal(size=n),900,3500)*np.exp(-t*140)*.25
    return y*np.exp(-t*.9)*np.minimum(1,(n-np.arange(n))/(SR*.05))*.5
def dombra(note,t,d,g=1,trem=False,drone='B2'):
    put(pluck(f(note),d+1.4,.55),t,.42*g,-.22,.45)
    put(pluck(f(drone),d+1.2,.4),t+.012,.17*g,-.1,.4)
    if trem:
        for i in range(1,int(d/(B/4))): put(pluck(f(note),.7,.6),t+i*B/4,.17*g*(1.0+.25*(i%2==0)),-.22,.4)
def bow(seq,g=1,pan=.2,octv=1,w=.55):  # 连续弓奏 [(t,d,note)]
    t0=seq[0][0];t1=max(a+b for a,b,_ in seq)+.5;n=int((t1-t0)*SR);t=np.arange(n)/SR+t0
    lf=np.zeros(n);am=np.zeros(n)
    for a,d,nn in seq:
        i=int((a-t0)*SR);j=int((a+d-t0)*SR);lf[i:]=np.log2(f(nn)*octv);u=(np.arange(j-i))/SR
        env=np.minimum(1,u/.10)**.8*(.72+.28*np.sin(np.pi*np.clip(u/d,0,1)));am[i:j]=env
        q=int(.10*SR);am[j:j+q]=env[-1]*np.linspace(1,.25,q)[:max(0,min(q,n-j))]
    k=int(.055*SR);ker=np.hanning(k);ker/=ker.sum();lf=np.convolve(np.pad(lf,(k,k),'edge'),ker,'same')[k:-k];am=lp(am,14,1)
    vib=np.zeros(n)
    for a,d,_ in seq:
        i=int((a-t0)*SR);j=min(n,int((a+d-t0)*SR));u=np.arange(j-i)/SR;vib[i:j]=np.clip((u-.22)/.5,0,1)
    fr=2**(lf+vib*.0125*np.sin(2*np.pi*(5.4*t+.25*np.sin(2*np.pi*.7*t))))*(1+.0012*lp(rng.normal(size=n),6,1)*40)
    ph=np.cumsum(fr)/SR;y=np.zeros(n)
    for h in range(1,26): y+=np.sin(2*np.pi*h*ph+h*h*.7)/h**1.05*(1 if h%2 else .82)*(fr*h<15000)
    y=y*.35+bp(y,260,520,1)*.55+bp(y,850,1500,1)*.6+bp(y,2300,3300,1)*.28
    y+=bp(rng.normal(size=n),1500,6000)*.05*(.5+.5*np.sin(2*np.pi*ph))
    y=lp(y,5200)*am;put(y,t0,.17*g,pan,w)
def pad(notes,t,d,g=1,cut=1100,a=1.4):
    n=int((d+2.2)*SR);tt=np.arange(n)/SR;e=np.minimum(1,tt/a)*np.clip((d+2.2-tt)/2.2,0,1);e=np.sin(e*np.pi/2)**2
    for nn in notes:
        for pan in(-.75,-.25,.3,.8):
            fr=f(nn)*2**(rng.normal()*5/1200);p=(np.cumsum(fr*(1+.0022*np.sin(2*np.pi*(4.6+rng.random())*tt+rng.random()*6)))/SR+rng.random())
            y=np.zeros(n)
            for h in range(1,13):
                if fr*h<9000:y+=np.sin(2*np.pi*h*p)/h*np.exp(-(fr*h/cut)**1.0*.6)
            put(y*e,t,.029*g,pan,.75)
def drum(t,g=1,f0=58,pan=0):
    n=int(1.2*SR);tt=np.arange(n)/SR;y=np.sin(2*np.pi*(f0*tt+22*(1-np.exp(-tt*28))/28))*np.exp(-tt*4.2)+lp(rng.normal(size=n),500)*np.exp(-tt*45)*1.3;put(y,t,.5*g,pan,.35)
def hoof(t,g,pan):
    n=int(.13*SR);tt=np.arange(n)/SR;y=np.sin(2*np.pi*(95+rng.random()*50)*tt)*np.exp(-tt*48)+bp(rng.normal(size=n),250,1300)*np.exp(-tt*85)*.8;put(y,t,g,pan,.25)
A_=[[(0,1.5,'F#4'),(1.5,.5,'A4'),(2,2,'B4')],[(0,1,'A4'),(1,.5,'F#4'),(1.5,.5,'E4'),(2,2,'D4')],[(0,1.5,'E4'),(1.5,.5,'F#4'),(2,1,'A4'),(3,1,'F#4')],[(0,1,'E4'),(1,.5,'D4'),(1.5,.5,'E4'),(2,2,'B3')]]
B_=[[(0,1.5,'B4'),(1.5,.5,'D5'),(2,2,'E5')],[(0,1,'D5'),(1,.5,'B4'),(1.5,.5,'A4'),(2,2,'F#4')],[(0,1,'A4'),(1,1,'B4'),(2,1.5,'D5'),(3.5,.5,'E5')],[(0,1,'F#5'),(1,.5,'E5'),(1.5,.5,'D5'),(2,2,'B4')]]
ch={'Bm':['B2','F#3','B3','D4'],'G':['G2','D3','B3','D4'],'D':['D2','A2','D4','F#4'],'A':['A2','E3','A3','C#4'],'Em':['E2','B2','G3','E4'],'Dh':['D2','A2','D3','A3','F#4']}
prog={0:'Bm',1:'Bm',2:'G',3:'Bm',4:'D',5:'G',6:'A',7:'Em',8:'D',9:'G',10:'A',11:'G',12:'A',13:'D',14:'G',15:'Em',16:'A',17:'G',18:'Bm',19:'D',20:'A',21:'G',22:'Dh'}
lev=[.6,.7,.8,.7,.75,.8,.9,.95,1,1,1.1,1.25,1.5,1.15,1.1,1.1,1.2,1.3,1.35,1.35,1.3,.85,.95]
for b,c in prog.items(): pad(ch[c],b*BAR-.15*(b>0),BAR if b<22 else 3.2,lev[b],900 if b<7 or b>20 else 1700,1.0 if b else 2.5)
for t,n in((3.2,'B3'),(4.8,'F#4'),(6.4,'D4'),(7.6,'E4'),(8.0,'F#4')): dombra(n,t,1.2,.55)
for i in range(4):
    for a,d,n in A_[i]: dombra(n,(3+i)*BAR+a*B,d*B,.95,d>=2,'B2' if i!=2 else 'G2')
for i in range(4):
    for a,d,n in B_[i]: dombra(n,(7+i)*BAR+a*B,d*B,1.05,d>=1.5,'E3' if i==0 else 'D3')
    for q in range(8): 
        if i>0: put(pluck(f([ 'B3','D4','A3','E4'][i] if q%2 else ['E3','A3','G3','A3'][i]),1.0,.35),(7+i)*BAR+q*B/2,.12,.25,.5)
bow([(7*BAR+i*BAR,BAR-.05,n) for i,n in enumerate(['G3','F#3','B3','C#4'])],.45,.35)
# 云中过渡：长音上行
bow([(11*BAR,1.6,'D4'),(11*BAR+1.6,1.6,'E4'),(12*BAR,1.6,'F#4'),(12*BAR+1.6,1.55,'A4')],.75,.1)
for i in range(16): dombra(['D4','G4','B4','D5'][i%4] if i<8 else ['E4','A4','C#5','E5'][i%4],11*BAR+i*B/2,.4,.28+.02*i,False,'A2')
for i,g in enumerate((.3,.4,.5,.7)): drum(12*BAR+i*B,g)
drum(13*BAR,1.0,50)
bow([(13*BAR+i*BAR+a*B,d*B,n) for i in range(4) for a,d,n in A_[i]],1.15,.12)
for i in range(4):
    drum((13+i)*BAR,.55,52);drum((13+i)*BAR+2.5*B,.3,64)
    c=[['D3','A3','D4','F#4'],['G2','D3','B3','D4'],['E3','B3','E4','G4'],['A2','E3','A3','C#4']][i]
    for q in range(8): put(pluck(f(c[[0,1,2,3,2,1,2,3][q]]),1.4,.35),(13+i)*BAR+q*B/2,.17,-.4,.5)
bow([(17*BAR+i*BAR+a*B,d*B,n) for i in range(4) for a,d,n in B_[i]],1.3,.15)
bow([(17*BAR+i*BAR+a*B,d*B,n) for i in range(4) for a,d,n in B_[i]],.55,-.3,.5)
for i in range(4):
    for a,d,n in B_[i]: dombra(n,(17+i)*BAR+a*B,d*B,.75,d>=1,'B2')
# 奔马节奏
t=17.6*BAR
while t<20.75*BAR:
    e=min(1,(t-17.6*BAR)/2.0)*min(1,(20.8*BAR-t)/1.5)
    drum(t,.55*e,56);drum(t+B/2,.28*e,72,.2);drum(t+.75*B,.33*e,66,-.2);t+=B
for h in range(14):
    p=rng.random()*.48;per=.485+rng.normal()*.008;pan=rng.uniform(-.9,.9);t=56.6+p
    while t<67:
        e=min(1,max(0,(t-56.6)/2.2))*min(1,max(0,(67-t)/2.0))
        for o in(0,.09,.17,.26): hoof(t+o*per/.485+rng.normal()*.006,.085*e,np.clip(pan+(t-61)*.05,-1,1))
        t+=per
# 尾声
bow([(21*BAR,1.5*B,'E4'),(21*BAR+1.5*B,.5*B,'F#4'),(21*BAR+2*B,1*B,'A4'),(21*BAR+3*B,1*B,'F#4'),(22*BAR,1*B,'E4'),(22*BAR+B,3.6*B,'D4')],.95,.1)
for t,n in((21*BAR+.5*B,'B3'),(21*BAR+2.5*B,'D4'),(22*BAR+B,'F#4'),(22*BAR+2*B,'A4'),(22*BAR+3*B,'D5')): dombra(n,t,1.6,.6,False,'D3')
# 风 / 鸟 / 虫鸣
tt=np.arange(N)/SR
def env(p): x,y=zip(*p);return np.interp(tt,x,y)
for c,pn in((0,-1),(1,1)):
    w=rng.normal(size=N);g=1+.55*np.interp(tt,np.arange(0,T+2,1.3),rng.normal(size=len(np.arange(0,T+2,1.3)))).clip(-1.5,1.5)
    hi=bp(w,350,900)*env([(0,.0),(2,.05),(9,.05),(17,.028),(30,.012),(34,.05),(39,.085),(42,.022),(50,.02),(58,.015),(78,.006)])
    lo=lp(w,220)*env([(0,.0),(3,.10),(17,.06),(34,.10),(40,.13),(44,.04),(78,.02)])
    gr=bp(rng.normal(size=N),2500,7000)*env([(0,0),(49,0),(51,.018),(57,.018),(66,.004),(78,.003)])
    dry[:,c]+=(hi+lo+gr)*g*.8
for t in np.arange(66,77,.31):
    n=int(.16*SR);u=np.arange(n)/SR;y=np.sin(2*np.pi*4300*u)*(np.sin(2*np.pi*31*u)>0)*np.exp(-((u-.08)/.05)**2);put(lp(y,7000),t+rng.normal()*.02,.010,.7,.5)
for t,p in((50.8,-.5),(52.1,.4),(53.7,-.2),(55.4,.6)):
    for k in range(9): 
        n=int(.055*SR);u=np.arange(n)/SR;y=np.sin(2*np.pi*(3300+500*np.sin(k*1.7))*u+6*np.sin(2*np.pi*30*u))*np.hanning(n);put(y,t+k*.068,.016,p,.5)
L=int(3.6*SR);u=np.arange(L)/SR;ir=np.stack([lp(rng.normal(size=L),6500,1)*np.exp(-u*1.9)*np.minimum(1,u/.018) for _ in range(2)],1);ir=hp(ir.T,170).T;ir/=np.sqrt((ir**2).sum(0))
rv=np.stack([fftconvolve(wet[:,c],ir[:,c])[:N] for c in(0,1)],1)
m=dry+rv*.62;m=hp(m.T,28).T;m/=np.percentile(np.abs(m),99.9);m=np.tanh(m*.62)
m*=np.interp(tt,[0,.8,74.8,77],[0,1,1,0])[:,None];m=m/np.abs(m).max()*.89
wavfile.write('music.wav',SR,(m[:77*SR]*32767).astype(np.int16))
for a in range(0,77,7): print(a,round(20*np.log10(np.sqrt((m[a*SR:(a+7)*SR]**2).mean())+1e-9),1),end=' | ')
