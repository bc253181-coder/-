# 配乐：采样管弦乐（MuseScore_General，MIT/CC0）+ 音效；每小节 68 帧，D 小调，片名处转 D 大调
import mido,subprocess,numpy as np,os
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
SR=48000;BT=17/24;N=77*SR;rng=np.random.default_rng(4);os.makedirs('st',exist_ok=True)
nn=dict(C=0,D=2,E=4,F=5,G=7,A=9,B=11)
def m(s):
    k=nn[s[0]];i=1
    while s[i] in '#b':k+=1 if s[i]=='#' else -1;i+=1
    return k+12*(int(s[i:])+1)
class St:
    def __init__(s):s.e=[];s.c=0;s.pr={}
    def ch(s,p,pan=64,vol=100,bank=0):
        c=s.c;s.c+=1
        if s.c==9:s.c=10
        s.e+=[(0,0,mido.Message('control_change',channel=c,control=0,value=bank)),(0,0,mido.Message('program_change',channel=c,program=p)),(0,0,mido.Message('control_change',channel=c,control=10,value=pan)),(0,0,mido.Message('control_change',channel=c,control=7,value=vol))];return c
    def n(s,c,b,d,p,v,h=.006):
        p=m(p) if isinstance(p,str) else p;t=max(0,b*BT+rng.normal()*h);v=int(np.clip(v+rng.normal()*2.5,1,127))
        s.e+=[(t,2,mido.Message('note_on',channel=c,note=p,velocity=v)),(t+d*BT,1,mido.Message('note_off',channel=c,note=p))]
    def ex(s,c,b0,v0,b1,v1):
        for i in range(25):s.e.append(((b0+(b1-b0)*i/24)*BT,0,mido.Message('control_change',channel=c,control=11,value=int(np.clip(v0+(v1-v0)*(i/24),0,127)))))
    def save(s,f):
        M=mido.MidiFile(ticks_per_beat=960);T=mido.MidiTrack();M.tracks.append(T);T.append(mido.MetaMessage('set_tempo',tempo=500000));l=0
        for t,_,x in sorted(s.e,key=lambda q:(q[0],q[1])):k=int(round(t*1920));T.append(x.copy(time=k-l));l=k
        M.save(f)
B=lambda bar,b=0:bar*4+b
CH={6:'D F A',7:'Bb D F',8:'C E G',9:'G Bb D',10:'Bb D F',11:'C E G',12:'F A C',13:'C E G',14:'D F A',15:'Bb D F',16:'A C F',17:'C E G',18:'D F A',19:'A C# E',22:'Bb D F',23:'C E G'}
ROOT={6:'D',7:'Bb',8:'C',9:'G',10:'Bb',11:'C',12:'F',13:'C',14:'D',15:'Bb',16:'A',17:'C',18:'D',19:'A',22:'Bb',23:'C'}
# —— 弦乐与合唱铺底
pad=St();hi=pad.ch(49,74,92);lo=pad.ch(49,54,100);cb=pad.ch(43,64,96);cho=pad.ch(52,64,84);tr=pad.ch(44,70,70)
for p in('D2','A2'):pad.n(lo,.4,23.6,p,58)
pad.n(cb,.2,23.8,'D1',60);pad.ex(lo,0,30,12,84);pad.ex(cb,0,30,12,90)
for p in('A5','D6'):pad.n(tr,4,4.4,p,40)
pad.ex(tr,4,10,7,70);pad.ex(tr,7,70,8.4,20)
for b,c in((2,'F4 A4 D5'),(3,'F4 Bb4 D5'),(4,'F4 A4 C5'),(5,'E4 G4 C5')):
    for p in c.split():pad.n(hi,B(b),4.15,p,60);pad.n(cho,B(b),4.1,p,46)
    if b>2:pad.n(cb,B(b),4,{3:'Bb1',4:'F1',5:'C2'}[b],58)
pad.ex(hi,8,50,23,118);pad.ex(cho,8,40,23,110)
for b in list(range(6,20))+[22,23]:
    s=62+min(36,(b-6)*3);pad.ex(hi,B(b)-.01,96,B(b),100);pad.ex(cho,B(b)-.01,90,B(b),92)
    for p in CH[b].split():
        o=4 if m(p+'4')>=m('F4') else 5;pad.n(hi,B(b),4.05,p+str(o),s);pad.n(lo,B(b),4.05,p+'3',s-6)
        if b>=12:pad.n(cho,B(b),4.05,p+str(o),s-4)
    pad.n(cb,B(b),4,ROOT[b]+('1' if m(ROOT[b]+'1')>=m('E1') else '2'),s)
