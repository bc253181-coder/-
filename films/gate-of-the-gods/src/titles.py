# 阿拉伯语 + 英语字幕：英文居左，阿文居右（从右往左排）；楔形文字 KÁ.DINGIR.RA.KI 为"巴比伦"的古写
from PIL import Image,ImageDraw,ImageFont,ImageFilter
import os,sys
os.makedirs('ti',exist_ok=True)
A=lambda s,b=False:ImageFont.truetype('f1/package/'+('700Bold/Amiri_700Bold.ttf' if b else '400Regular/Amiri_400Regular.ttf'),s,layout_engine=ImageFont.Layout.RAQM)
def E(s,w='M'):
    n={'L':'300Light/CormorantGaramond_300Light','M':'500Medium/CormorantGaramond_500Medium','S':'600SemiBold/CormorantGaramond_600SemiBold'}[w];return ImageFont.truetype(f'f2/package/{n}.ttf',s)
import glob
K=lambda s:ImageFont.truetype(glob.glob('fonts/package/400Regular/*.ttf')[0],s)
W=(255,250,240,255);CU='\U0001218D\U0001202D\U0001228F\U000121A0'
def ar(d,x,y,t,f,an='r',fill=W): d.text((x,y),t,font=f,fill=fill,anchor={'l':'ls','r':'rs','c':'ms'}[an],direction='rtl',language='ar',features=['kern','liga'])
def en(d,x,y,t,f,sp=1.5,an='l',fill=W):
    w=sum(d.textlength(c,font=f,features=['lnum'])+sp for c in t)-sp
    x-=w/2 if an=='c' else w if an=='r' else 0
    for c in t:d.text((x,y),c,font=f,fill=fill,anchor='ls',features=['lnum']);x+=d.textlength(c,font=f,features=['lnum'])+sp
def cu(d,x,y,s,fill=W):
    f=K(s);w=[d.textlength(c,font=f) for c in CU];g=s*.18;x-=(sum(w)+g*3)/2
    for c,q in zip(CU,w):d.text((x,y),c,font=f,fill=fill,anchor='ls');x+=q+g
def out(name,im,glow=(),gs=125,bl=70):
    g=Image.new('L',im.size,0);q=ImageDraw.Draw(g)
    for b in glow:q.ellipse(b,fill=gs)
    g=g.filter(ImageFilter.GaussianBlur(bl));k=Image.new('RGBA',im.size,(0,0,0,0));k.putalpha(g)
    a=im.split()[3];sh=a.filter(ImageFilter.GaussianBlur(8)).point(lambda v:min(255,int(v*1.2)));o=Image.new('RGBA',im.size,(0,0,0,0));o.putalpha(sh.point(lambda v:int(v*.62)))
    Image.alpha_composite(Image.alpha_composite(k,o),im).save(f'ti/{name}.png')
def new():
    im=Image.new('RGBA',(1920,1080),(255,250,240,0));return im,ImageDraw.Draw(im)
R=(255,250,240,190)
def lab(n,a1,a2,e1,e2):
    im,d=new();en(d,150,832,e1,E(54,'S'),2);en(d,152,876,e2,E(30,'S'),1);d.rectangle((122,788,124,882),fill=R)
    ar(d,1770,832,a1,A(54,True));ar(d,1768,886,a2,A(29));d.rectangle((1796,788,1798,882),fill=R)
    out(n,im,[(0,700,840,980),(1080,700,1920,980)],165)
im,d=new();X=505;cu(d,X,246,58,(255,250,240,225));ar(d,X,372,'بوابة الآلهة',A(112),'c');en(d,X,444,'GATE OF THE GODS',E(46,'S'),12,'c')
ar(d,X,498,'بابل، نحو عام ٥٧٠ قبل الميلاد',A(29),'c');en(d,X,536,'Babylon, around 570 BC',E(30,'S'),1.5,'c');out('t1',im,[(120,190,890,600)],95,90)
lab('t2','شارع الموكب','أُسود من الآجر المزجج على الجانبين','The Processional Way','Lions in glazed brick on both sides')
lab('t3','بوابة عشتار','بناها نبوخذ نصر الثاني','Ishtar Gate','Built by Nebuchadnezzar II')
lab('t4','قصر نبوخذ نصر الثاني','ساحة قاعة العرش','Palace of Nebuchadnezzar II','The throne-room court')
im,d=new();ar(d,1770,232,'الحدائق المعلقة',A(56,True));en(d,1770,300,'The Hanging Gardens',E(46,'S'),2,'r');ar(d,1768,350,'كما وصفها القدماء، ولم يُعثر على أثر مؤكد لها',A(28));en(d,1768,390,'As ancient writers described them. No confirmed trace has been found.',E(27,'S'),.6,'r');d.rectangle((1796,190,1798,396),fill=R);out('t5',im,[(900,150,1900,430)],80,90)
lab('t6','ماء النهر بين الأشجار','مشهد متخيَّل من الداخل','River water among the trees','Imagined interior')
lab('t7','إيتيمينانكي، برج بابل','سبع طبقات، ونحو ٩٠ متراً بحسب لوح قديم','Etemenanki, the Tower of Babel','Seven tiers, about 90 m according to an ancient tablet')
im,d=new()
for i,t in enumerate(('House of the foundation','of heaven and earth')):en(d,150,826+i*54,t,E(46,'S'),1.5)
for i,t in enumerate(('بيت أساس','السماء والأرض')):ar(d,1770,826+i*56,t,A(46))
d.rectangle((122,788,124,890),fill=R);d.rectangle((1796,788,1798,890),fill=R);out('t8',im,[(0,700,760,980),(1160,700,1920,980)],150)
im,d=new();ar(d,960,262,'بقي الاسم',A(76),'c');en(d,960,346,'The name remains.',E(44,'S'),2,'c');out('t9',im,[(560,150,1360,400)],150,80)
G=(205,205,210,240)
im,d=new();en(d,960,980,'Digital reconstruction. The Hanging Gardens are imagined from ancient accounts. Present-day site from elevation data, satellite imagery and maps.',E(22,'S'),.5,'c',G)
en(d,960,1010,'Map data: Overture Maps, © OpenStreetMap contributors (ODbL). Contains modified Copernicus Sentinel data 2023.',E(22,'S'),.5,'c',G);ar(d,960,1044,'إعادة بناء رقمية. الحدائق المعلقة مشهد متخيَّل وفق روايات القدماء.',A(21),'c',G);out('t10',im)
if len(sys.argv)>1:
    C=Image.new('RGB',(1920,820))
    for i in range(1,10):
        b=Image.new('RGB',(1920,1080));b.paste(Image.open(f'S{i}.png').convert('RGB').resize((1920,804)),(0,138))
        for n in ([i,10] if i==9 else [i]):
            m=Image.open(f'ti/t{n}.png');b.paste(m,(0,0),m)
        p=b.crop((0,138,1920,942)).resize((640,268),3);C.paste(p,((i-1)%3*640,(i-1)//3*276));b.save(f'T{i}.png')
    C.save('sb/storyboard.png')
