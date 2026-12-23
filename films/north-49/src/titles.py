from PIL import Image,ImageDraw,ImageFont,ImageFilter
import os
os.makedirs('ti',exist_ok=True)
P='font/package/';F=lambda w,s:ImageFont.truetype({'L':P+'300Light/NotoSerifSC_300Light.ttf','R':P+'400Regular/NotoSerifSC_400Regular.ttf','M':P+'500Medium/NotoSerifSC_500Medium.ttf'}[w],s)
def line(d,x,y,t,f,sp,anchor='l',fill=(255,250,240,255)):
    w=sum(d.textlength(c,font=f)+sp for c in t)-sp
    if anchor=='c':x-=w/2
    if anchor=='r':x-=w
    for c in t:d.text((x,y),c,font=f,fill=fill);x+=d.textlength(c,font=f)+sp
    return w
def mk(name,items,rule=None):
    im=Image.new('RGBA',(1920,1080),(255,250,240,0));d=ImageDraw.Draw(im)
    for it in items: line(d,*it)
    if rule:d.rectangle(rule,fill=(255,250,240,190))
    a=im.split()[3];sh=a.filter(ImageFilter.GaussianBlur(9)).point(lambda v:min(255,int(v*1.1)));o=Image.new('RGBA',im.size,(0,0,0,0));o.putalpha(sh.point(lambda v:int(v*.55)));o=Image.alpha_composite(o,im);o.save(f'ti/{name}.png')
mk('t1',[(960,204,'北纬四十九度',F('L',104),34,'c'),(960,372,'从阿尔泰的雪山，到呼伦贝尔的草原',F('R',31),9,'c')])
def lab(n,a,b,y=774): mk(n,[(150,y,a,F('M',50),12),(152,y+76,b,F('R',25),5)],(122,y+10,124,y+108))
lab('t2','友谊峰','阿尔泰山　北纬 49°09′',216)
lab('t3','阿克库勒湖','雪线之下，秋色正浓')
lab('t4','喀纳斯湖','阿尔泰的九月，泰加林一夜金黄')
mk('t5',[(960,330,'风从雪山出发，沿着同一条纬线',F('L',46),12,'c'),(960,410,'向东，两千四百公里',F('L',46),12,'c')])
lab('t6','莫日格勒河','呼伦贝尔草原　北纬 49°35′')
mk('t7',[(130,206,'在这里，',F('R',46),12),(130,280,'看得见风的样子',F('R',46),12)])
mk('t9',[(960,330,'雪山与草原，共一片星空',F('R',62),18,'c'),(960,446,'送给新疆的朋友',F('M',34),12,'c')])
mk('t10',[(960,985,'地形与地表取自真实高程数据及卫星影像　Contains modified Copernicus Sentinel data 2022, 2024',F('R',18),1,'c',(200,200,205,235))])
C=Image.new('RGB',(1920,2160),(70,90,110))
for i,n in enumerate(['t1','t2','t3','t4','t5','t6','t9','t10']):
    m=Image.open(f'ti/{n}.png').resize((960,540));C.paste(m,((i%2)*960,i//2*540),m)
C.save('q4.png')