pad.ex(hi,B(22),70,B(24),124);pad.ex(cho,B(22),60,B(24),122)
for b,c in((20,'A4 D5 E5'),(21,'A4 Bb4 D5')):
    for p in c.split():pad.n(hi,B(b),4.1,p,38)
    pad.n(lo,B(b),4,{20:'D3',21:'Bb2'}[b],42)
pad.ex(hi,B(20)-.02,30,B(20)+1.5,64)
for p,q in(('D4',94),('F#4',90),('A4',94),('D5',98),('F#5',88)):pad.n(hi,B(24),9.5,p,q);pad.n(cho,B(24),9.5,p,q-6)
for p in('D2','A2','D3'):pad.n(lo,B(24),9.6,p,96)
pad.n(cb,B(24),9.6,'D1',104);pad.ex(hi,B(24),126,B(26,2),62);pad.ex(cho,B(24),126,B(26,2),62);pad.ex(lo,B(24),126,B(26,2),40);pad.ex(cb,B(24),126,B(26,2),40)
# —— 主题：圆号 + 小提琴
mel=St();hn=mel.ch(60,50,112);vn=mel.ch(48,80,96);vc=mel.ch(42,58,108);br=mel.ch(61,64,104);tb=mel.ch(57,70,98)
TH=[(6,'D4 2 A4 2'),(7,'Bb4 1.5 A4 .5 F4 2'),(8,'G4 1 A4 1 C5 2'),(9,'D5 2 Bb4 1 G4 1'),(10,'F4 1 Bb4 1 D5 2'),(11,'E5 1.5 D5 .5 C5 2'),(12,'C5 2 F5 2'),(13,'E5 1.5 D5 .5 C5 1 G4 1'),(14,'A4 1 D5 1 F5 2'),
(15,'F5 2 D5 2'),(16,'C5 1 F5 1 A5 2'),(17,'G5 1.5 E5 .5 G5 2'),(22,'D5 2 F5 2'),(23,'E5 1 G5 1 C6 2'),(24,'D6 6'),(25,'A5 0')]
for b,s in TH:
    q=s.split();t=0
    for p,d in zip(q[::2],q[1::2]):
        d=float(d)
        if not d:continue
        v=78+min(34,(b-6)*3);pp=m(p)
        mel.n(hn,B(b,t),d*1.02,pp-12 if pp>74 else pp,v)
        if b>=9:mel.n(vn,B(b,t),d*1.02,pp,v-6);mel.n(vn,B(b,t),d*1.02,pp+12 if b>=15 and pp<82 else pp-12,v-16)
        t+=d
for i in range(4):                                         # 快剪：每拍一击
    for p in('D3','A3','D4','F4','A4'):mel.n(br,B(18,i),.42,p,106+i*4);
    mel.n(tb,B(18,i),.5,'D2',112)
for i,(p,c) in enumerate(zip('D5 E5 F5 G5 A5 Bb5 C#6 D6'.split(),['D3 A3 F4','C#3 A3 E4','D3 A3 F4','E3 Bb3 G4','A3 C#4 E4','G3 Bb3 D4','A3 E4 G4','D3 A3 D4'])):
    for q in c.split():mel.n(br,B(19,i/2),.3,q,108+i*2)
    mel.n(vn,B(19,i/2),.32,p,112);mel.n(tb,B(19,i/2),.3,'A1' if i<7 else 'D2',114)
