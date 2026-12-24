# 阿拉伯语 + 英语字幕。英文居左，阿文居右（从右往左排）
from PIL import Image,ImageDraw,ImageFont,ImageFilter
import os
os.makedirs('ti',exist_ok=True)
A=lambda s,b=False:ImageFont.truetype('f1/package/'+('700Bold/Amiri_700Bold.ttf' if b else '400Regular/Amiri_400Regular.ttf'),s,layout_engine=ImageFont.Layout.RAQM)
def E(s,w='M'):
    n={'L':'300Light/CormorantGaramond_300Light','M':'500Medium/CormorantGaramond_500Medium','S':'600SemiBold/CormorantGaramond_600SemiBold'}[w];return ImageFont.truetype(f'f2/package/{n}.ttf',s)
W=(255,250,240,255)
def ar(d,x,y,t,f,an='r',fill=W): d.text((x,y),t,font=f,fill=fill,anchor={'l':'ls','r':'rs','c':'ms'}[an],direction='rtl',language='ar',features=['kern','liga'])
def en(d,x,y,t,f,sp=1.5,an='l',fill=W):
    w=sum(d.textlength(c,font=f,features=['lnum'])+sp for c in t)-sp
    x-=w/2 if an=='c' else w if an=='r' else 0
    for c in t:d.text((x,y),c,font=f,fill=fill,anchor='ls',features=['lnum']);x+=d.textlength(c,font=f,features=['lnum'])+sp
def out(name,im,glow=()):
    g=Image.new('L',im.size,0);q=ImageDraw.Draw(g)
    for b in glow:q.ellipse(b,fill=125)
    g=g.filter(ImageFilter.GaussianBlur(70));k=Image.new('RGBA',im.size,(0,0,0,0));k.putalpha(g)
    a=im.split()[3];sh=a.filter(ImageFilter.GaussianBlur(8)).point(lambda v:min(255,int(v*1.2)));o=Image.new('RGBA',im.size,(0,0,0,0));o.putalpha(sh.point(lambda v:int(v*.62)))
    Image.alpha_composite(Image.alpha_composite(k,o),im).save(f'ti/{name}.png')
def new():
    im=Image.new('RGBA',(1920,1080),(255,250,240,0));return im,ImageDraw.Draw(im)
def lab(n,a1,a2,e1,e2):
    im,d=new();R=(255,250,240,190)
    en(d,150,832,e1,E(54,'S'),2);en(d,152,876,e2,E(30,'S'),1);d.rectangle((122,788,124,882),fill=R)
    ar(d,1770,832,a1,A(54,True));ar(d,1768,880,a2,A(29));d.rectangle((1796,788,1798,882),fill=R)
    out(n,im,[(0,715,700,960),(1220,715,1920,960)])
im,d=new();ar(d,960,258,'نهر نحو الشمال',A(112),'c');en(d,960,338,'A RIVER RUNS NORTH',E(48,'S'),15,'c')
ar(d,1000,414,'على ضفاف النيل، من النوبة إلى الجيزة',A(30),'l');en(d,920,412,'Along the Nile, from Nubia to Giza',E(31,'S'),1.5,'r');out('t1',im)
lab('t2','معبد أبو سمبل','نُقل كتلاً إلى أرض أعلى عند بناء السد','Abu Simbel','Cut into blocks and moved uphill for the dam')
lab('t3','السد العالي في أسوان','الطول ٣٨٣٠ متراً، والارتفاع ١١١ متراً','Aswan High Dam','3,830 m long, 111 m high')
im,d=new();ar(d,1770,232,'نهر النيل',A(56,True));en(d,1770,304,'The Nile',E(46,'S'),2,'r');ar(d,1768,356,'الفلوكات عند الغروب، الأقصر',A(28));en(d,1768,396,'Feluccas at sunset, Luxor',E(28,'S'),1,'r');d.rectangle((1796,190,1798,402),fill=(255,250,240,190));out('t4',im)
lab('t5','معبد الكرنك','بهو الأعمدة الكبير، ١٣٤ عموداً','Karnak Temple','Great Hypostyle Hall, 134 columns')
im,d=new()
for i,t in enumerate(('The sun rises over the east bank','and lights the western hills')):en(d,150,826+i*54,t,E(44,'S'),1.5)
for i,t in enumerate(('تشرق الشمس من الضفة الشرقية','فتضيء جبال الغرب')):ar(d,1770,826+i*56,t,A(42))
d.rectangle((122,788,124,890),fill=(255,250,240,190));d.rectangle((1796,788,1798,890),fill=(255,250,240,190));out('t6',im,[(0,715,760,960),(1220,715,1920,960)])
lab('t7','أهرامات الجيزة','من اليمين إلى اليسار: خوفو، خفرع، منقرع','The Pyramids of Giza','Left to right: Menkaure, Khafre, Khufu')
lab('t8','أبو الهول','وجهه إلى الشرق، يستقبل كل شروق','The Great Sphinx','Facing due east, meeting every sunrise')
im,d=new();ar(d,560,430,'النهر يمضي شمالاً، والنجوم باقية',A(60),'c');en(d,560,506,'The river flows north. The stars remain.',E(42,'S'),2,'c');out('t9',im)
G=(205,205,210,240)
im,d=new();en(d,960,992,'Terrain from real elevation data and satellite imagery. Monuments are digital reconstructions. Contains modified Copernicus Sentinel data 2022, 2024.',E(22,'S'),.6,'c',G);ar(d,960,1030,'التضاريس من بيانات ارتفاع حقيقية وصور أقمار صناعية، والمعالم إعادة بناء رقمية',A(21),'c',G);out('t10',im)
