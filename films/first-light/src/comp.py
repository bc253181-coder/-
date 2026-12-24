# 现成素材合成片头：python3 comp.py out.mkv f0 f1 ；或 python3 comp.py sheet.png f,f,f...
import numpy as np,cv2,subprocess,sys
cv2.setNumThreads(1)
W,H,Y0=1920,804,138;BAR=68;TOT=1848
bar=lambda b,k=0:int(round(b*BAR+k*17))
C=(.5,.5,1.0)
# 素材, 入点帧, 速度, 起, 止, 起始(中心x,中心y,放大), 结束；重叠处叠化；第 8 项 1=切点推镜
S=[('eg/s9',0,1,0,bar(2)+16,C,(.5,.5,1.07),0),
('eg/s4',24,1,bar(2)-12,bar(3)+9,C,(.5,.5,1.03),0),
('bb/s1',60,1,bar(3)-9,bar(4)+9,C,(.5,.5,1.03),0),
('in/s1',60,1,bar(4)-9,bar(5)+9,C,(.5,.5,1.03),0),
('cn/s1',60,1,bar(5)-9,bar(6),(.49,.53,1.08),(.49,.53,1.14),0),
('eg/s2',44,2,bar(6),bar(7),C,C,2),('eg/s8',100,1,bar(7),bar(8),C,(.5,.5,1.05),0),('eg/s7',30,2,bar(8),bar(9),C,(.49,.48,1.07),0),
('bb/s3',4,2,bar(9),bar(10,2),C,C,2),('bb/s7',36,2,bar(10,2),bar(12),C,C,0),
('in/s3',6,2,bar(12),bar(13,2),C,C,2),('in/s4',60,1,bar(13,2),bar(15),C,(.5,.5,1.06),0),
('cn/s5',30,2,bar(15),bar(16,2),C,C,2),('cn/s4',90,1,bar(16,2),bar(17,1),C,(.5,.5,1.05),0),('cn/s2',60,2,bar(17,1),bar(18),(.5,.46,1.1),(.5,.42,1.2),0)]
M4=[('eg/s7',120,(.475,.46,1.5)),('bb/s8',120,(.468,.47,1.07)),('in/s2',120,(.468,.47,1.07)),('cn/s4',150,(.5,.5,1.02))]
M8=[('eg/s5',100,(.485,.5,1.06)),('bb/s4',36,(.5,.47,1.1)),('in/s6',90,(.477,.47,1.1)),('cn/s3',150,(.64,.55,1.4)),
('eg/s2',165,(.66,.34,1.5)),('bb/s3',4,(.45,.45,1.12)),('in/s3',6,(.42,.55,1.2)),('cn/s2',150,(.5,.36,1.4))]
for i,(k,a,z) in enumerate(M4):S.append((k,a,1,bar(18,i),bar(18,i+1),z,(z[0],z[1],z[2]*1.03),1))
for i,(k,a,z) in enumerate(M8):S.append((k,a,2,bar(19)+int(i*8.5+.5),bar(19)+int((i+1)*8.5+.5),z,(z[0],z[1],z[2]*1.03),1))
S+=[('bb/s9',102,1,bar(20),bar(20)+82,C,C,0),('bb/s10',0,1,bar(20)+42,bar(20)+92,C,C,0),   # 同一机位：夜塔 → 今天的水塘
('in/s9',90,1,bar(20)+78,bar(20)+118,(.5,.5,1.02),(.5,.5,1.05),0),('cn/s3',120,1,bar(20)+106,bar(22),(.52,.5,1.03),(.52,.5,1.06),0)]
ST=[('eg/s7',96,(.475,.491,1.1)),('bb/s5',110,(.893,.578,1.2)),('in/s1',90,(.632,.471,1.1)),('cn/s2',120,(.5,.481,1.1))]   # 四联屏：基线都落在画面 .60 处
HZ=.60;T0=bar(24)
LIN=(np.linspace(0,1,256)**2.2).astype(np.float32)
def enc(x):return np.clip(x,0,None)**(1/2.2)
class Rd:
    def __init__(s,k,a):
        d,n=k.split('/');s.p=subprocess.Popen(['ffmpeg','-v','error','-threads','1','-ss',f'{a/24+.002:.4f}' if a else '0','-i',f'../{d}/v/{n}.mkv','-vf','scale=in_color_matrix=bt601:in_range=tv:out_range=pc,format=rgb24','-f','rawvideo','-'],stdout=subprocess.PIPE,bufsize=W*H*3);s.i=a-1;s.f=None
    def get(s,i):
        while s.i<i:
            b=s.p.stdout.read(W*H*3)
            if len(b)<W*H*3:break
            s.f=np.frombuffer(b,np.uint8).reshape(H,W,3);s.i+=1
        return s.f
    def close(s):s.p.kill();s.p.wait()
