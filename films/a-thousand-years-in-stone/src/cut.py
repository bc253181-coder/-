import subprocess,sys
D=dict(s1=10,s2=9,s3=10,s4=9,s5=10,s6=9,s7=10,s8=9,s9=9);X=1.0
st={};t=0;fc=[];inp=[]
for i,(s,d) in enumerate(D.items()): st[s]=t;t+=d-X;inp+=['-i',f'v/{s}.mkv'];fc.append(f'[{i}:v]settb=1/24,setpts=N,fps=24,format=yuv444p[a{i}]')
TOT=t+X;p='a0'
for i,s in enumerate(D):
    if i: fc.append(f'[{p}][a{i}]xfade=transition=fade:duration={X}:offset={st[s]}[x{i}]');p=f'x{i}'
fc.append(f'[{p}]pad=1920:1080:0:138:black[b]');p='b'
T=[("t1",2.4,8.4),("t2",10.2,16.6),("t3",18.2,25.2),("t4",27.0,33.4),("t5",35.2,42.2),("t6",44.4,50.8),("t7",52.4,59.4),("t8",61.0,67.6),("t9",70.6,75.8),("t10",70.6,75.8)]
n=len(D)
for k,(f,a,b) in enumerate(T):
    inp+=['-loop','1','-framerate','24','-t',str(TOT),'-i',f'ti/{f}.png'];fc.append(f'[{n+k}:v]format=rgba,fade=in:st={a}:d=1.2:alpha=1,fade=out:st={b-1}:d=1:alpha=1[t{k}]')
    fc.append(f"[{p}][t{k}]overlay=0:0:format=yuv444:enable='between(t,{a},{b})'[o{k}]");p=f'o{k}'
fc.append(f'[{p}]fade=in:0:36,fade=out:st={TOT-1.6}:d=1.6,format=yuv420p[v]')
inp+=['-i','voice.wav']
subprocess.run(['ffmpeg','-v','error','-y',*inp,'-filter_complex',';'.join(fc),'-map','[v]','-map',f'{n+len(T)}:a','-t',str(TOT),'-c:v','libx264','-preset','slow','-crf',sys.argv[2],'-tune','grain' if len(sys.argv)>3 else 'film','-profile:v','high','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-c:a','aac','-b:a','256k','-movflags','+faststart',sys.argv[1]],check=True);print(TOT)
