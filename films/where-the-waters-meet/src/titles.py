# 中文 + 英文字幕
from PIL import Image,ImageDraw,ImageFont,ImageFilter
import glob
Z=lambda s,b=False:ImageFont.truetype(glob.glob('f1/package/%s/*.ttf'%('700Bold' if b else '600SemiBold'))[0],s)
F=lambda s,w='600SemiBold':ImageFont.truetype(glob.glob(f'f2/package/{w}/*.ttf')[0],s)
W_=(250,247,240,255);G=(205,205,210,240)
def tx(l,x,y,t,f,sp,al='l',c=W_):
    d=ImageDraw.Draw(l);w=sum(d.textlength(k,font=f)+sp for k in t)-sp
    if al=='c':x-=w/2
    if al=='r':x-=w
    for k in t:d.text((x,y),k,font=f,fill=c,anchor='ls');x+=d.textlength(k,font=f)+sp
    return w
def out(n,fn,glow=()):
    l=Image.new('RGBA',(1920,1080),(0,0,0,0));fn(l);a=l.getchannel('A')
    from PIL import ImageChops as C
    s=C.lighter(a.filter(ImageFilter.GaussianBlur(3)).point(lambda v:int(v*.7)),a.filter(ImageFilter.GaussianBlur(12)).point(lambda v:min(190,int(v*1.3))))
    g=Image.new('L',a.size,0);q=ImageDraw.Draw(g)
    for b in glow:q.ellipse(b,fill=150)
    s=C.lighter(s,g.filter(ImageFilter.GaussianBlur(75)));bar=Image.new('L',a.size,0);bar.paste(255,(0,138,1920,942));s=C.multiply(s,bar)
    o=Image.new('RGBA',a.size,(6,8,14,0));o.putalpha(s);Image.alpha_composite(o,l).save(f'ti/{n}.png')
def place(z,e,al='l'):
    x=132 if al=='l' else 1788
    def f(l):tx(l,x,846,z,Z(58),12,al);tx(l,x+(2 if al=='l' else 0),898,e,F(34),2.2,al)
    return f
def t1(l):tx(l,960,318,'众水归津',Z(112,True),40,'c');tx(l,960,384,'Where the Waters Meet',F(44),5,'c')
def t9(l):tx(l,1610,430,'众水归津',Z(76,True),24,'c');tx(l,1610,484,'All waters lead to Tianjin',F(34),2,'c')
def t10(l):
    tx(l,960,992,'地形与河湖来自真实高程数据与卫星影像，建筑为电脑复原，旁白为合成语音，非实拍',Z(22),1,'c',G)
    tx(l,960,1030,'Buildings: Overture Maps, © OpenStreetMap contributors (ODbL). Contains modified Copernicus Sentinel data 2024.',F(23),.6,'c',G)
out('t1',t1)
P=dict(t2=('颐和园 · 佛香阁','Tower of Buddhist Incense, Summer Palace'),t3=('颐和园 · 十七孔桥','Seventeen-Arch Bridge, Summer Palace'),t4=('天坛 · 祈年殿','Hall of Prayer for Good Harvests'),t5=('天坛 · 中轴','The axis of the Temple of Heaven'),t6=('保定 · 直隶总督署','Office of the Zhili Governor-General, Baoding'),t7=('公生明','“Fairness breeds clarity”'),t8=('天津 · 三岔河口','Sancha Estuary, Tianjin'))
for k,(z,e) in P.items():out(k,place(z,e),[(20,740,860,960)])
out('t9',t9);out('t10',t10)
