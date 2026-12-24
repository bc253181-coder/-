# 剪辑：9 个镜头叠化 + 夜塔化为今天的遗址 + 字幕 + 旁白。用法 python3 cut.py 输出.mp4 CRF [g]
import subprocess,sys
D=dict(s1=10,s2=8,s3=10,s4=9,s5=10,s6=8,s7=10,s8=8);X=1.0
st={};t=0;fc=[];inp=[]
S=list(D)+['s9','s10']
for s in D: st[s]=t;t+=D[s]-X
st['s9']=t;st['s10']=71.0;TOT=77.0      # s9 从 65 s 起；s10 的片段从第 144 帧开始，正好接在 71 s
for i,s in enumerate(S): inp+=['-i',f'v/{s}.mkv'];fc.append(f'[{i}:v]settb=1/24,setpts=N,fps=24,format=yuv444p[a{i}]')
p='a0'
for i,s in enumerate(S):
    if i: fc.append(f"[{p}][a{i}]xfade=transition=fade:duration={1.6 if s=='s10' else X}:offset={st[s]}[x{i}]");p=f'x{i}'
fc.append(f'[{p}]pad=1920:1080:0:138:black[b]');p='b'
T=[("t1",2.2,8.4),("t2",10.2,15.4),("t3",20.5,24.8),("t4",28.0,32.6),("t5",34.6,41.4),("t6",43.4,48.6),("t7",50.6,57.4),("t8",59.6,64.6),("t9",72.7,75.9),("t10",69.4,75.9)]
n=len(S)
for k,(f,a,b) in enumerate(T):
    d=.8 if a>70 else 1.2
    inp+=['-loop','1','-framerate','24','-t',str(TOT),'-i',f'ti/{f}.png'];fc.append(f'[{n+k}:v]format=rgba,fade=in:st={a}:d={d}:alpha=1,fade=out:st={b-1}:d=1:alpha=1[t{k}]')
    fc.append(f"[{p}][t{k}]overlay=0:0:format=yuv444:enable='between(t,{a},{b})'[o{k}]");p=f'o{k}'
fc.append(f'[{p}]fade=in:0:36,fade=out:st={TOT-1.4}:d=1.4,format=yuv420p[v]')
inp+=['-i','voice.wav']
subprocess.run(['ffmpeg','-v','error','-y',*inp,'-filter_complex',';'.join(fc),'-map','[v]','-map',f'{n+len(T)}:a','-t',str(TOT),'-c:v','libx264','-preset','slow','-crf',sys.argv[2],'-tune','grain' if len(sys.argv)>3 else 'film','-profile:v','high','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-c:a','aac','-b:a','256k','-movflags','+faststart',sys.argv[1]],check=True);print(TOT)