R={}
DIS=cv2.DISOpticalFlow_create(cv2.DISOPTICAL_FLOW_PRESET_FAST)
GX,GY=np.meshgrid(np.arange(W,dtype=np.float32),np.arange(H,dtype=np.float32))
def src(key,k,a,i,sp):
    r=R.get(key)
    if r is None:r=R[key]=Rd(k,a)
    A=r.get(i)
    if sp==1:return LIN[A]
    A=A.copy();B=r.get(i+1)
    g=lambda x:cv2.resize(cv2.cvtColor(x,cv2.COLOR_RGB2GRAY),(W//2,H//2),interpolation=cv2.INTER_AREA)
    fl=cv2.resize(DIS.calc(g(A),g(B),None),(W,H))*2;L=LIN[A];o=L.copy()     # 倍速镜头沿光流补运动模糊
    for u in(.14,.28,.42,.56):o+=cv2.remap(L,GX-fl[...,0]*u,GY-fl[...,1]*u,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
    return o/5
def zoom(im,cx,cy,z,ow=W,oh=H,dx=0,dy=0):
    if z==1 and ow==W and cx==.5 and cy==.5 and not dx and not dy:return im
    M=np.array([[z,0,ow/2-cx*W*z+dx],[0,z,oh/2-cy*H*z+dy]],np.float32)
    o=cv2.warpAffine(im,M,(ow,oh),flags=cv2.INTER_CUBIC,borderMode=cv2.BORDER_REFLECT)
    if z>1.25:o=np.clip(o+(o-cv2.GaussianBlur(o,(0,0),1.3))*.45,0,None)
    return np.clip(o,0,None)
sm=lambda x:(lambda t:t*t*(3-2*t))(min(1.,max(0.,x)))
def shot(n,f):
    k,a,sp,s,e,z0,z1,fx=S[n];t=(f-s)/max(1,e-s);cx,cy,z=[p+(q-p)*t for p,q in zip(z0,z1)]
    if fx==1:z*=1+.05*np.exp(-(f-s)/2.6)
    im=zoom(src(n,k,a,a+(f-s)*sp,sp),cx,cy,z)
    if fx:im=im*(1+(.9 if fx==2 else .35)*np.exp(-(f-s)/(3.2 if fx==2 else 2.)))
    return im
def soft(x):return np.where(x>.8,.8+.2*np.tanh((x-.8)/.2),x)
def base(f):
    for n in list(R):
        if isinstance(n,int) and f>=S[n][4]:R.pop(n).close()
    A=[n for n in range(len(S)) if S[n][3]<=f<S[n][4]]
    if not A:return np.zeros((H,W,3),np.float32)
    o=shot(A[0],f)
    for n in A[1:]:
        q=shot(n,f);s,e=S[n][3],S[n-1][4];t=(f-s+.5)/(e-s)
        if n<=4:                                            # 亮部先出现的叠化，像天亮
            l=cv2.GaussianBlur(enc(q.mean(-1)),(0,0),16)[...,None];t=np.clip(t*1.9-.9*(1-l),0,1)
        else:t=sm(t)
        t=t*t*(3-2*t);o=o*(1-t)+q*t
    return o
YY=np.arange(H,dtype=np.float32)[:,None,None];XX=np.arange(W,dtype=np.float32)[None,:,None]
GOLD=np.array([1.0,.62,.25],np.float32)
def panels(f):
    o=np.zeros((H,W,3),np.float32);w=474
    for i,(k,a,z) in enumerate(ST):
        s=bar(22,i)
        if f<s:continue
        t=(f-s)/140;u=np.exp(-(f-s)/7.);im=zoom(src(('p',i),k,a,a+f-s,1),z[0],z[1],z[2],w,H,0,46*u*(1 if i%2 else -1))
        o[:,i*482:i*482+w]=im*(1+1.1*np.exp(-(f-s)/3.))
    c=f-(T0-26)
    if c>0:                                                 # 收成一条地平线
        t=min(1,c/26);t=t**3;y=HZ*H;up,dn=y*(1-t)+1.5,(H-y)*(1-t)+1.5
        m=np.clip(YY-(y-up),0,1)*np.clip(y+dn-YY,0,1);o*=m;o*=1+1.5*t
        o+=GOLD*(np.exp(-np.abs(YY-y)/(2+20*(1-t)))*t*t*2.2)
    return o
A_={}
def lay(n):
    if n not in A_:
        im=cv2.cvtColor(cv2.imread(f'ti/{n}.png',-1),cv2.COLOR_BGRA2RGBA).astype(np.float32)/255;ys=np.where(im[...,3].max(1)>0)[0];a,b=ys[0],ys[-1]+1;A_[n]=(a,b,im[a:b,:,:3],im[a:b,:,3:])
    return A_[n]
def over(o,n,al,dy=0):
    if al<=0:return
    a,b,c,m=lay(n);m=m*al;o[a+dy:b+dy]=o[a+dy:b+dy]*(1-m)+c*m
LB=[('n_eg',bar(6)+10,bar(8)+34),('p_abu',bar(6)+16,bar(7)),('p_sph',bar(7),bar(8)),('p_giz',bar(8),bar(9)-6),
('n_bb',bar(9)+10,bar(11)+20),('p_ish',bar(9)+16,bar(10,2)),('p_ete',bar(10,2),bar(12)-6),
('n_india',bar(12)+10,bar(14)+20),('p_bri',bar(12)+16,bar(13,2)),('p_taj',bar(13,2),bar(15)-6),
('n_cn',bar(15)+10,bar(16,2)+6),('p_toh',bar(15)+16,bar(17,1)),('p_sum',bar(17,1),bar(18)-4)]
def ttl(f):                                                 # 地平线上的光照亮片名
    t=f-T0;y=HZ*H;o=np.zeros((H,W,3),np.float32)
    st=zoom(src('st','eg/s9',10,10+t,1),.5,.36,1.42+.0002*t);st=st*np.clip((y-YY)/260,0,1)*.32*sm((t-14)/50);o+=st
    x=(XX-W/2)/W;br=1+.05*np.sin(t*.11);fl=1+1.8*np.exp(-t/7.);ln=np.exp(-(x*2.1)**4)
    d=np.abs(YY-y);lo=np.where(YY>y,.45,1.);o+=GOLD*(np.exp(-(d/1.6)**2)*3.+np.exp(-d/9)*.55+np.exp(-d/60)*.12*lo)*ln*br*fl+GOLD*np.exp(-d/150)*np.exp(-(x*2.6)**2)*.06*lo*br*fl
    a,b,c,m=lay('title');a-=Y0;b-=Y0;sp=np.clip((t-8)/46*1.25-np.abs(x)*1.9,0,1);sp=sp*sp*(3-2*sp)
    yy=np.arange(a,b,dtype=np.float32)[:,None,None];h=np.clip((y-yy)/150,0,1);cl=np.array([1,.97,.92],np.float32)*(1-.0*h)+0;cl=cl*(1-h)+np.array([1.,.86,.66],np.float32)*h
    k=(m*sp);o[a:b]=o[a:b]*(1-k)+LIN[(np.clip(cl*(1-.12*h),0,1)*255).astype(np.uint8)]*k
    gl=cv2.GaussianBlur((m*sp).astype(np.float32),(0,0),14);gl=gl[...,None] if gl.ndim==2 else gl;o[a:b]+=GOLD*gl*.22*fl
    return o
def frame(f):
    if f<bar(22):p=base(f)
    elif f<T0:
        for n in [n for n in R if isinstance(n,int)]:R.pop(n).close()
        p=panels(f)
    else:p=ttl(f)
    p=enc(soft(p));o=np.zeros((1080,W,3),np.float32);o[Y0:Y0+H]=p
    for n,a,b in LB:
        if a<=f<b:
            nx=any(q!=n and s==b and n[0]=='p' for q,s,_ in LB);pv=any(q!=n and e==a and n[0]=='p' for q,_,e in LB)
            over(o,n,(1 if pv else sm((f-a+1)/14))*(1 if nx else sm((b-f)/12)))
    if f>=T0:over(o,'sub',sm((f-T0-40)/30));over(o,'cred',sm((f-T0-30)/24))
    o*=sm(f/44)*(1-sm((f-(TOT-42))/38))
    return (np.clip(o,0,1)*255+np.random.default_rng(f).random((1080,W,1),np.float32)).clip(0,255).astype(np.uint8)
if __name__=='__main__':
    if sys.argv[1].endswith('.png'):
        F=[int(x) for x in sys.argv[2].split(',')];cl=2;t=[]
        for f in F:
            for n in list(R):R.pop(n).close()
            # 直接跳到目标帧：把读取器入点改为目标帧
            _S=S[:]
            for n,s in enumerate(S):
                if s[3]<=f<s[4]:R[n]=Rd(s[0],s[1]+(f-s[3])*s[2])
            if bar(22)<=f<T0:
                for i,(k,a,z) in enumerate(ST):
                    if f>=bar(22,i):R[('p',i)]=Rd(k,a+f-bar(22,i))
            if f>=T0:R['st']=Rd('eg/s9',10+f-T0)
            t.append(cv2.resize(frame(f)[Y0:1080],(960,471),interpolation=cv2.INTER_AREA))
        r=(len(t)+1)//2;C=np.zeros((r*475,1924,3),np.uint8)
        for i,x in enumerate(t):C[i//2*475:i//2*475+471,i%2*964:i%2*964+960]=x
        cv2.imwrite(sys.argv[1],C[...,::-1])
    else:
        a,b=int(sys.argv[2]),int(sys.argv[3])
        for n,s in enumerate(S):
            if s[3]<a<s[4]:R[n]=Rd(s[0],s[1]+(a-s[3])*s[2])
        if bar(22)<a<T0:
            for i,(k,q,z) in enumerate(ST):
                if a>bar(22,i):R[('p',i)]=Rd(k,q+a-bar(22,i))
        if a>T0:R['st']=Rd('eg/s9',10+a-T0)
        p=subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1920x1080','-r','24','-i','-','-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv444p','-c:v','libx264','-threads','1','-preset','veryfast','-crf','8','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709',sys.argv[1]],stdin=subprocess.PIPE)
        for f in range(a,b):p.stdin.write(frame(f).tobytes())
        p.stdin.close();p.wait()
