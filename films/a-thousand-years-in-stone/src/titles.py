# 印地语 + 英语字幕
from PIL import Image,ImageDraw,ImageFont,ImageFilter
import glob
OUT='ti'
F=lambda s,w='600SemiBold':ImageFont.truetype(glob.glob(f'f2/package/{w}/*.ttf')[0],s)
D_=lambda s,b=0:ImageFont.truetype(glob.glob('f1/package/400Regular/*.ttf')[0],s,layout_engine=ImageFont.Layout.RAQM)
W_=(250,247,240,255);G=(205,205,210,240)
def tx(l,x,y,t,f,sp,al='l',c=W_):
    d=ImageDraw.Draw(l);w=sum(d.textlength(k,font=f)+sp for k in t)-sp
    if al=='c':x-=w/2
    if al=='r':x-=w
    for k in t:d.text((x,y),k,font=f,fill=c,anchor='ls');x+=d.textlength(k,font=f)+sp
    return w
def dv(l,x,y,t,f,al='l',c=W_):
    ImageDraw.Draw(l).text((x,y),t,font=f,fill=c,anchor={'l':'ls','c':'ms','r':'rs'}[al],language='hi')
def out(n,fn,glow=()):
    l=Image.new('RGBA',(1920,1080),(0,0,0,0));fn(l);a=l.getchannel('A')
    from PIL import ImageChops as C
    s=C.lighter(a.filter(ImageFilter.GaussianBlur(3)).point(lambda v:int(v*.7)),a.filter(ImageFilter.GaussianBlur(12)).point(lambda v:min(190,int(v*1.3))))
    g=Image.new('L',a.size,0);q=ImageDraw.Draw(g)
    for b in glow:q.ellipse(b,fill=150)
    s=C.lighter(s,g.filter(ImageFilter.GaussianBlur(75)));bar=Image.new('L',a.size,0);bar.paste(255,(0,138,1920,942));s=C.multiply(s,bar)
    o=Image.new('RGBA',a.size,(6,8,14,0));o.putalpha(s);Image.alpha_composite(o,l).save(f'{OUT}/{n}.png')
def big(l,x,y,s,al='c'):
    dv(l,x,y,'पत्थर में हज़ार साल',D_(s),al)
def place(z,e,al='l'):
    x=132 if al=='l' else 1788
    def f(l):
        dv(l,x,846,z,D_(66),al)
        tx(l,x+(2 if al=='l' else 0),898,e,F(34),2.2,al)
    return f
def t1(l):big(l,625,306,104);tx(l,625,372,'A Thousand Years in Stone',F(44),5,'c')
def t9(l):big(l,1540,846,74);tx(l,1540,900,'The stone remembers',F(36),2.5,'c')
def t10(l):
    dv(l,960,992,'यह असली फ़ुटेज नहीं है: इमारतें कंप्यूटर से बनाई गई हैं, हवा महल का गलियारा काल्पनिक है, और आवाज़ कृत्रिम है।',D_(25),'c',G)
    tx(l,960,1030,'Digital reconstruction. Buildings: Overture Maps, © OpenStreetMap contributors (ODbL). Contains modified Copernicus Sentinel data 2021, 2024, 2025.',F(23),.4,'c',G)
out('t1',t1)
P=dict(t2=('बृहदीश्वर मंदिर, तंजावुर','Brihadeeswarar Temple, Thanjavur'),t3=('तेरह मंज़िलों का शिखर','A tower of thirteen tiers'),t4=('ताज महल, आगरा','Taj Mahal, Agra'),t5=('हवा महल, जयपुर','Hawa Mahal, Jaipur'),t6=('धूप और रंगीन काँच','Sunlight through coloured glass'),t7=('अक्षरधाम मंदिर, दिल्ली','Akshardham Temple, Delhi'),t8=('गजेंद्र पीठ','Gajendra Pith, the elephant plinth'))
for k,(z,e) in P.items():out(k,place(z,e),[(20,740,900,960)])
out('t9',t9);out('t10',t10)