for t,p,d in((.5,'A3',1.5),(2,'D4',1),(3,'E4',1),(4,'F4',2),(6,'D4',1),(7,'A3',1.2)):mel.n(vc,B(20,t),d*1.04,p,66)
for p in('D3','A3','D4','F#4'):mel.n(br,B(24),4.5,p,104)
mel.n(tb,B(24),5,'D2',112)
for t,p,d in((4,'A4',1),(5,'D5',1),(6,'F#4',2.6)):mel.n(hn,B(24,t),d,p,80 if t<6 else 60)
# —— 低音弦乐固定音型
ost=St();sp=ost.ch(48,46,104);pz=ost.ch(45,78,92);dbs=ost.ch(43,64,100)
for b in list(range(6,20))+[22,23]:
    r=m(ROOT[b]+'2');r+=12 if r<m('G2') else 0;tones=[r-12 if r-12>=36 else r,r,r+7,r];dv=8 if b<12 else 16
    for i in range(dv):
        a=1 if i%(dv//4)==0 else 0;v=(64 if b<9 else 72 if b<15 else 82)+a*18+(b>=18)*8
        x=[0,2,1,2] if dv==8 else [0,1,2,1];ost.n(sp,B(b,i*4/dv),4/dv*.62,tones[x[i%4]]+(12 if i%8 in(4,5) and dv==16 else 0),v,.004)
        if i%2==0:ost.n(dbs,B(b,i*4/dv),4/dv*.8,r-12,v-12)
    if b in(9,10,11):
        for i in range(8):ost.n(pz,B(b,i/2),.3,m(CH[b].split()[i%3]+'4'),70)
# —— 各地音色
col=St();eh=col.ch(69,48,112);ou=col.ch(24,84,108);si=col.ch(104,44,110);ko=col.ch(107,86,112);fl=col.ch(77,58,92);ha=col.ch(46,90,104);ne=col.ch(73,60,88);gl=col.ch(9,76,60);bell=col.ch(14,64,70)
def ph(c,b,s,v):
    t=0;q=s.split()
    for p,d in zip(q[::2],q[1::2]):
        d=float(d)
        if p!='-':col.n(c,b+t,d*.98,p,v)
        t+=d
ph(eh,B(2),'A4 1 Bb4 .33 A4 .67 F4 .5 G4 .25 F4 .25 D4 1.2',92)
ph(ou,B(3),'D5 .5 C5 .25 D5 .25 Bb4 .5 F4 .25 Bb4 .25 D5 .25 D5 .25 D5 .25 D5 .25 C5 .5 Bb4 .5',104)
for i in range(8):col.n(ou,B(3,i/2),.5,['Bb2','F3','Bb3','F3'][i%4],70)
ph(si,B(4),'C5 .5 D5 .25 C5 .25 F5 1 E5 .25 F5 .25 D5 .5 C5 1',106)
for i in range(8):col.n(si,B(4,i/2),.5,['F3','C4'][i%2],62)
ph(ko,B(5),'G4 .125 A4 .125 C5 .125 D5 .125 E5 1 D5 .5 C5 .5 G4 .5 A4 .25 G4 .25 C5 .5',108)
for b in(6,7,8):
    for i in range(16):col.n(ha,B(b,i/4),.8,m(CH[b].split()[[0,1,2,1][i%4]]+str(4+(i//4)%2)),62)
ph(eh,B(7,2),'A4 .33 Bb4 .33 A4 .34 G4 .5 F4 .5',84);ph(eh,B(8,2),'E4 .5 G4 .5 A4 1',84)
for b in(9,10,11):
    T=[m(x+'4') for x in CH[b].split()]
    for i in range(16):col.n(ou,B(b,i/4),.3,T[[0,2,1,2,0,1,2,1][i%8]]+(12 if i%8==5 else 0),88+(i%4==0)*16,.004)
for b in(12,13,14):
    T=[m(x+'4') for x in CH[b].split()]
    for i in range(16):col.n(si,B(b,i/4),.4,[T[0],T[0]+2 if b!=14 else T[0]+3,T[1],T[2],T[2]+(2 if b!=14 else 3),T[2],T[1],T[0]][i%8],84+(i%4==0)*20,.004)
PEN=[m(x) for x in('C4','D4','F4','G4','A4')];pen=lambda k:PEN[k%5]+12*(k//5)
for b in(15,16,17):
    for i in range(16):col.n(ko,B(b,i/4),.6,pen([5,7,9,8,6,8,10,9][i%8]+(b-15)),88+(i%4==0)*18,.004)
for i in range(12):col.n(ko,B(15,-.75+i*.0625),.5,pen(1+i),70+i*3,.001);col.n(ko,B(17,3+i*.08),.5,pen(3+i),80+i*3,.001)
ph(fl,B(15),'- 2 F5 1 G5 .5 F5 .5 A5 2 G5 1 F5 1',92)
for i in range(16):col.n(ha,B(22,i/4),1,m(CH[22].split()[i%3]+str(4+i//6)),58);col.n(ha,B(23,i/4),1,m(CH[23].split()[i%3]+str(4+i//6)),68)
for t,p in((0,'D5'),(1.5,'E5'),(3,'A5'),(4,'D5'),(5.5,'F5'),(7,'Bb5')):col.n(ha,B(20,t),2,p,60)
for i in range(20):col.n(ha,B(24,-.5+i*.045),2,m(['D','F#','A'][i%3]+str(3+i//3 if i<15 else 7)) if i<15 else 98,64,.001)
for t,p in((0,'D6'),(1,'A5'),(2,'F#6'),(4,'D6'),(5,'A5'),(6,'D7')):col.n(gl,B(24,t),3,p,54)
col.n(bell,B(24),8,'D4',84);col.n(bell,B(20),6,'D4',60)
# —— 打击乐
per=St();tk=per.ch(116,56,116);ti=per.ch(47,72,112);tm=per.ch(117,48,96);DR=9
per.e+=[(0,0,mido.Message('program_change',channel=9,program=48))]
def hit(b,v=120,cym=1):
    per.n(tk,b,1.5,'C3',v,.002);per.n(tk,b+.012,1.5,'G2',v-6,.002);per.n(ti,b,2,'D2',v-8,.002);per.n(DR,b,1,36,v-4,.002)
    if cym:per.n(DR,b,4,49,int(v*.78),.002)
per.n(tk,B(2),2,'C3',54);per.n(tk,B(4),2,'C3',58)
for b in range(6,18):
    if b in(6,9,12,15):hit(B(b),114+(b-6))
    else:per.n(tk,B(b),1,'C3',94);per.n(ti,B(b),1,'D2' if b!=8 else 'C3',84)
    pat={0:((1.5,70),(2,88),(3,70),(3.5,78)),1:((.75,64),(1.5,78),(2,92),(2.75,66),(3.5,80)),2:((1,70),(1.5,76),(2,94),(3,84),(3.5,76),(3.75,70)),3:((.5,72),(1,80),(1.5,72),(2,100),(2.5,74),(3,90),(3.25,72),(3.5,84),(3.75,76))}[(b-6)//3]
    for t,v in pat:per.n(tk,B(b,t),.5,'F3' if v<80 else 'C3',v,.004)
    if 9<=b<12:
        for i in range(8):per.n(DR,B(b,i/2),.2,[62,63,64,63][i%4],60+(i%4==0)*18,.004)   # 手鼓
    if 12<=b<15:
        for i in range(16):per.n(DR,B(b,i/4),.2,[60,61,60,60,61,60,61,61][i%8],56+(i%4==0)*26+(i%8==6)*12,.004)
    if b==15:per.n(DR,B(b),4,52,96)
for i in range(4):
    hit(B(18,i),118,i in(0,2))
    for k in range(1,4):per.n(tk,B(18,i+k/4),.3,'F3',72+k*6,.003)
for i in range(8):hit(B(19,i/2),112+i,i in(0,4));per.n(tk,B(19,i/2+.25),.2,'F3',86,.003)
for k in range(16):per.n(ti,B(19,k/4),.25,'A2',62+k*3,.003)
for i in range(4):hit(B(22,i),104+i*4,i==0)
for i in range(16):per.n(ti,B(23,i/4),.3,'C3' if i<12 else 'A2',50+i*4,.003);
for i in range(8):per.n(tk,B(23,2+i/4),.3,'F3',66+i*7,.003)
hit(B(24),124);per.n(DR,B(24),6,57,104);per.n(tk,B(25),2,'C3',58);per.n(tk,B(26),2,'C3',44)
G=dict(pad=pad,mel=mel,ost=ost,col=col,per=per);SF='/usr/share/sounds/sf3/MuseScore_General_Full.sf3'
if __name__=='__main__':
    for k,s in G.items():s.save(f'st/{k}.mid')
    P=[subprocess.Popen(['fluidsynth','-ni','-q','-g','0.5','-R','0','-C','0','-r','48000','-O','float','-T','wav','-F',f'st/{k}.wav',SF,f'st/{k}.mid']) for k in G]
    for p in P:p.wait()
    for k in G:
        r,x=wavfile.read(f'st/{k}.wav');print(k,x.dtype,x.shape,round(len(x)/r,1),'rms',np.sqrt((x**2).mean()).round(4),'pk',np.abs(x).max().round(3))
