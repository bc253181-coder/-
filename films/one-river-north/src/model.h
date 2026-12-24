// ---- SDF 基元
static inline F mx(F a,F b){return a>b?a:b;}
static inline F bx(V p,V b,F r=0){V q(fabsf(p.x)-b.x+r,fabsf(p.y)-b.y+r,fabsf(p.z)-b.z+r);V m(mx(q.x,0),mx(q.y,0),mx(q.z,0));return len(m)+min(mx(q.x,mx(q.y,q.z)),0.f)-r;}
static inline F el(V p,V r){V a(p.x/r.x,p.y/r.y,p.z/r.z);F k=len(a);V b(a.x/r.x,a.y/r.y,a.z/r.z);F l=len(b);return l<1e-6f?-min(r.x,min(r.y,r.z)):k*(k-1)/l;}
static inline F cp(V p,V a,V b,F r0,F r1){V pa=p-a,ba=b-a;F h=cl(dot(pa,ba)/dot(ba,ba));return len(pa-ba*h)-mix(r0,r1,h);}
static inline F su(F a,F b,F k){F h=mx(k-fabsf(a-b),0)/k;return min(a,b)-h*h*k*.25f;}
static inline F sx(F a,F b,F k){return -su(-a,-b,k);}
static F fbm2(F x,F y){return n2(x,y);}
struct Grid{int a=0,b=0,c=0;V o;F h=1;vector<F>d;V hi;
 template<class Fn>void bake(V lo,V up,F s,Fn f){o=lo;hi=up;h=s;a=(up.x-lo.x)/s+1;b=(up.y-lo.y)/s+1;c=(up.z-lo.z)/s+1;d.resize((size_t)a*b*c);
#pragma omp parallel for schedule(dynamic,2)
  for(int k=0;k<c;k++)for(int j=0;j<b;j++)for(int i=0;i<a;i++)d[((size_t)k*b+j)*a+i]=f(V(lo.x+i*s,lo.y+j*s,lo.z+k*s));}
 F at(V p)const{V q(cl(p.x,o.x+.001f,hi.x-h*1.01f),cl(p.y,o.y+.001f,hi.y-h*1.01f),cl(p.z,o.z+.001f,hi.z-h*1.01f));F e=len(p-q);if(e>1.5f)return e+.05f;F u=(q.x-o.x)/h,v=(q.y-o.y)/h,w=(q.z-o.z)/h;int i=min((int)u,a-2),j=min((int)v,b-2),k=min((int)w,c-2);u-=i;v-=j;w-=k;const F*r=&d[((size_t)k*b+j)*a+i];size_t A=a,B=(size_t)a*b;F D=mix(mix(mix(r[0],r[1],u),mix(r[A],r[A+1],u),v),mix(mix(r[B],r[B+1],u),mix(r[B+A],r[B+A+1],u),v),w);return e>0?mx(D-e,e+.02f):D;}};
Grid gSph,gCol,gColB,gHead;F sph(V p){if(p.x>9.2f&&p.x<17.8f&&fabsf(p.y)<6.1f&&p.z>12.6f&&p.z<20.5f)return gHead.at(p);return gSph.at(p);}vector<uint8_t>GL;
F glyph(F u,F v,int seed,bool fig=false){int i=floorf(u),j=floorf(v);F fu=u-i,fv=v-j;int id=h01(i,j,seed)*(fig?63.9f:191.9f);if(fig)id+=192;int gx=id%16,gy=id/16;F x=gx*64+cl(fu,.02f,.98f)*63,y=gy*64+(1-cl(fv,.02f,.98f))*63;int X=x,Y=y;F a=x-X,b=y-Y;int X1=min(X+1,1023),Y1=min(Y+1,1023);return mix(mix((F)GL[Y*1024+X],(F)GL[Y*1024+X1],a),mix((F)GL[Y1*1024+X],(F)GL[Y1*1024+X1],a),b)/255;}
// ---- 狮身人面像（面朝 +x，即正东）
F sphinxS(V p){V q(p.x,fabsf(p.y),p.z);F er;{F z=p.z;F w=z+1.1f*n2(p.x*.008f,p.y*.011f+.3f);F st=n2(.37f,w*.034f)*.8f+n2(.71f,w*.09f)*.42f;F at=.55f+.8f*cl(.5f+n2(p.x*.013f+.2f,p.y*.02f+z*.01f));er=.62f*st*at+.30f*n2(p.x*.02f+p.y*.026f,z*.03f)+.16f*n2(p.x*.07f+z*.03f,p.y*.07f+z*.06f);}
 F body=bx(q-V(-8,0,5.2f),V(23,5.1f,6.9f),3.4f);body=su(body,el(q-V(-8,0,10.6f),V(22,3.8f,2.4f)),2);
 F chest=el(q-V(10.5f,0,7.2f),V(6.8f,5.2f,7.8f));F sho=el(q-V(9.f,5.6f,4.6f),V(6.6f,2.9f,5.2f));
 F hau=el(q-V(-23,5.9f,4.6f),V(9.5f,3.7f,6.3f));F rump=el(q-V(-28,0,6.2f),V(6.5f,6.8f,6.4f));
 F d=su(su(su(su(body,chest,2.5f),sho,1.6f),hau,1.8f),rump,2.f);
 F neck=cp(q,V(11.f,0,10.5f),V(12.6f,0,15),4.3f,3.2f);d=su(d,neck,1.6f);d+=er*ss(3.2f,5.5f,p.z)*.95f*(p.z<14.2f?1:.0f);
 // 前爪 / 后爪（修复砌石）
 F paw=bx(q-V(22.5f,5.4f,1.9f),V(14.0f,2.25f,2.1f),1.1f);paw=su(paw,el(q-V(33.6f,5.4f,1.9f),V(3.4f,2.6f,2.35f)),.8f);
 for(int k=-1;k<=1;k++){F y=5.4f+k*1.02f;V a(34.1f,y,4.36f),b(36.1f,y,3.55f),c(36.95f,y,2.2f),e(36.9f,y,.6f);F g=min(cp(q,a,b,.03f,.12f),min(cp(q,b,c,.12f,.14f),cp(q,c,e,.14f,.13f)));paw=sx(paw,-g,.35f);}
 F hp=bx(q-V(-14.5f,8.6f,1.2f),V(8.5f,1.5f,1.4f),.9f);F mas=min(paw,hp);mas=su(mas,bx(q-V(4,6.1f,1.6f),V(24,1.4f,1.7f),.7f),.7f);
 F cr=p.z/.62f;F jz=fabsf(cr-floorf(cr)-.5f);mas+=ss(.44f,.5f,jz)*.07f;d=su(d,mas,.5f);
 // 梦碑
 d=min(d,bx(q-V(17.6f,0,1.8f),V(.35f,1.1f,1.9f),.1f));
 // 头：nemes 头巾
 V h=p-V(13.2f,0,0);V a(h.x,fabsf(h.y),h.z);F z=p.z;F flare=mix(5.35f,2.85f,ss(13.6f,19.2f,z));F nem=bx(V(h.x+1.2f,a.y,z-16.7f),V(2.4f,flare,3.5f),1.0f);nem=sx(nem,el(V(h.x+.4f,a.y,z-15.2f),V(4.9f,5.9f,5.2f)),.6f);
 F top=el(V(h.x+.2f,a.y,z-17.9f),V(3.5f,3.05f,2.35f));nem=su(nem,top,.8f);
 F lap=bx(V(h.x-.75f,a.y-2.75f,z-14.3f),V(.95f,1.25f,2.0f),.6f);nem=su(nem,lap,1.7f);
 F pl=sinf(z*10.5f+a.y*1.0f);nem+=.055f*pl*ss(1.9f,2.7f,a.y)*(z<19?1:0)*cl(.6f+n2(p.x*.03f,z*.04f));
 F f=el(V(h.x-1.35f,a.y,z-16.35f),V(2.35f,2.36f,2.95f));f=su(f,el(V(h.x-1.9f,a.y,z-14.6f),V(1.75f,1.75f,1.35f)),.8f); // 脸/下巴
 f=su(f,el(V(h.x-2.75f,a.y-1.05f,z-15.75f),V(.85f,.75f,.85f)),.6f); // 颧
 F brow=cp(V(h.x,a.y,z),V(3.50f,.50f,17.66f),V(2.98f,1.78f,17.60f),.15f,.11f);f=su(f,brow,.40f);
 F band=mx(el(V(h.x-.5f,a.y,z-18.2f),V(3.15f,2.75f,2.2f)),fabsf(z-18.25f)-.36f);nem=su(nem,band,.2f);
 f=sx(f,-el(V(h.x-3.80f,a.y-1.04f,z-17.08f),V(.50f,.74f,.42f)),.28f); // 眼窝
 {V eb(h.x-3.06f,a.y-1.08f,z-17.02f);F ball=el(eb,V(.44f,.60f,.36f));F yy=(a.y-1.08f)/.62f;F up=17.02f+.25f*(1-yy*yy),lo=17.02f-.17f*(1-yy*yy*.8f);F lid=mx(el(eb,V(.52f,.68f,.44f)),-mx(z-up,lo-z));f=su(f,ball,.05f);f=su(f,lid,.06f);}
 f=su(f,bx(V(h.x-3.52f,a.y,z-16.45f),V(.24f,.40f,.62f),.2f),.45f);f=mx(f,-el(V(h.x-4.08f,a.y,z-16.15f),V(.40f,.60f,.50f))); // 残鼻
 f=su(f,el(V(h.x-3.50f,a.y-.25f,z-15.28f),V(.32f,.86f,.20f)),.16f);f=su(f,el(V(h.x-3.42f,a.y-.2f,z-14.93f),V(.34f,.74f,.24f)),.16f);f+=.09f*expf(-powf((z-15.10f+.05f*a.y*a.y*-1)/.07f,2))*ss(1.25f,.9f,a.y)*(h.x>2.8f?1:0);
 F ear=el(V(h.x-1.45f,a.y-2.52f,z-16.75f),V(.40f,.52f,1.05f));ear=mx(ear,-el(V(h.x-1.80f,a.y-2.66f,z-16.85f),V(.22f,.26f,.62f)));f=su(f,ear,.15f);
 F hd=su(nem,f,.25f);hd+=.07f*n2(p.x*.03f+p.y*.05f,z*.05f)+.05f*sinf(z*3.1f+n2(p.x*.01f,p.y*.01f)*5)*(z<17?1:.4f);
 return su(d,hd,.7f);}
// ---- 拉美西斯二世坐像（面朝 +x，总高约 20.5m）
F colossS(V p,bool br){V q(p.x,fabsf(p.y),p.z);
 F th=bx(q-V(-1.6f,0,3.5f),V(2.9f,3.1f,3.7f),.12f);th=min(th,bx(q-V(-3.2f,0,6.5f),V(1.6f,2.3f,6.5f),.2f));F base=bx(q-V(1.5f,0,-.2f),V(5.6f,3.6f,1.f),.08f);
 F leg=cp(q,V(3.55f,1.45f,1.2f),V(3.75f,1.45f,4.2f),.78f,1.06f);leg=su(leg,cp(q,V(3.75f,1.45f,4.2f),V(3.7f,1.45f,6.6f),1.06f,1.0f),.5f);leg=su(leg,el(q-V(4.05f,1.45f,6.85f),V(.92f,.98f,.86f)),.45f);
 F foot=bx(q-V(4.7f,1.45f,1.15f),V(1.75f,.72f,.42f),.38f);leg=su(leg,foot,.5f);
 F thigh=cp(q,V(0,1.55f,7.4f),V(3.7f,1.45f,7.05f),1.35f,1.08f);thigh=su(thigh,bx(q-V(1.4f,0,7.25f),V(2.5f,1.9f,.95f),.5f),.5f);
 F tor=cp(q,V(-.55f,0,7.8f),V(-.35f,0,9.6f),1.85f,1.75f);tor=su(tor,el(q-V(-.35f,0,11.6f),V(1.65f,2.75f,1.75f)),1.1f);tor=su(tor,el(q-V(.35f,1.15f,11.7f),V(1.05f,1.25f,.85f)),.5f);tor=su(tor,el(q-V(-.45f,2.75f,12.35f),V(1.05f,1.0f,.95f)),.8f);
 F arm=cp(q,V(-.4f,3.05f,12.1f),V(-.15f,2.95f,9.0f),.80f,.66f);arm=su(arm,cp(q,V(-.1f,2.85f,8.9f),V(3.0f,1.75f,8.35f),.62f,.45f),.35f);arm=su(arm,bx(q-V(3.6f,1.55f,8.2f),V(.95f,.55f,.22f),.18f),.25f);
 F d=su(su(th,leg,.2f),thigh,.5f);d=su(d,tor,.6f);d=su(d,arm,.35f);
 if(!br){F z=p.z;V h(p.x-.25f,q.y,z);F fl=mix(2.55f,1.55f,ss(12.6f,16.9f,z));F ne=bx(V(h.x+.55f,h.y,z-14.75f),V(1.05f,fl,2.05f),.5f);ne=su(ne,el(V(h.x+.15f,h.y,z-16.0f),V(1.6f,1.68f,1.25f)),.4f);ne=su(ne,bx(V(h.x-.75f,h.y-1.42f,z-12.6f),V(.35f,.58f,1.25f),.25f),.35f);ne+=.035f*sinf(z*15)*ss(1.05f,1.4f,h.y);
  F f=el(V(h.x-.75f,h.y,z-14.95f),V(1.28f,1.18f,1.62f));f=su(f,el(V(h.x-1.0f,h.y,z-13.95f),V(.95f,.92f,.65f)),.4f);f=su(f,el(V(h.x-1.5f,h.y-.55f,z-14.65f),V(.42f,.38f,.42f)),.3f);
  f=su(f,cp(V(h.x,h.y,z),V(2.02f,.22f,15.58f),V(1.70f,.90f,15.53f),.09f,.06f),.12f);f=sx(f,-el(V(h.x-2.05f,h.y-.52f,z-15.27f),V(.26f,.34f,.18f)),.10f);f=su(f,el(V(h.x-1.72f,h.y-.52f,z-15.27f),V(.17f,.27f,.13f)),.05f);
  f=su(f,cp(V(h.x,h.y,z),V(1.98f,0,15.45f),V(2.30f,0,14.78f),.12f,.21f),.12f);f=su(f,el(V(h.x-1.98f,h.y-.1f,z-14.38f),V(.20f,.40f,.09f)),.06f);f=su(f,el(V(h.x-1.93f,h.y-.1f,z-14.18f),V(.20f,.36f,.10f)),.06f);
  F ear=el(V(h.x-.45f,h.y-1.28f,z-15.05f),V(.20f,.22f,.48f));f=su(f,ear,.1f);F beard=bx(V(h.x-1.45f,h.y,z-12.75f),V(.30f,.36f,.95f),.1f);F ur=cp(V(h.x,h.y,z),V(1.75f,0,16.25f),V(1.95f,0,17.05f),.16f,.17f);
  F rc=hypotf(h.x+.05f,h.y);F cr=mx(rc-mix(1.45f,1.85f,ss(16.7f,18.9f,z)),fabsf(z-17.7f)-1.15f)-.05f;cr=min(cr,cp(V(h.x,h.y,z),V(0,0,18.6f),V(-.1f,0,20.0f),1.12f,.62f));cr=min(cr,el(V(h.x+.1f,h.y,z-20.45f),V(.52f,.52f,.45f)));
  F hd=min(su(su(ne,f,.12f),ur,.1f),min(beard,cr));d=su(d,hd,.35f);}
 else {F cut=(p.z-8.0f-.5f*n2(p.x*.03f+.3f,p.y*.035f)-.25f*n2(p.x*.09f,p.y*.09f)+.18f*p.y)*.85f;d=sx(d,cut,.25f);}
 // 两腿间与旁侧的王室小像
 auto fig=[&](V c,F s){V r=(p-c)/s;F g=cp(r,V(0,0,.3f),V(0,0,1.9f),.42f,.46f);g=su(g,el(r-V(0,0,2.35f),V(.42f,.62f,.5f)),.3f);g=su(g,el(r-V(.05f,0,3.15f),V(.36f,.36f,.42f)),.12f);g=min(g,bx(r-V(-.05f,0,3.75f),V(.28f,.32f,.32f),.08f));return g*s;};
 d=min(d,fig(V(4.6f,0,.8f),.85f));d=min(d,fig(V(3.6f,3.05f,.8f),1.35f));d=min(d,fig(V(3.6f,-3.05f,.8f),1.35f));
 return d+.03f*n2(p.x*.05f+p.y*.03f,p.z*.05f);}
static thread_local F LOD=0;
F pyr(V p,F b,F h,F co,F trunc,F cas){F L=sqrtf(b*b+h*h);F q=mx(fabsf(p.x),fabsf(p.y));F d=(q*h+p.z*b-b*h)/L;if(d>5)return d-2.4f;F k=p.z/co;int c=floorf(k);F fr=k-c;F al=fabsf(p.x)>fabsf(p.y)?p.y:p.x;F bl=co*1.35f;int i=floorf(al/bl+h01(c,1,9));F rn=h01(i,c,17);F wr=n2(al*.0021f,p.z*.0021f);
 F ds=d-fr*co*b/L-(rn-.5f)*.34f+ (rn>.985f?.55f:0)+wr*1.1f+.35f;{F q=ss(co*.44f,co*.17f,LOD);ds=mix(d+.10f*b/h*0+wr*1.1f+.1f,ds,q);}
 if(cas>0){F e=cas+ 6.f*n2(al*.006f+.2f,p.z*.004f)+3.f*n2(al*.03f,.4f);if(p.z>e)ds=d-1.1f+.16f*n2(al*.05f,p.z*.05f)*ss(3,1,LOD);}
 return mx(ds,p.z-trunc);}
struct PY{V c;F b,h,co,tr,cas;};
vector<PY> PYR;
F pyrs(V p){F m=1e9;for(auto&q:PYR){V r=p-q.c;F bd=mx(mx(fabsf(r.x),fabsf(r.y))-q.b,0);if(bd>40){m=min(m,bd);continue;}m=min(m,pyr(r,q.b,q.h,q.co,q.tr,q.cas));}return m;}
// ---- 卡纳克大柱厅：x 为中轴
F karnak(V p){F ay=fabsf(p.y);F d=p.z;
 {F X=p.x-7.4f*cl(roundf(p.x/7.4f),-6,6);F y=ay-4.75f;F r=hypotf(X,y);F z=p.z;F R=z<1.0f?2.35f:mix(1.62f,1.78f,ss(1.f,5.f,z))-.16f*ss(8,17,z);F bell=1.55f+1.35f*powf(cl((z-17.2f)/3.0f),1.9f);if(z>17.2f)R=bell;R+=.05f*((z>16.1f&&z<17.1f)?sinf(z*19):0);F c=mx(r-R,z-20.2f)*.86f;c=min(c,bx(V(X,y,z-21.0f),V(1.25f,1.25f,.85f),.04f));d=min(d,c);
  F ar=bx(V(p.x,y,p.z-22.9f),V(46.f,1.2f,1.05f),.05f);d=min(d,ar);}
 if(ay>8){F y=ay-10.9f;F k=mx(roundf(y/5.5f),0);k=min(k,6.f);y-=k*5.5f;F X=p.x-5.4f*cl(roundf(p.x/5.4f),-8,8);F r=hypotf(X,y);F z=p.z;F R=z<.8f?1.85f:mix(1.22f,1.40f,ss(.8f,4.f,z))-.12f*ss(6,11,z);if(z>10.8f)R=1.24f+.30f*sinf(cl((z-10.8f)/2.9f)*2.6f);F c=mx(r-R,z-13.6f)*.9f;c=min(c,bx(V(X,y,z-14.2f),V(1.05f,1.05f,.65f),.04f));d=min(d,c);
  F ar=bx(V(k<1?p.x:X,y,p.z-15.75f),V(k<1?45.f:1.0f,k<1?1.0f:2.9f,.95f),.05f);if(k>=1)ar=bx(V(X,ay-10.9f-19.f,p.z-15.75f),V(1.0f,17.5f,.95f),.05f);d=min(d,ar);
  if(k<1){F xg=p.x-5.4f*cl(roundf(p.x/5.4f),-8,8);F pier=bx(V(xg,y,p.z-19.2f),V(.75f,.8f,2.6f),.03f);d=min(d,pier);}}
 F wall=bx(V(p.x,ay-49.5f,p.z-8),V(46.f,1.5f,9.5f+1.5f*n2(p.x*.004f,.2f)),.1f);{F jb=bx(V(p.x+78,ay-3.6f,p.z-10),V(3.6f,1.7f,10.5f),.1f);wall=min(wall,jb);F q=p.z*.075f;F py=bx(V(p.x+78,ay-26,p.z-13),V(5.5f-q,21.8f-q*.6f,14.5f),.2f)*.95f;F cor=bx(V(p.x+78,ay-26,p.z-28.2f),V(4.6f,20.8f,.9f),.3f);py=min(py,cor);py=min(py,bx(V(p.x+78,p.y,p.z-19.6f),V(3.8f,5.f,2.0f),.2f));wall=min(wall,py);F ob=bx(V(p.x+62,ay-9.5f,p.z-10),V(1.05f-p.z*.022f,1.05f-p.z*.022f,10.5f),.05f);wall=min(wall,ob);}return min(d,wall);}
static thread_local F KB=0;
F karBump(V p){F ay=fabsf(p.y);if(p.z<.1f)return .02f*n2(p.x*.05f,p.y*.05f);F X,y,R0;int sd;if(ay<8){int i=roundf(p.x/7.4f);X=p.x-7.4f*i;y=ay-4.75f;R0=1.7f;sd=i*7+(p.y>0?3:0);}else{F k=min(mx(roundf((ay-10.9f)/5.5f),0),6.f);int i=roundf(p.x/5.4f);X=p.x-5.4f*i;y=ay-10.9f-k*5.5f;R0=1.3f;sd=i*11+(int)k*5+(p.y>0?1:0)+100;}
 F r=hypotf(X,y);F u,v=p.z;if(r<R0*1.7f)u=atan2f(y,X)*R0;else u=fabsf(X)>1.0f?p.y:p.x;
 F z=p.z;F b=0;if(r<R0*1.7f){F H=ay<8?16.f:10.5f;if(z>1.4f&&z<H){F t=(z-1.4f);F cyc=ay<8?5.4f:3.9f;F fz=t/cyc;int k=floorf(fz);F lz=(fz-k)*cyc;F bw=.95f;F rh=(cyc-bw)*.5f;if(lz<bw)b=glyph(u/.55f,lz/(bw*.5f),sd*31+k);else{F y2=(lz-bw)/rh;b=1.25f*ss(.20f,.65f,glyph(u/(rh*.86f),y2,sd*17+k*3,true));if(fabsf(y2-1)<.018f)b=1;}if(lz<.05f||fabsf(lz-bw)<.045f)b=1;}
   else if(z>H+1.2f){F a=atan2f(y,X);b=.6f*ss(.75f,1.f,fabsf(sinf(a*8)))*ss(20,18,z);}}
 else if(z>13)b=glyph(u/.9f,(z-roundf(z))+.5f,sd+555);
 F j=0;if(z>1){F fz=z/1.45f;j=ss(.475f,.5f,fabsf(fz-floorf(fz)-.5f));}
 KB=b;return -.10f*b-.05f*j+.05f*n2(u*.03f+sd*.1f,z*.03f)+.02f*n2(u*.15f,z*.15f);}
// ---- 阿布辛贝勒：正面朝 +x，z=0 为台基地面
F abuS(V p,V&q0){F y=p.y,z=p.z;F fx=-.10f*z; // 立面后倾
 F n=n2(y*.0022f+.1f,z*.0022f+p.x*.001f)*7+n2(y*.009f,z*.009f+p.x*.004f)*1.8f+1.6f*n2(.37f,z*.022f+n2(y*.004f,.2f)*.05f)+.5f*n2(.2f,z*.08f+y*.002f);
 F mnd=el(V(p.x+62,y-4,z+6),V(66,74,57));mnd=mx(mnd-n*.8f,-1e9f); // 山体
 F hw=mix(19.0f,16.4f,cl(z/32));F rec=mx(mx(fabsf(y)-hw-1.6f,z-34.5f),-(p.x-fx+3.0f)); // 立面凹槽
 F d=mx(mnd*.8f,-rec);F fac=mx(mx(p.x-fx+3.0f,fabsf(y)-hw-1.7f),mx(z-32.f,-(p.x+20)));
 F cor=fac;if(z>26.5f){F c=mx(mx(p.x-fx+3.0f-1.35f*powf(cl((z-28.2f)/2.2f),1.7f),fabsf(y)-hw-.6f),mx(z-30.4f,28.2f-z));c=mx(c,-(p.x+20));cor=min(cor,c);F tor=hypotf(p.x-fx+2.85f,z-27.9f)-.36f;tor=mx(tor,fabsf(y)-hw-.3f);cor=min(cor,tor);
  F yb=y-1.62f*roundf(y/1.62f);if(fabsf(y)<hw-.4f){F b=el(V(p.x-fx+2.9f,yb,z-31.2f),V(.62f,.52f,.85f));b=su(b,el(V(p.x-fx+2.65f,yb,z-32.15f),V(.42f,.36f,.4f)),.2f);b=min(b,cp(V(p.x-fx,fabsf(yb),z),V(-2.6f,.40f,31.2f),V(-2.35f,.42f,32.3f),.14f,.12f));cor=min(cor,b);}}
 d=min(d,cor);
 F door=mx(mx(fabsf(y)-1.75f,z-9.2f),-(p.x+26));d=mx(d,-mx(door,p.x-9));F fr=mx(mx(fabsf(y)-2.9f,z-11.f),mx(p.x-fx+2.3f,-(p.x+9)));fr=mx(fr,-mx(door,p.x-9));d=min(d,fr);
 F ni=mx(mx(fabsf(y)-1.8f,fabsf(z-16.f)-3.6f),-(p.x-fx+4.6f));d=mx(d,-mx(ni,p.x-fx+2));{V r(p.x-fx+3.3f,y,z-12.6f);F g=cp(r,V(0,0,.4f),V(0,0,3.6f),.55f,.62f);g=su(g,el(r-V(0,0,4.1f),V(.5f,.95f,.6f)),.3f);g=min(g,el(r-V(.1f,0,5.2f),V(.5f,.42f,.52f)));g=min(g,mx(hypotf(r.y,r.z-6.35f)-.72f,fabsf(r.x)-.2f));d=min(d,g);}
 F ped=bx(V(p.x-1.5f,fabsf(y)-10.8f,z-.6f),V(6.8f,8.2f,.9f),.08f);d=min(d,ped);
 return d;}
F abu(V p){V t;F d=p.z+.15f*n2(p.x*.01f,p.y*.01f);if(p.x<14)d=min(d,abuS(p,t));else d=min(d,p.x-10);F ay=fabsf(p.y);if(ay<22&&p.x<12&&p.z<25)for(int k=0;k<4;k++){const F cy[4]={-14.7f,-7.1f,7.1f,14.7f};V q=p-V(-1.0f,cy[k],1.4f);d=min(d,k==1?gColB.at(q):gCol.at(q));}else d=min(d,mx(mx(ay-20.5f,p.x-10.5f),p.z-23.5f)>.5f?mx(mx(ay-20.5f,p.x-10.5f),p.z-23.5f):.5f);
 {V r=p-V(8.6f,-7.6f,1.0f);if(len(r)<9){F b=bx(V(r.x*.86f+r.z*.5f,r.y+.5f,r.z*.86f-r.x*.5f),V(1.7f,1.9f,1.4f),.5f)+.3f*n2(p.y*.04f,p.x*.04f);b=min(b,el(r-V(1.0f,3.4f,-.2f),V(1.3f,1.1f,1.2f))+.2f*n2(p.x*.06f,p.z*.06f));b=min(b,bx(r-V(-1.2f,-3.6f,-.3f),V(1.1f,1.3f,.9f),.3f));d=min(d,b);}}
 return d;}
F abuBump(V p){F fx=-.10f*p.z;F b=0;if(fabsf(p.y)<18.5f&&p.z>1.5f&&p.x<fx-1.5f&&p.x>fx-3.4f){if(p.z>22.2f&&p.z<27.2f)b=glyph(p.y/1.55f,(p.z-22.2f)/1.66f,77);else if(fabsf(p.y)<4.4f&&p.z<22&&!(fabsf(p.y)<1.9f&&p.z>12))b=glyph(p.y/.9f,p.z/.9f,71);else if(p.z>28.4f&&p.z<30.2f)b=.8f*glyph(p.y/1.2f,(p.z-28.4f)/1.8f,79);}
 KB=b;return -.13f*b+.06f*n2(p.y*.03f+p.x*.03f,p.z*.03f)+.02f*n2(p.y*.14f,p.z*.14f+p.x*.1f);}
// ---- 大坝友谊塔（莲花）高 72m
F lotus(V p){F d=1e9;for(int i=0;i<5;i++){F a=i*2*PI/5+.3f;F c=cosf(a),s=sinf(a);V q(p.x*c+p.y*s,-p.x*s+p.y*c,p.z);F z=p.z;F r=10.5f-5.5f*ss(0,34,z)+6.5f*ss(34,74,z);F w=mix(4.6f,3.0f,ss(0,40,z))*(1-ss(52,74,z)*.93f);F e=bx(V(q.x-r,q.y,z-36),V(1.15f,w,37),.3f);d=min(d,e);}
 d=min(d,mx(fabsf(hypotf(p.x,p.y)-7.2f)-1.6f,fabsf(p.z-66)-1.2f));d=min(d,bx(p-V(0,0,.5f),V(26,26,1.2f),.2f));return d*.8f;}
void bakeAll(string s){if(s=="s3"||s=="s7"||s=="s8"||s=="s9"){gHead.bake(V(9,-6.3f,12.4f),V(18,6.3f,20.7f),.048f,[](V p){return sphinxS(p);});gSph.bake(V(-37.5f,-13,-.6f),V(38.5f,13,22),.13f,[](V p){return sphinxS(p);});}
 if(s=="s6"||s=="s2"){gCol.bake(V(-6,-6,-1.6f),V(8,6,21.6f),.065f,[](V p){return colossS(p,false);});gColB.bake(V(-6,-6,-1.6f),V(8,6,21.6f),.065f,[](V p){return colossS(p,true);});}
 GL.resize(1024*1024);FILE*f=fopen("geo/glyph.raw","rb");if(!f||fread(GL.data(),1,GL.size(),f)!=GL.size())exit(3);fclose(f);}
