#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <cstdint>
#include <omp.h>
using namespace std;
typedef float F;
struct V{F x,y,z;V(F a=0):x(a),y(a),z(a){}V(F a,F b,F c):x(a),y(b),z(c){}};
static inline V operator+(V a,V b){return V(a.x+b.x,a.y+b.y,a.z+b.z);}static inline V operator-(V a,V b){return V(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline V operator*(V a,V b){return V(a.x*b.x,a.y*b.y,a.z*b.z);}static inline V operator*(V a,F b){return V(a.x*b,a.y*b,a.z*b);}static inline V operator*(F b,V a){return a*b;}
static inline V operator/(V a,F b){return a*(1/b);}static inline V&operator+=(V&a,V b){a=a+b;return a;}
static inline F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}static inline V cross(V a,V b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline F len(V a){return sqrtf(dot(a,a));}static inline V norm(V a){return a/len(a);}
static inline V vexp(V a){return V(expf(a.x),expf(a.y),expf(a.z));}
static inline F cl(F x,F a=0,F b=1){return x<a?a:x>b?b:x;}static inline F mix(F a,F b,F t){return a+(b-a)*t;}static inline V mix(V a,V b,F t){return a+(b-a)*t;}
static inline F ss(F a,F b,F x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
static inline uint32_t hs(uint32_t x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;x^=x>>16;return x;}
static inline F h01(int x,int y=0,int s=0){return (hs((uint32_t)x*73856093u^hs((uint32_t)y*19349663u+(uint32_t)s*83492791u))>>8)*(1.f/16777216.f);}
const F PI=3.14159265f;
int WW=1920,HH=804;
//---------------- noise
static vector<F> N2;const int NN=1024; static vector<uint8_t> C3a,C3b;const int CN=128;
F vnoise(F x,F y,int per,int s){int xi=floorf(x),yi=floorf(y);F fx=x-xi,fy=y-yi;fx=fx*fx*fx*(fx*(fx*6-15)+10);fy=fy*fy*fy*(fy*(fy*6-15)+10);
 auto g=[&](int a,int b,F dx,F dy){F an=h01(((a%per)+per)%per,((b%per)+per)%per,s)*2*PI;return cosf(an)*dx+sinf(an)*dy;};
 F X=x-xi,Y=y-yi;return mix(mix(g(xi,yi,X,Y),g(xi+1,yi,X-1,Y),fx),mix(g(xi,yi+1,X,Y-1),g(xi+1,yi+1,X-1,Y-1),fx),fy);}
F p3(F x,F y,F z,int per,int s){int xi=floorf(x),yi=floorf(y),zi=floorf(z);F X=x-xi,Y=y-yi,Z=z-zi;auto q=[](F t){return t*t*t*(t*(t*6-15)+10);};
 auto g=[&](int a,int b,int c){int A=(xi+a)%per,B=(yi+b)%per,C=(zi+c)%per;uint32_t h=hs(A+per*(B+per*C)+s*7919);F u=(h&1023)/511.5f-1,t=((h>>10)&1023)/1023.f*2*PI,r=sqrtf(max(0.f,1-u*u));return r*cosf(t)*(X-a)+r*sinf(t)*(Y-b)+u*(Z-c);};
 F fx=q(X),fy=q(Y),fz=q(Z);return mix(mix(mix(g(0,0,0),g(1,0,0),fx),mix(g(0,1,0),g(1,1,0),fx),fy),mix(mix(g(0,0,1),g(1,0,1),fx),mix(g(0,1,1),g(1,1,1),fx),fy),fz);}
F wor(F x,F y,F z,int per,int s){int xi=floorf(x),yi=floorf(y),zi=floorf(z);F m=9;for(int c=-1;c<2;c++)for(int b=-1;b<2;b++)for(int a=-1;a<2;a++){int A=(xi+a+per)%per,B=(yi+b+per)%per,C=(zi+c+per)%per;int id=A+per*(B+per*C);F dx=xi+a+h01(id,1,s)-x,dy=yi+b+h01(id,2,s)-y,dz=zi+c+h01(id,3,s)-z;m=min(m,dx*dx+dy*dy+dz*dz);}return sqrtf(m);}
void initNoise(){N2.resize(NN*NN);
#pragma omp parallel for
 for(int j=0;j<NN;j++)for(int i=0;i<NN;i++){F a=1,s=0;for(int o=0;o<6;o++){int p=8<<o;s+=a*vnoise(i*(F)p/NN,j*(F)p/NN,p,o);a*=.5;}N2[j*NN+i]=s;}
 C3a.resize(CN*CN*CN);C3b.resize(CN*CN*CN);
#pragma omp parallel for
 for(int k=0;k<CN;k++)for(int j=0;j<CN;j++)for(int i=0;i<CN;i++){F x=i/(F)CN,y=j/(F)CN,z=k/(F)CN;F pf=0,a=1;for(int o=0;o<4;o++){int p=4<<o;pf+=a*p3(x*p,y*p,z*p,p,o);a*=.5;}
  F w=1-(wor(x*4,y*4,z*4,4,1)*.62+wor(x*8,y*8,z*8,8,2)*.25+wor(x*16,y*16,z*16,16,3)*.13);F v=cl((pf*.7+.5)*.45+w*.75-.06);
  F w2=1-(wor(x*8,y*8,z*8,8,5)*.6+wor(x*16,y*16,z*16,16,6)*.27+wor(x*32,y*32,z*32,32,7)*.13);C3a[(k*CN+j)*CN+i]=v*255;C3b[(k*CN+j)*CN+i]=cl(w2)*255;}
}
static inline F n2(F x,F y){x*=NN;y*=NN;int i=floorf(x),j=floorf(y);F fx=x-i,fy=y-j;int a=i&(NN-1),b=(i+1)&(NN-1),c=(j&(NN-1))*NN,d=((j+1)&(NN-1))*NN;return mix(mix(N2[c+a],N2[c+b],fx),mix(N2[d+a],N2[d+b],fx),fy);} // ~[-.8,.8], uv周期1
static inline F t3(const vector<uint8_t>&T,F x,F y,F z){x*=CN;y*=CN;z*=CN;int i=floorf(x),j=floorf(y),k=floorf(z);F fx=x-i,fy=y-j,fz=z-k;int m=CN-1;int i1=(i+1)&m,j1=((j+1)&m)*CN,k1=((k+1)&m)*CN*CN;i&=m;j=(j&m)*CN;k=(k&m)*CN*CN;
 const uint8_t*p=T.data();return mix(mix(mix((F)p[k+j+i],(F)p[k+j+i1],fx),mix((F)p[k+j1+i],(F)p[k+j1+i1],fx),fy),mix(mix((F)p[k1+j+i],(F)p[k1+j+i1],fx),mix((F)p[k1+j1+i],(F)p[k1+j1+i1],fx),fy),fz)*(1/255.f);}
//---------------- geo
struct Mip{int w,h;vector<uint8_t>d;};// 8通道 rgb? + msk
struct Geo{int W,H;vector<F>h;vector<Mip>m;vector<F>hor;vector<F>ao;int HS=2,AS=8;F hmax=0;
 F at(int i,int j)const{i=i<0?0:i>=W?W-1:i;j=j<0?0:j>=H?H-1:j;return h[(size_t)j*W+i];}
 inline F bil(F x,F y)const{F u=x*.1f-.5f,v=H-y*.1f-.5f;int i=floorf(u),j=floorf(v);F a=u-i,b=v-j;if(i<0||j<0||i>=W-1||j>=H-1)return at(i,j);const F*p=&h[(size_t)j*W+i];return mix(mix(p[0],p[1],a),mix(p[W],p[W+1],a),b);}
 F bic(F x,F y)const{F u=x*.1f-.5f,v=H-y*.1f-.5f;int i=floorf(u),j=floorf(v);F a=u-i,b=v-j;auto w=[](F t,F*o){F s=1-t;o[0]=s*s*s/6;o[1]=(3*t*t*t-6*t*t+4)/6;o[2]=(3*s*s*s-6*s*s+4)/6;o[3]=t*t*t/6;};F wx[4],wy[4];w(a,wx);w(b,wy);F r=0;for(int q=0;q<4;q++){F s=0;for(int p=0;p<4;p++)s+=wx[p]*at(i-1+p,j-1+q);r+=wy[q]*s;}return r;}
 void load(string n,int w,int hh){W=w;H=hh;h.resize((size_t)W*H);auto rd=[&](string f,void*p,size_t s){FILE*q=fopen(f.c_str(),"rb");if(!q||fread(p,1,s,q)!=s){fprintf(stderr,"read %s\n",f.c_str());exit(1);}fclose(q);};
  rd("geo/"+n+".h",h.data(),h.size()*4);vector<uint8_t>a((size_t)W*H*3),b((size_t)W*H*4);rd("geo/"+n+".rgb",a.data(),a.size());rd("geo/"+n+".msk",b.data(),b.size());
  Mip m0{W,H,vector<uint8_t>((size_t)W*H*8)};
#pragma omp parallel for
  for(long q=0;q<(long)W*H;q++){for(int c=0;c<3;c++)m0.d[q*8+c]=a[q*3+c];for(int c=0;c<4;c++)m0.d[q*8+3+c]=b[q*4+c];}
  for(F v:h)hmax=max(hmax,v);
  m.push_back(move(m0));while(m.size()<8){Mip&p=m.back();Mip n{p.w/2,p.h/2,{}};n.d.resize((size_t)n.w*n.h*8);
#pragma omp parallel for
   for(int j=0;j<n.h;j++)for(int i=0;i<n.w;i++)for(int c=0;c<7;c++){size_t k=((size_t)2*j*p.w+2*i)*8+c;n.d[((size_t)j*n.w+i)*8+c]=(p.d[k]+p.d[k+8]+p.d[k+p.w*8ul]+p.d[k+p.w*8ul+8]+2)>>2;}
   m.push_back(move(n));}}
 void samp(F x,F y,F lod,F*o)const{lod=cl(lod,0,6.99f);int L=lod;F fl=lod-L;for(int c=0;c<7;c++)o[c]=0;for(int q=0;q<2;q++){const Mip&M=m[L+q];F s=.1f/(1<<(L+q));F u=x*s-.5f,v=(H*10-y)*s-.5f;u=cl(u,0,M.w-1.01f);v=cl(v,0,M.h-1.01f);int i=u,j=v;F a=u-i,b=v-j;const uint8_t*p=&M.d[((size_t)j*M.w+i)*8];const uint8_t*r=p+M.w*8ul;F w=q?fl:1-fl;for(int c=0;c<7;c++)o[c]+=w*mix(mix((F)p[c],(F)p[c+8],a),mix((F)r[c],(F)r[c+8],a),b)/255.f;}}
 void bake(F az){int w=W/HS,hh=H/HS;hor.resize((size_t)w*hh);F dx=sinf(az),dy=cosf(az);
#pragma omp parallel for schedule(dynamic,16)
  for(int j=0;j<hh;j++)for(int i=0;i<w;i++){F x=(i+.5f)*HS*10,y=(H-(j+.5f)*HS)*10,z=bil(x,y),m=-1;F d=25;while(d<30000){F X=x+dx*d,Y=y+dy*d;if(X<0||Y<0||X>W*10||Y>H*10)break;m=max(m,(bil(X,Y)-z)/d);if(z+m*d>hmax+50)break;d*=1.07f;d+=6;}hor[(size_t)j*w+i]=atanf(m);}
  if(ao.empty()){int aw=W/AS,ah=H/AS;ao.resize((size_t)aw*ah);
#pragma omp parallel for schedule(dynamic,16)
  for(int j=0;j<ah;j++)for(int i=0;i<aw;i++){F x=(i+.5f)*AS*10,y=(H-(j+.5f)*AS)*10,z=bil(x,y),s=0;for(int a=0;a<12;a++){F A=a*PI/6,m=0;for(F d=60;d<5000;d*=1.4f)m=max(m,(bil(x+sinf(A)*d,y+cosf(A)*d)-z)/d);F t=atanf(m);s+=1-sinf(t);}ao[(size_t)j*aw+i]=s/12;}}}
 static F gs(const vector<F>&g,int w,int h,F u,F v){u=cl(u-.5f,0,w-1.01f);v=cl(v-.5f,0,h-1.01f);int i=u,j=v;F a=u-i,b=v-j;const F*p=&g[(size_t)j*w+i];return mix(mix(p[0],p[1],a),mix(p[w],p[w+1],a),b);}
 F sun(F x,F y,F el)const{F H0=gs(hor,W/HS,H/HS,x*.1f/HS,(H-y*.1f)/HS);return ss(-.008f,.012f,el-H0);}
 F occ(F x,F y)const{return gs(ao,W/AS,H/AS,x*.1f/AS,(H-y*.1f)/AS);}
};
//---------------- atmosphere
const V bR(5.8e-6f,13.5e-6f,33.1e-6f),bO(.65e-6f,1.881e-6f,.085e-6f);const F RE=6360000,RA=6420000;
struct Atm{F mie=5e-6f;V sd;F sunI=20;vector<V>lut;static const int AW=180,AH=120;static const int TW=256,TH=64;vector<V>T;V amb,horz,sunc;F alt;
 V dens(F h)const{return V(expf(-h/8000),expf(-h/1300),max(0.f,1-fabsf(h-25000)/15000));}
 V ext(V d)const{return bR*d.x+V(mie*1.1f)*d.y+bO*d.z;}
 void initT(){T.resize(TW*TH);
#pragma omp parallel for
  for(int j=0;j<TH;j++)for(int i=0;i<TW;i++){F h=60000*powf(j/(F)(TH-1),2);F mu=-.2f+1.2f*powf(i/(F)(TW-1),2);F r=RE+h;F c=r*mu;F D=c*c-(r*r-RE*RE);if(mu<0&&D>0){T[j*TW+i]=V(0);continue;}
   F e=-c+sqrtf(c*c-r*r+RA*RA);V o;const int N=80;for(int k=0;k<N;k++){F a=(k+.5f)/N;F t=e*a;F hh=sqrtf(r*r+t*t+2*r*t*mu)-RE;o+=ext(dens(max(hh,0.f)))*(e/N);}T[j*TW+i]=vexp(o*-1);}}
 V tr(F h,F mu)const{F v=sqrtf(cl(h/60000))*(TH-1),u=sqrtf(cl((mu+.2f)/1.2f))*(TW-1);int i=min((int)u,TW-2),j=min((int)v,TH-2);F a=u-i,b=v-j;return mix(mix(T[j*TW+i],T[j*TW+i+1],a),mix(T[(j+1)*TW+i],T[(j+1)*TW+i+1],a),b);}
 void build(V s,F al){sd=s;alt=al;lut.resize(AW*AH);F saz=atan2f(s.x,s.y);sunc=tr(al,s.z)*sunI;
#pragma omp parallel for
  for(int j=0;j<AH;j++)for(int i=0;i<AW;i++){F e=j/(F)(AH-1);e=e*e*PI/2+0.0f;F a=saz+i*PI/(AW-1);V d(sinf(a)*cosf(e),cosf(a)*cosf(e),sinf(e));F r0=RE+al;F c=r0*d.z;F E=-c+sqrtf(c*c-r0*r0+RA*RA);const int N=40;V od,L;F ct=dot(d,s);F pr=3/(16*PI)*(1+ct*ct);F g=.78f;F pm=3/(8*PI)*(1-g*g)*(1+ct*ct)/((2+g*g)*powf(1+g*g-2*g*ct,1.5f));F tp=0;
   for(int k=0;k<N;k++){F f=(k+1)/(F)N;F t1=E*f*f;F dt=t1-tp;F t=(t1+tp)/2;tp=t1;V P=V(0,0,r0)+d*t;F r=len(P);V up=P/r;F h=max(0.f,r-RE);V ds=dens(h);V o=ext(ds)*dt;V Tm=vexp((od+o*.5f)*-1);od+=o;V ts=tr(h,dot(up,s));V ms=tr(h,cl(dot(up,s)+.12f,-.2f,1))*.045f;
    L+=Tm*dt*(bR*ds.x*(ts*pr+ms)+V(mie*ds.y)*(ts*pm+ms));}lut[j*AW+i]=L*sunI;}
  amb=V(0);F W=0;for(int j=0;j<AH;j++)for(int i=0;i<AW;i++){F q=j/(F)(AH-1);F e=q*q*PI/2;F w=cosf(e)*sinf(e)*q;amb+=lut[j*AW+i]*w;W+=w;}amb=amb/W*PI;horz=V(0);for(int i=0;i<AW;i++)horz+=lut[(AH/8)*AW+i]/AW;}
 V sky(V d)const{F e=asinf(cl(d.z,0,1));F q=sqrtf(e/(PI/2))*(AH-1);F a=atan2f(d.x,d.y)-atan2f(sd.x,sd.y);a=fabsf(remainderf(a,2*PI))/PI*(AW-1);int i=min((int)a,AW-2),j=min((int)q,AH-2);F u=a-i,v=q-j;const V*p=&lut[j*AW+i];return mix(mix(p[0],p[1],u),mix(p[AW],p[AW+1],u),v);}
};
//---------------- scene
struct Cam{V p,f,r,u;F tf;void look(V a,V b,F fov,F roll=0){p=a;f=norm(b-a);r=norm(cross(f,V(0,0,1)));u=cross(r,f);V R=r*cosf(roll)+u*sinf(roll);u=u*cosf(roll)-r*sinf(roll);r=R;tf=tanf(fov*PI/360);}
 V ray(F x,F y)const{F a=(2*x/WW-1)*tf,b=(1-2*y/HH)*tf*HH/WW;return norm(f+r*a+u*b);}
 bool proj(V q,F&x,F&y,F&z)const{V d=q-p;z=dot(d,f);if(z<.05f)return false;x=(dot(d,r)/z/tf+1)*.5f*WW;y=(1-dot(d,u)/z/tf*WW/HH)*.5f*HH;return true;}
 F ppm()const{return WW*.5f/tf;}};
struct Cloud{bool on=false;F zb,zt,cov,scale,ext;V wind;bool sea=false;F far=45000;F shadow=.75f;};
struct Scene{string name;int geo;F dur;F az;function<F(F)>el;function<void(F,Cam&)>cam;F expo=1;Cloud c;F snowl=9999;F mie=5e-6f;bool trees=0,grass=0,horses=0,yurts=0,night=0;F haze=1;V grade=V(1);F sat=1.1f;function<F(F)>fade;F wspd=1;};
Geo G[2];Atm A;Scene*S;F TT;V sdir;F sel;V nightAmb;
F windf(F x,F y,F t){ // 草浪 0..1，自西向东
 F a=n2((x*.9f+y*.25f)*.0045f-t*.034f*S->wspd,(y*.9f-x*.15f)*.0025f);F b=n2(x*.016f-t*.075f*S->wspd,y*.011f+.3f);return cl(.5f+a*.75f+b*.35f);}
bool det(){return S->geo==0;}
static inline F hdet(const Geo&g,F x,F y,F t,bool fine){F h=fine?g.bic(x,y):g.bil(x,y);if(S->geo==0&&t<14000){F k=1-ss(7000,14000,t);F e=20;F sx=g.bil(x+e,y)-g.bil(x-e,y),sy=g.bil(x,y+e)-g.bil(x,y-e);F sl=sqrtf(sx*sx+sy*sy)/(2*e);F w=ss(.35f,1.f,sl);if(w>0){F n=n2(x*.0011f,y*.0011f);F r=1-fabsf(n2(x*.0023f+.37f,y*.0023f+h*.0004f))*2.6f;h+=k*w*((n*16)+r*12);}}return h;}
F cloudShadow(V p);
F march(const Geo&g,V o,V d,F tmin,F tmax,F q=.42f,bool dt=true){F t=tmin;F X=g.W*10,Y=g.H*10;F pt=t,ph=1e9;F k=1.f/(S->geo==0?1:1);
 for(int i=0;i<(S->geo?1600:500);i++){V p=o+d*t;if(p.x<0||p.y<0||p.x>X||p.y>Y)return -1;if(d.z>0&&p.z>g.hmax+30)return -1;F h=p.z-(dt?hdet(g,p.x,p.y,t,t<1500):g.bil(p.x,p.y));
  if(h<0){F a=pt,b=t;for(int s=0;s<7;s++){F m=(a+b)/2;V r=o+d*m;F q=r.z-(dt?hdet(g,r.x,r.y,m,m<1500):g.bil(r.x,r.y));if(q<0)b=m;else a=m;}return (a+b)/2;}
  pt=t;t+=max(max(h*(S->geo?q*2:q)*k,t*.0018f),S->grass?.05f:1.f);if(t>tmax)return -1;}return -1;}
V aerial(V c,V d,F t,V o){F h0=o.z,h1=o.z+d.z*t;auto av=[&](F H){F a=expf(-h0/H),b=expf(-h1/H);F dd=(h1-h0)/H;return fabsf(dd)<1e-3?a:(a-b)/dd;};F r=av(8000)*t,m=av(1300)*t*(S->haze);V od=bR*r+V(A.mie*1.1f*1.5f)*m;V T=vexp(od*-1);V e=d;e.z=max(e.z,.015f);e=norm(e);V in=A.sky(e);if(S->night)in=in+V(.0035f,.007f,.018f);return c*T+in*(V(1)-T);}
V stars(V d,F w){ // 夜空 + 银河
 V c;for(int l=0;l<3;l++){F s=(l==0?90:l==1?170:300);F az=atan2f(d.x,d.y)*s*cosf(floorf(asinf(d.z)*s)/s),el=asinf(d.z)*s;int i=floorf(az),j=floorf(el);F r=h01(i,j,l+3);if(r>.86f){F px=h01(i,j,11+l)*.6f+.2f,py=h01(i,j,17+l)*.6f+.2f;F dx=az-i-px,dy=el-j-py;F rr=(dx*dx+dy*dy)/(s*s)*7.0e6f/(S->night?1:1);F mag=powf(h01(i,j,23+l),11)*5.f+.05f;F tw=.8f+.2f*sinf(TT*5+r*900);F v=mag*tw*expf(-rr*.75f);V col=mix(V(1,.82f,.65f),V(.7f,.83f,1),h01(i,j,31));c+=col*v;}}
 const V gn=norm(V(-.83f,.21f,.49f));V g0(-.1f,-.99f,.02f);const V gc=norm(g0-gn*dot(g0,gn));F b=dot(d,gn);F a=atan2f(dot(d,cross(gn,gc)),dot(d,gc));F u=a*.35f,vv=b*.9f;F n=n2(u+.2f,vv)+.0f,nn=n2(u*2.7f,vv*2.7f+.4f);F core=expf(-a*a*.8f);F wd=.085f+.075f*core;F e1=n2(u*7,vv*7+.3f),e2=n2(u*17,vv*17);F m=expf(-b*b/(wd*wd))*(.45f+.9f*core)*(.8f+n*.7f+e1*.45f+e2*.25f);F dust=ss(.0f,.40f,n2(u*2.6f+.6f,vv*3.4f+.1f)*.9f+e1*.35f+.26f-fabsf(b+.015f+.05f*n)*6.f);m*=1-.80f*dust;m=powf(max(m,0.f)*(1+nn*.7f),1.35f);
 V mw=mix(V(.30f,.42f,.85f),V(1.f,.66f,.42f),cl(m*.8f)*core)*m*.052f;{F s=620;F az=atan2f(d.x,d.y)*s*cosf(floorf(asinf(d.z)*s)/s),el=asinf(d.z)*s;int i=floorf(az),j=floorf(el);if(h01(i,j,41)<m*.42f){F q=h01(i,j,43);F ex=az-i-.5f,ey=el-j-.5f;mw+=V(.9f,.88f,.95f)*((.05f+.30f*powf(q,8))*expf(-(ex*ex+ey*ey)*7));}}return (c*.5f+mw)*w*ss(0,.10f,d.z);}
V skyc(V d){V c=A.sky(norm(V(d.x,d.y,max(d.z,.024f))));F ct=dot(d,sdir);if(sel>-.02f){V s=A.tr(A.alt,sdir.z)*A.sunI;F a=acosf(cl(ct,-1,1));c+=s*(ss(.0062f,.0048f,a)*9+expf(-a*55)*.25f);}
 F nt=S->night?1:cl((-.045f-sel)/.12f);if(nt>0)c+=stars(d,nt)+V(.0016f,.0032f,.0085f)*(S->night?1+1.8f*powf(1-cl(d.z),4):0);return c;}
//---- clouds
F cloudCov(F x,F y){const Cloud&c=S->c;F s=c.scale;F X=x-c.wind.x*TT,Y=y-c.wind.y*TT;if(c.sea){return cl(c.cov+n2(X/s*.05f+.13f,Y/s*.05f+.2f)*.55f);}F n=n2(X/s*.035f+.41f,Y/s*.035f+.77f)+.35f*n2(X/s*.11f,Y/s*.11f);return ss(1-c.cov-.28f,1-c.cov+.45f,n*.9f+.5f);}
F cloudD(V p,F cv,bool fine){const Cloud&c=S->c;F u=(p.z-c.zb)/(c.zt-c.zb);if(u<=0||u>=1||cv<=.01f)return 0;F s=c.scale;V q((p.x-c.wind.x*TT)/s,(p.y-c.wind.y*TT)/s,(p.z)/s-(c.sea?TT*.004f:TT*.003f));
 F pr;if(c.sea){F top=.42f+.55f*cv;pr=ss(0,.06f,u)*(1-ss(top-.42f,top,u));F b=t3(C3a,q.x,q.y,q.z);F d=b*pr*1.35f-.33f;if(d<=0)return 0;if(fine){d-=(t3(C3b,q.x*3.7f,q.y*3.7f,q.z*3.7f))*.20f*(1-d);}return max(d,0.f)*1.6f;}
 F hgt=.25f+.75f*cv;pr=ss(0,.09f,u)*(1-ss(hgt*.35f,hgt,u));F b=t3(C3a,q.x,q.y,q.z*1.15f);F d=b*pr*(.55f+.75f*cv)-(.47f-.12f*cv);if(d<=0)return 0;if(fine)d-=t3(C3b,q.x*3.3f,q.y*3.3f,q.z*3.3f)*.17f*(1-u*.4f);return max(d,0.f)*3;}
F cloudShadow(V p){const Cloud&c=S->c;if(!c.on||sdir.z<.02f)return 1;F z=c.sea?mix(c.zb,c.zt,.5f):mix(c.zb,c.zt,.22f);if(p.z>z)return 1;F t=(z-p.z)/max(sdir.z,.12f);V q=p+sdir*t;F s=0;for(int k=-1;k<2;k++){V r=q+V(0,0,k*.12f*(c.zt-c.zb));s+=cloudD(r,cloudCov(q.x,q.y),false);}return 1-c.shadow*ss(0,.5f,s);}
void clouds(V o,V d,F tmax,F jit,V&C,F&Tr){const Cloud&c=S->c;C=V(0);Tr=1;F t0=0,t1=min(tmax,c.far);if(fabsf(d.z)>1e-5f){F a=(c.zb-o.z)/d.z,b=(c.zt-o.z)/d.z;if(a>b)swap(a,b);t0=max(t0,a);t1=min(t1,b);}else if(o.z<c.zb||o.z>c.zt)return;if(t0>=t1)return;
 F ct=dot(d,sdir);auto hg=[&](F g){return (1-g*g)/(4*PI*powf(1+g*g-2*g*ct,1.5f));};F ph=mix(hg(.72f),hg(-.15f),.5f)+.02f;F H=c.zt-c.zb;V sun=A.tr(mix(c.zb,c.zt,.6f),sdir.z)*A.sunI;V am=A.amb*(1/PI)*.85f+A.sky(norm(V(d.x,d.y,.12f)))*.12f;if(S->night){am=am+V(.004f,.006f,.012f);}
 F base=H*.028f;F t=t0+jit*max(base,t0*.012f);F td=0,tw=0;int em=0;
 while(t<t1&&Tr>.015f){F st=max(base,t*.011f);V p=o+d*t;F cv=cloudCov(p.x,p.y);F dn=cloudD(p,cv,true);if(dn>0){F od=0;F sl=H*.05f;V q=p;for(int k=0;k<5;k++){q=p+sdir*sl;F sd=cloudD(q,cv,false);od+=sd*sl*.9f;sl*=1.75f;}od*=c.ext;
   F e=dn*c.ext;F u=(p.z-c.zb)/H;F ms=expf(-od)*ph+expf(-od*.32f)*.055f+expf(-od*.1f)*.022f;V L=sun*(ms*2.6f)+am*(.35f+.65f*u);F a=1-expf(-e*st);C+=L*(a*Tr);td+=t*a*Tr;tw+=a*Tr;Tr*=1-a;}
  t+=st;}
 if(tw>1e-4f){F m=td/tw;F fa=S->c.sea?1:1-ss(c.far*.55f,c.far*.98f,m);V full=C/tw;full=aerial(full,d,m,o);C=full*tw*fa;Tr=1-(1-Tr)*fa;}}
//---- terrain shade
V groundColor(const Geo&g,V p,F t,F foot,V&N,F*m){F e=max(S->grass?1.5f:5.f,foot*1.5f);bool fine=t<5000;F tt=min(t,13000.f);auto H=[&](F x,F y){return hdet(g,x,y,tt,fine);};N=norm(V(H(p.x-e,p.y)-H(p.x+e,p.y),H(p.x,p.y-e)-H(p.x,p.y+e),2*e));g.samp(p.x,p.y,log2f(max(foot*.9f,1.f)/10+1e-3f)+.0f,m);V c(m[0]*m[0]*.5f,m[1]*m[1]*.5f,m[2]*m[2]*.5f);return c;}
V shadeT(const Geo&g,V p,V d,F t,V o,bool refl=false);
V waterC(const Geo&g,V p,V d,F t,V o,V body,F rough){F k=cl(1-t/9000);F a=n2(p.x*.011f+TT*.012f,p.y*.011f),b=n2(p.x*.011f+.5f,p.y*.011f+TT*.014f),a2=n2(p.x*.05f-TT*.03f,p.y*.05f+.2f),b2=n2(p.x*.05f+.7f,p.y*.05f-TT*.03f);F f1=expf(-t/6000),f2=expf(-t/900);F s=rough;V n=norm(V((a*f1+a2*.6f*f2)*s,(b*f1+b2*.6f*f2)*s,1));V r=d-n*(2*dot(d,n));r.z=fabsf(r.z)+.002f;r=norm(r);F cs=cl(-dot(d,n),0,1);F fr=.02f+.98f*powf(1-cs,5);V rc=skyc(r)*1.f;if(sel>0){} F tr=march(g,p+V(0,0,1),r,20,16000,.75f,false);if(tr>0){V q=p+r*tr;rc=shadeT(g,q,r,tr,p,true);}
 F sh=g.sun(p.x,p.y,sel)*cloudShadow(p);V L=A.sunc*max(sdir.z,0.f)*sh+A.amb;V bc=body*L*(1/PI);V h=norm(sdir-d);F ndh=cl(n.z>0?dot(n,h):0);V gl=A.sunc*(powf(ndh,S->geo?500:900)*9*sh*.35f);return bc*(1-fr)+rc*fr+gl;}
V shadeT(const Geo&g,V p,V d,F t,V o,bool refl){F m[7];V N;F foot=t*2*0.55f/WW/ max(.15f,1.f)*1.6f;V al=groundColor(g,p,t,foot,N,m);F wat=m[3],sno=m[4],fo=m[5],nv=m[6];V c;
 F sl=1-N.z;F sh=g.sun(p.x,p.y,sel);F ao=g.occ(p.x,p.y);if(!S->night)sh*=cloudShadow(p);
 if(S->geo==0){F n=n2(p.x*.004f,p.y*.004f)*.5f+n2(p.x*.03f,p.y*.03f)*.35f*cl(1-t/6000);F line=S->snowl;F sx=ss(line-250,line+250,p.z+n*260-N.y*160)*ss(.50f,.30f,sl+n*.08f);F sn=max(ss(.25f,.7f,sno+n*.35f)*ss(2150,2450,p.z),sx);sn*=1-ss(.48f,.66f,sl+n*.1f)*.85f;
  F lum=dot(al,V(.3f,.55f,.15f));al=mix(V(lum),al,1.25f)*V(1.04f,1.f,.78f);V rock=mix(V(.105f,.092f,.082f),V(.19f,.165f,.145f),cl(.5f+n+n2(p.z*.006f,p.x*.0006f)*.8f));if(lum>.28f)al=rock;al=mix(al,rock,ss(.2f,.42f,sl)*.75f);al=al*(1+n*.5f);{F bw=max(ss(.0f,.25f,wat),ss(1.0f,1.25f,al.z/(al.x+.004f))*(1-sn)*ss(.4f,.7f,N.z)*(p.z<1500||fabsf(p.z-1950)<140));al=mix(al,V(.15f,.135f,.105f)*(1+n*.6f),bw);}
  // 秋色：河谷林带转金
  if(fo>.02f){F q=n2(p.x*.0035f+.2f,p.y*.0035f)+n2(p.x*.021f,p.y*.021f)*.7f;V gold=mix(V(.050f,.062f,.024f),V(.34f,.165f,.026f),ss(-.28f,.22f,q));al=mix(al,gold*(.75f+.5f*(n2(p.x*.05f,p.y*.05f)+.5f)),cl(fo*1.3f)*.85f);sn*=1-fo;}
  V snow(.86f,.89f,.93f);al=mix(al,snow,sn);F nl=dot(N,sdir);F dif=max(nl,0.f);if(sn>.1f)dif=mix(dif,cl(nl*.88f+.12f),sn*.6f);dif*=ss(-.03f,.05f,nl);V L=A.sunc*(dif*sh)+A.amb*(ao*(.55f+.45f*N.z));
  V bn=A.sunc*(max(sdir.z,0.f)*.10f*ao*.5f);L+=bn*V(1,.9f,.8f);c=al*L*(1/PI);if(sn>.2f){V h=norm(sdir-d);c+=A.sunc*(powf(cl(dot(N,h)),40)*.05f*sh*sn);}
  if(wat>.02f&&!refl){V body=mix(V(.012f,.30f,.29f),V(m[0]*m[0]*.5f,m[1]*m[1]*.5f,m[2]*m[2]*.5f)*1.1f,.35f);c=mix(c,waterC(g,p,d,t,o,body,.055f),ss(.35f,.65f,wat));}
  else if(wat>.3f)c=mix(c,V(.02f,.15f,.16f)*(A.sunc*max(sdir.z,0.f)+A.amb)*(1/PI),wat);
 }else{ // 草原
  F lum=dot(al,V(.3f,.5f,.2f));F br=ss(.06f,.135f,al.x);F q=n2(p.x*.0021f,p.y*.0021f);V g1(.052f,.108f,.020f),g2(.135f,.170f,.036f),g3(.215f,.190f,.070f);F dry=cl(.62f-nv*1.05f+q*.22f+br*.12f);V gr=dry<.35f?mix(g1,g2,dry/.35f):mix(g2,g3,(dry-.35f)/.65f);al=mix(gr,al*V(1.25f,1.3f,.72f)*1.35f,.30f);if(lum>.17f)al=mix(al,V(.30f,.26f,.18f),ss(.17f,.3f,lum));
  F near=cl(1-t/2500);al=al*(1+n2(p.x*.05f,p.y*.05f)*.30f*near+n2(p.x*.013f,p.y*.013f)*.28f);F w=windf(p.x,p.y,TT);F wk=cl(1-t/1800);
  al=al*(1+(w-.5f)*1.0f*wk);F nl=dot(N,sdir);F dif=max(nl,0.f);F bl=powf(cl(dot(d,sdir)*.5f+.5f),6);dif=dif*.8f+.2f*max(sdir.z,0.f)+bl*.30f*ss(-.02f,.12f,sel);V L=A.sunc*(dif*sh)+A.amb*(.35f+.65f*ao);if(S->night)L=L+nightAmb;c=al*V(1,1,1)*L*(1/PI);
  if(wat>.02f&&!refl){F wi=ss(.22f,.42f,wat);F bank=ss(.10f,.26f,wat)*(1-wi);c=mix(c,V(.24f,.20f,.13f)*L*(1/PI),bank*.55f);if(wi>0)c=mix(c,waterC(g,p,d,t,o,V(.018f,.035f,.040f),.022f),wi);}
 }
 return aerial(c,d,t,o);}
//---- sprites
vector<V> Cb;vector<F>Zb;
struct Pr{F z;F x0,y0,x1,y1,w0,w1;V c0,c1;int kind;F a;uint32_t id;};
void raster(vector<Pr>&P,F fogk){sort(P.begin(),P.end(),[](const Pr&a,const Pr&b){return a.z>b.z;});const int SH=12;int ns=(HH+SH-1)/SH;vector<vector<int>>bin(ns);
 for(size_t k=0;k<P.size();k++){Pr&p=P[k];F m=max(p.w0,p.w1)+1.5f;int a=max(0,(int)floorf((min(p.y0,p.y1)-m)/SH)),b=min(ns-1,(int)floorf((max(p.y0,p.y1)+m)/SH));for(int s=a;s<=b;s++)bin[s].push_back(k);}
#pragma omp parallel for schedule(dynamic,1)
 for(int s=0;s<ns;s++)for(int k:bin[s]){const Pr&p=P[k];F m=max(p.w0,p.w1)+1.2f;int ya=max(s*SH,(int)floorf(min(p.y0,p.y1)-m)),yb=min(min(HH,(s+1)*SH)-1,(int)ceilf(max(p.y0,p.y1)+m));int xa=max(0,(int)floorf(min(p.x0,p.x1)-m)),xb=min(WW-1,(int)ceilf(max(p.x0,p.x1)+m));F dx=p.x1-p.x0,dy=p.y1-p.y0,l2=dx*dx+dy*dy+1e-6f;
  for(int y=ya;y<=yb;y++){for(int x=xa;x<=xb;x++){size_t i=(size_t)y*WW+x;if(Zb[i]<p.z*.998f)continue;F px=x+.5f-p.x0,py=y+.5f-p.y0;F t=(px*dx+py*dy)/l2;
    if(p.kind==1){ // 树：锥形
     if(t<-.05f||t>1.02f)continue;F off=(px*dy-py*dx)/sqrtf(l2);F H=sqrtf(l2);F wv=p.w0*(1-t)*(.80f+.38f*(1-fabsf(fmodf(t*7+(p.id&7)*.13f,1)*2-1)*1.0f)*cl(H/14));if(p.a>1.5f)wv=p.w0*sqrtf(cl(1-powf(fabsf(t*1.9f-.95f),2.2f)))*(.62f+.75f*h01((int)(t*H/2.6f),p.id,off>0?9:5))*(t<.10f?.25f:1);F cov=cl(wv+.5f-fabsf(off))*cl(wv*2.2f+.15f);if(cov<=0)continue;F nx=off/max(wv,.5f);F g=(h01(x*7+y*13,p.id,3)-.5f)*.42f*cl(H/20);V c=mix(p.c0,p.c1,cl(.5f+nx*.5f*(p.c1.x>=0?1:1)+g))*(.42f+.72f*t)*(.78f+.44f*h01(x/2+y/2*71,p.id,8));Cb[i]=mix(Cb[i],c,cov);if(cov>.5f)Zb[i]=p.z;continue;}
    t=cl(t);F ex=px-dx*t,ey=py-dy*t;F w=mix(p.w0,p.w1,t);F r=sqrtf(ex*ex+ey*ey);F cov=w>=.5f?cl(w+.5f-r):cl(1.f-r)*w*2;if(cov<=0)continue;cov*=p.a;Cb[i]=mix(Cb[i],mix(p.c0,p.c1,t),cov);if(cov>.5f)Zb[i]=p.z;}}}}
void trees(const Cam&c){const Geo&g=G[S->geo];F ppm=c.ppm();vector<vector<Pr>>PP(omp_get_max_threads());const F R=5200;const F s0=7.f;int i0=(c.p.x-R)/s0,i1=(c.p.x+R)/s0,j0=(c.p.y-R)/s0,j1=(c.p.y+R)/s0;V rs(c.r.x,c.r.y,0);F side=dot(norm(rs),V(sdir.x,sdir.y,0));
#pragma omp parallel for schedule(dynamic,8)
 for(int j=j0;j<=j1;j++){auto&P=PP[omp_get_thread_num()];for(int i=i0;i<=i1;i++){F x=(i+h01(i,j,1))*s0,y=(j+h01(i,j,2))*s0;V q(x,y,c.p.z);V dd=q-c.p;F D=dd.x*dd.x+dd.y*dd.y;if(D>R*R||dd.x*c.f.x+dd.y*c.f.y<-50)continue;D=sqrtf(D);F rn=h01(i,j,3);F keep=1-ss(1800,R,D)*.75f;if(rn>keep)continue;F m[7];g.samp(x,y,0,m);F f=m[5]*1.35f-.12f;if(h01(i,j,4)>f||m[3]>.1f)continue;F z=hdet(g,x,y,D,D<1500);F X,Y,Z;if(!c.proj(V(x,y,z),X,Y,Z))continue;F ht=(11+13*h01(i,j,5))*(rn<keep?1:1)*(1+ss(1800,R,D)*.35f);F px=ht/Z*ppm;if(X<-60||X>WW+60||Y<-10||Y-px>HH+10)continue;F X1,Y1,Z1;if(!c.proj(V(x,y,z+ht),X1,Y1,Z1))continue;
  F qv=n2(x*.0035f+.2f,y*.0035f)*1.0f+(h01(i,j,6)-.5f)*.95f;bool birch=h01(i,j,8)<.10f;V a;if(qv>-.10f)a=mix(V(.34f,.155f,.022f),V(.50f,.27f,.036f),h01(i,j,7));else a=V(.040f,.062f,.028f)*(.8f+.6f*h01(i,j,7));if(birch)a=V(.50f,.30f,.045f)*(.7f+.4f*h01(i,j,7));if(qv>-.1f&&h01(i,j,9)<.15f)a=V(.44f,.15f,.03f);
  F sh=g.sun(x,y,sel)*cloudShadow(V(x,y,z));V am=A.amb*.55f*(1/PI);V hi=a*(A.sunc*(sh*.95f)*(1/PI)+am),lo=a*(A.sunc*(sh*.20f)*(1/PI)+am*.8f);bool rt=side>0;V dv=norm(V(x,y,z)-c.p);F frac=.5f-.5f*dot(norm(V(dv.x,dv.y,0)),norm(V(sdir.x,sdir.y,0)));V l0=mix(lo,hi,frac*.75f),l1=mix(lo,hi,cl(frac*.6f+.55f));
  l0=aerial(l0,dv,D,c.p);l1=aerial(l1,dv,D,c.p);Pr p;p.z=Z;p.x0=X;p.y0=Y+px*.04f;p.x1=X1;p.y1=Y1;p.w0=max(.45f,px*(birch?.20f:.165f)*(.8f+.45f*h01(i,j,12)));p.w1=0;p.kind=1;p.a=birch?2:1;p.id=hs(i*7919+j);p.c0=rt?l0:l1;p.c1=rt?l1:l0;P.push_back(p);}}
 vector<Pr>P;for(auto&q:PP)P.insert(P.end(),q.begin(),q.end());raster(P,0);}
F gz(F x,F y){return G[S->geo].bic(x,y);}
void grass(const Cam&c){vector<vector<Pr>>PP(omp_get_max_threads());F ppm=c.ppm();V am=A.amb*(1/PI)*.8f;if(S->night)am=am+nightAmb*(1/PI);
 for(int L=0;L<8;L++){F s0=.0165f*powf(1.62f,L);F r0=L?1.15f*powf(1.62f,L):.35f,r1=1.15f*powf(1.62f,L+1);F R=r1*1.25f;int i0=floorf((c.p.x-R)/s0),i1=(c.p.x+R)/s0,j0=floorf((c.p.y-R)/s0),j1=(c.p.y+R)/s0;
#pragma omp parallel for schedule(dynamic,8)
 for(int j=j0;j<=j1;j++){auto&P=PP[omp_get_thread_num()];for(int i=i0;i<=i1;i++){F x=(i+h01(i,j,L*20+1))*s0,y=(j+h01(i,j,L*20+2))*s0;F dx=x-c.p.x,dy=y-c.p.y;F D=sqrtf(dx*dx+dy*dy);if(D<r0*.85f||D>R)continue;F fw=dx*c.f.x+dy*c.f.y;if(fw<D*.45f)continue;F k=ss(r0*.85f,r0*1.15f,D)*(1-ss(r1*.85f,r1*1.15f,D));if(L==0)k=1-ss(r1*.85f,r1*1.15f,D);if(k<.05f)continue;
  F z=gz(x,y);F X,Y,Z;if(!c.proj(V(x,y,z),X,Y,Z)||X<-80||X>WW+80)continue;F cl0=n2(x*.05f,y*.05f)+n2(x*.4f,y*.4f)*.5f;F ty=h01(i,j,L*20+3);bool seed=ty<.045f&&L<6,flower=ty>.988f&&L<4;F ht=(.24f+.26f*h01(i,j,L*20+4)+.16f*cl0)*(seed?1.7f:1)*k;ht=max(ht,.05f);F w=windf(x,y,TT);F ph=h01(i,j,L*20+5)*6.28f;F bend=(.12f+.95f*w*w+.07f*sinf(TT*5.5f+ph+x*.9f))*ht*.95f;F ra=h01(i,j,L*20+6)*6.28f;F bx=bend+cosf(ra)*ht*.28f,by=bend*.18f+sinf(ra)*ht*.28f;V b0(x,y,z-.02f),b2(x+bx,y+by,z+ht*sqrtf(max(.2f,1-min(.8f,(bx*bx+by*by)/(ht*ht)*.55f)))),b1(x+bx*.28f,y+by*.28f,z+ht*.62f);
  F wd=(.0009f+.0009f*h01(i,j,L*20+7))*powf(1.62f,L*.95f)*(seed?.42f:1);V al=mix(V(.085f,.175f,.030f),V(.20f,.24f,.055f),cl(h01(i,j,L*20+8)*.8f+cl0*.45f));if(h01(i,j,L*20+9)<.10f)al=V(.33f,.27f,.12f);if(seed)al=V(.36f,.29f,.15f);
  V dv=norm(V(x,y,z)-c.p);F tl=powf(cl(dot(dv,sdir)*.5f+.5f),5);F sh=cloudShadow(V(x,y,z));if(S->night)sh=0;V L1=A.sunc*(1/PI)*(sh*(.34f+.55f*max(sdir.z,0.f)+tl*1.15f));V tip=al*(L1*(.85f+.65f*w)+am),bot=al*(L1*.13f+am*.28f);V md=mix(bot,tip,.55f);
  F X1,Y1,Z1,X2,Y2,Z2;if(!c.proj(b1,X1,Y1,Z1)||!c.proj(b2,X2,Y2,Z2))continue;F pw=wd/Z*ppm;Pr p;p.kind=0;p.a=1;p.id=0;p.z=Z;p.x0=X;p.y0=Y;p.x1=X1;p.y1=Y1;p.w0=pw*.8f;p.w1=pw;p.c0=bot;p.c1=md;P.push_back(p);p.x0=X1;p.y0=Y1;p.x1=X2;p.y1=Y2;p.w0=pw;p.w1=seed?pw*1.5f:pw*.12f;p.c0=md;p.c1=tip;P.push_back(p);
  if(flower){int f=h01(i,j,L*20+10)*3.99f;V fc=f==0?V(.75f,.62f,.08f):f==1?V(.42f,.20f,.62f):f==2?V(.8f,.8f,.74f):V(.25f,.30f,.72f);fc=fc*(L1*1.1f+am);p.x0=p.x1=X2;p.y0=p.y1=Y2;p.w0=p.w1=.0065f/Z*ppm;p.c0=p.c1=fc;p.z=Z*.999f;P.push_back(p);}}}}
 vector<Pr>P;for(auto&q:PP)P.insert(P.end(),q.begin(),q.end());raster(P,0);}
// 马：2D 侧影骨架 + 平滑并集
struct Cap{F x0,y0,x1,y1,r0,r1;int m;};
static F sm(F a,F b,F k){F h=max(k-fabsf(a-b),0.f)/k;return min(a,b)-h*h*k*.25f;}
void horse(const Cam&c,V p,F dirsign,F ph,V coat,V mane,bool rider,F size){F X,Y,Z;if(!c.proj(p,X,Y,Z))return;F s=c.ppm()/Z*size;if(X<-3*s||X>WW+3*s)return;F tp=2*PI;F bob=.055f*sinf(ph*tp+.6f);F pit=.07f*sinf(ph*tp+2.2f);
 vector<Cap>B;auto R=[&](F x,F y,F&a,F&b){a=x*cosf(pit)-(y-1.2f)*sinf(pit);b=1.2f+x*sinf(pit)+(y-1.2f)*cosf(pit)+bob;};auto cap=[&](F x0,F y0,F x1,F y1,F r0,F r1,int m,bool body=true){Cap q;if(body){R(x0,y0,q.x0,q.y0);R(x1,y1,q.x1,q.y1);}else{q.x0=x0;q.y0=y0;q.x1=x1;q.y1=y1;}q.r0=r0;q.r1=r1;q.m=m;B.push_back(q);};
 // 躯干
 cap(-.50f,1.18f,-.05f,1.13f,.225f,.225f,0);cap(-.05f,1.13f,.40f,1.15f,.225f,.245f,0);cap(-.50f,1.20f,-.60f,1.09f,.205f,.165f,0);cap(.34f,1.32f,.48f,1.10f,.16f,.185f,0);
 F nb=.05f*sinf(ph*tp+1.2f);F hx=1.00f,hy=1.74f+nb;cap(.42f,1.24f,.70f,1.50f+nb*.5f,.225f,.155f,0);cap(.70f,1.50f+nb*.5f,hx-.03f,hy-.03f,.155f,.105f,0);cap(hx+.01f,hy-.05f,hx+.12f,hy-.16f,.112f,.105f,0);cap(hx+.12f,hy-.16f,hx+.36f,hy-.40f,.082f,.062f,0);cap(hx-.03f,hy+.07f,hx-.01f,hy+.18f,.032f,.012f,0);
 for(int k=0;k<9;k++){F u=k/8.f;F mx=mix(.36f,hx-.02f,u),my=mix(1.46f,hy+.07f,u);F w=.025f*sinf(ph*tp+k*.9f);cap(mx,my,mx-.13f,my-.02f+w,.055f,.030f,1);}
 F tx=-.80f,ty=1.30f;F px=tx+.06f,py=ty;for(int k=1;k<=5;k++){F u=k/5.f;F nx=tx-.62f*u,ny=ty+.10f*sinf(u*2.4f)-.30f*u*u+.05f*sinf(ph*tp-u*4);cap(px,py,nx,ny,mix(.05f,.07f,sinf(u*3.0f)),k==5?.012f:mix(.05f,.07f,sinf(u*3.0f+.5f)),1);px=nx;py=ny;}
 // 腿
 auto leg=[&](F hx,F hy,F q,bool hind,int m){F a=sinf(q*tp),b=cosf(q*tp);F th,kn,fe;F l1=hind?.42f:.40f,l2=hind?.40f:.34f,l3=.22f;if(hind){th=.10f+.62f*a;kn=-.35f-.55f*max(0.f,b)-.12f;fe=.45f*max(0.f,b)-.1f;}else{th=.02f+.66f*a;kn=-1.25f*powf(max(0.f,b),1.3f)-.04f;fe=-.55f*max(0.f,b);}
  F x,y;R(hx,hy,x,y);F a1=th;if(hind)a1=th+.30f;F x1=x+sinf(a1)*l1,y1=y-cosf(a1)*l1;F a2=a1+kn-(hind?.12f:0);F x2=x1+sinf(a2)*l2,y2=y1-cosf(a2)*l2;F a3=a2+fe+(hind?.3f:0);F x3=x2+sinf(a3)*l3,y3=y2-cosf(a3)*l3;
  cap(x,y,x1,y1,hind?.150f:.115f,hind?.068f:.060f,m,false);cap(x1,y1,x2,y2,hind?.062f:.054f,.036f,m,false);cap(x2,y2,x3,y3,.035f,.040f,m,false);cap(x3,y3,x3+.05f,y3-.03f,.045f,.045f,3,false);};
 leg(-.55f,1.05f,ph+.10f,true,2);leg(.40f,.98f,ph+.55f,false,2);leg(-.55f,1.05f,ph,true,0);leg(.40f,.98f,ph+.45f,false,0);
 if(rider){cap(-.06f,1.42f,.02f,1.92f,.15f,.17f,4);cap(.02f,2.12f,.05f,2.22f,.10f,.105f,5);cap(-.08f,2.27f,.18f,2.26f,.045f,.03f,6);cap(0.02f,2.30f,.05f,2.36f,.09f,.06f,6);cap(.0f,1.40f,.24f,1.05f,.085f,.065f,4);cap(.24f,1.05f,.15f,.78f,.06f,.05f,6);cap(.04f,1.90f,.32f,1.70f,.065f,.045f,4);cap(.32f,1.70f,.52f,1.72f,.045f,.035f,4);cap(-.3f,1.45f,2.6f,3.0f,.016f,.011f,6);}
 V cols[7]={coat,mane,coat*.5f,V(.03f),V(.05f,.10f,.32f),V(.35f,.20f,.12f),V(.10f,.05f,.03f)};V dv=norm(p-c.p);V am=A.amb*(1/PI)*.9f;V sunl=A.sunc*(1/PI);V rgt=norm(V(c.r.x,c.r.y,0));F lx=dot(sdir,rgt)*dirsign,ly=sdir.z,lz=-dot(norm(V(sdir.x,sdir.y,0)),norm(V(dv.x,dv.y,0)))*sqrtf(max(0.f,1-sdir.z*sdir.z));
 F ext=rider?3.2f:1.9f;int xa=max(0,(int)(X-ext*s)),xb=min(WW-1,(int)(X+ext*s)),ya=max(0,(int)(Y-ext*s*(rider?1:1.2f))),yb=min(HH-1,(int)(Y+.2f*s));F aa=1/s;
#pragma omp parallel for schedule(dynamic,4)
 for(int y=ya;y<=yb;y++)for(int x=xa;x<=xb;x++){size_t i=(size_t)y*WW+x;if(Zb[i]<Z*.996f)continue;F u=(x+.5f-X)/s*dirsign,v=(Y-y-.5f)/s;auto ev=[&](F u,F v,int&mt){F d=9,dm=9;F best=9;for(auto&q:B){F ax=u-q.x0,ay=v-q.y0,bx=q.x1-q.x0,by=q.y1-q.y0;F t=cl((ax*bx+ay*by)/(bx*bx+by*by+1e-9f));F ex=ax-bx*t,ey=ay-by*t;F e=sqrtf(ex*ex+ey*ey)-mix(q.r0,q.r1,t);if(q.m==0)d=sm(d,e,.09f);else dm=min(dm,e);F pri=q.m==2?e+.10f:e;if(pri<best){best=pri;mt=q.m;}}return min(d,dm);};
  int mt=0;F d=ev(u,v,mt);F cov=cl(.5f-d/aa);if(cov<=0)continue;int q;F gx=ev(u+.02f,v,q)-ev(u-.02f,v,q),gy=ev(u,v+.02f,q)-ev(u,v-.02f,q);F gl=sqrtf(gx*gx+gy*gy)+1e-5f;F e=ss(-.16f,.0f,d);F nx=gx/gl*e,ny=gy/gl*e,nz=sqrtf(max(0.f,1-nx*nx-ny*ny));F nl=nx*lx+ny*ly+nz*lz;V al=cols[mt];F rim=powf(e,3)*cl(nx*lx+ny*max(ly,.35f)+.25f)*cl(-lz+.2f);V cc=al*(sunl*(max(nl,0.f)*1.0f)+am*(.55f+.45f*ny))+sunl*(V(.55f,.42f,.30f)*rim*.55f);cc=aerial(cc,dv,Z,c.p);Cb[i]=mix(Cb[i],cc,cov);if(cov>.5f)Zb[i]=Z;}}
// 毡房
struct Yu{F x,y,r,rot;};
void yurts(const Cam&c,vector<Yu>ys,F glow){sort(ys.begin(),ys.end(),[&](const Yu&a,const Yu&b){return hypotf(a.x-c.p.x,a.y-c.p.y)>hypotf(b.x-c.p.x,b.y-c.p.y);});for(auto&y:ys){F z0=gz(y.x,y.y)-.05f;V ce(y.x,y.y,z0);F X,Y,Z;if(!c.proj(ce,X,Y,Z))continue;F s=c.ppm()/Z;F r=y.r,hw=r*.56f,hr=r*.40f,rc=r*.17f;int xa=max(0,(int)(X-1.3f*r*s)),xb=min(WW-1,(int)(X+1.3f*r*s)),ya=max(0,(int)(Y-(hw+hr+r*.6f)*s)),yb=min(HH-1,(int)(Y+.4f*r*s));
#pragma omp parallel for schedule(dynamic,4)
 for(int py=ya;py<=yb;py++)for(int px=xa;px<=xb;px++){size_t i=(size_t)py*WW+px;V acc;F ca=0;F zz=1e9;const int Q=3;for(int k=0;k<Q*Q;k++){V d=c.ray(px+(k%Q+.5f)/Q,py+(k/Q+.5f)/Q);V o=c.p-ce;F best=1e9;V N;int mt=-1;F sv=0,an=0;
   F a=d.x*d.x+d.y*d.y,b=o.x*d.x+o.y*d.y;{F cc=o.x*o.x+o.y*o.y-r*r;F D=b*b-a*cc;if(D>0){F t=(-b-sqrtf(D))/a;V p=o+d*t;if(t>0&&p.z>-.3f&&p.z<hw){best=t;N=norm(V(p.x,p.y,0));mt=0;sv=p.z/hw;an=atan2f(p.y,p.x);}}}
   {F kk=(r*1.05f-rc)/hr;F ap=hw-.03f+r*1.05f/kk;F oz=ap-o.z;F A1=a-kk*kk*d.z*d.z,B1=b+kk*kk*oz*d.z,C1=o.x*o.x+o.y*o.y-kk*kk*oz*oz;F D=B1*B1-A1*C1;if(D>0&&fabsf(A1)>1e-7f){F q=sqrtf(D);for(int sg=-1;sg<2;sg+=2){F t=(-B1+sg*q)/A1;V p=o+d*t;if(t>0&&t<best&&p.z>=hw-.03f&&p.z<=hw+hr){best=t;V h=norm(V(p.x,p.y,0));N=norm(V(h.x,h.y,kk));mt=1;sv=(p.z-hw)/hr;an=atan2f(p.y,p.x);}}}}
   if(d.z!=0){F t=(hw+hr-o.z)/d.z;V p=o+d*t;if(t>0&&t<best&&p.x*p.x+p.y*p.y<rc*rc){best=t;N=V(0,0,1);mt=2;}}
   if(mt<0)continue;F zd=best*dot(d,c.f);V al(.62f,.60f,.55f);V em;F ra=remainderf(an-y.rot,2*PI);F fold=sinf(an*46)*.03f+n2(an*.8f,sv*.4f)*.10f;al=al*(1+fold);if(mt==0){if(sv>.86f){al=V(.05f,.16f,.42f);F q=fabsf(fmodf(fabsf(an)*14/PI*2,1)*2-1);if(fabsf(sv-.93f)<.035f*(q+.4f))al=V(.75f,.66f,.40f);}if(fabsf(sv-.42f)<.018f||fabsf(sv-.66f)<.018f)al=al*.55f;F dw=.34f*r;F lx=ra*r;if(fabsf(lx)<dw&&sv<.82f){al=V(.42f,.10f,.05f);F fx=fabsf(fabsf(lx)-dw*.5f);if(fx<dw*.32f&&fabsf(sv-.45f)<.24f)al=V(.60f,.33f,.08f);if(fabsf(lx)<.025f*r)al=al*.4f;if(fabsf(lx)>dw*.90f)al=V(.55f,.36f,.10f);if(glow>0&&fabsf(lx)<dw*.88f)em=V(1.f,.40f,.11f)*glow*(.10f+.42f*expf(-(lx*lx/(dw*dw)*2.2f+(sv-.5f)*(sv-.5f)*7)));}if(glow>0&&!(em.x>0)){em=V(1.f,.50f,.20f)*glow*.020f*(.6f+.7f*sv)*(.75f+.25f*cosf(an*30));}}
   if(mt==1){F rp=fabsf(fmodf(fabsf(an)*10/PI,1)-.5f);if(rp<.03f)al=al*.6f;if(sv<.10f)al=V(.05f,.16f,.42f);if(sv>.9f)al=V(.40f,.10f,.05f);F q=fabsf(fmodf(fabsf(an)*5/PI,1)*2-1);if(sv>.42f+.28f*q&&sv<.50f+.28f*q)al=V(.05f,.16f,.42f);if(glow>0)em=V(1.f,.52f,.22f)*glow*(.018f+.06f*sv*sv+(sv>.88f?.22f:0));}
   if(mt==2){al=V(.1f);if(glow>0)em=V(1.f,.6f,.25f)*glow*.6f;}
   F nl=max(0.f,dot(N,sdir));V wp=ce+o+d*best-V(0);F sh=cloudShadow(ce);V L=A.sunc*(nl*sh)+A.amb*(.55f+.45f*N.z);if(S->night)L=L+nightAmb*(.6f+.6f*N.z);V col=al*L*(1/PI)+em;F gao=mt==0?ss(-.05f,.35f,sv)*.55f+.45f:1;col=al*L*(gao/PI)+em;col=aerial(col,d,best,c.p);acc+=col;ca+=1;zz=min(zz,zd);}
  if(ca>0&&Zb[i]>zz*.995f){Cb[i]=mix(Cb[i],acc/ca,ca/(Q*Q));if(ca>Q*Q*.5f)Zb[i]=zz;}}}}
//---- post
void blur(vector<V>&a,int w,int h,int r){vector<V>b(a.size());vector<F>k(2*r+1);F s=0;for(int i=-r;i<=r;i++)s+=k[i+r]=expf(-i*i*4.5f/(r*r)*.5f*1.0f);for(F&x:k)x/=s;
#pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){V c;for(int i=-r;i<=r;i++)c+=a[y*w+min(max(x+i,0),w-1)]*k[i+r];b[y*w+x]=c;}
#pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){V c;for(int i=-r;i<=r;i++)c+=b[min(max(y+i,0),h-1)*w+x]*k[i+r];a[y*w+x]=c;}}
F tone(F x){x=max(x,0.f);return cl((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));}
void post(vector<uint8_t>&out,int fr,F fade){int w=WW/4,h=HH/4;vector<V>B(w*h);
#pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){V c;for(int j=0;j<4;j++)for(int i=0;i<4;i++){V q=Cb[(size_t)(y*4+j)*WW+x*4+i]*S->expo;c+=V(min(q.x,12.f),min(q.y,12.f),min(q.z,12.f));}B[y*w+x]=c/16;}
 vector<V>B2=B;blur(B,w,h,5);blur(B2,w,h,36);
#pragma omp parallel for
 for(int y=0;y<HH;y++)for(int x=0;x<WW;x++){F u=cl((x+.5f)/4-.5f,0,w-1.01f),v=cl((y+.5f)/4-.5f,0,h-1.01f);int i=u,j=v;F a=u-i,b=v-j;auto sp=[&](vector<V>&q){V*p=&q[j*w+i];return mix(mix(p[0],p[1],a),mix(p[w],p[w+1],a),b);};V c=Cb[(size_t)y*WW+x]*S->expo;c=c*.88f+sp(B)*.06f+sp(B2)*.06f;c=c*S->grade;F X=(x-WW*.5f)/(WW*.5f),Y=(y-HH*.5f)/(WW*.5f);c=c*(1-.30f*(X*X+Y*Y));c=V(tone(powf(max(c.x,0.f)*1.02f,1.12f)*.6f),tone(powf(max(c.y,0.f),1.12f)*.6f),tone(powf(max(c.z,0.f)*.99f,1.12f)*.6f));F l=dot(c,V(.25f,.62f,.13f));c=mix(V(l),c,S->sat);
  c=c+V(-.004f,0,.007f)*(1-ss(0,.35f,l));F g=(h01(x,y,fr)+h01(x,y,fr+7777)-1)*.022f*(1-.5f*l);uint8_t*o=&out[((size_t)y*WW+x)*3];F q[3]={c.x,c.y,c.z};for(int k=0;k<3;k++)o[k]=cl(powf(cl(q[k]),1/2.2f)*fade+g*fade)*255+.5f;}}
static F ease(F t){return t*t*(3-2*t);}static F easeS(F t){return t+ .0f*ease(t);}
#include "scenes.h"
void frame(const Cam&c){const Geo&g=G[S->geo];int n=WW*HH;Cb.assign(n,V());Zb.assign(n,1e9f);bool cfirst=S->grass||S->horses;
#pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<HH;y++)for(int x=0;x<WW;x++){V d=c.ray(x+.5f,y+.5f);F t=march(g,c.p,d,S->grass?.3f:5.f,70000);size_t i=(size_t)y*WW+x;if(t>0){Cb[i]=shadeT(g,c.p+d*t,d,t,c.p);Zb[i]=t*dot(d,c.f);}else Cb[i]=skyc(d);}
 {vector<V>C2=Cb; // 轮廓超采样
#pragma omp parallel for schedule(dynamic,4)
 for(int y=1;y<HH-1;y++)for(int x=1;x<WW-1;x++){size_t i=(size_t)y*WW+x;F z=Zb[i];F lo=min(min(Zb[i-1],Zb[i+1]),min(Zb[i-WW],Zb[i+WW])),hi=max(max(Zb[i-1],Zb[i+1]),max(Zb[i-WW],Zb[i+WW]));lo=min(lo,z);hi=max(hi,z);if(hi<lo*1.045f)continue;V a;const F ox[4]={.125f,.625f,.375f,.875f},oy[4]={.375f,.125f,.875f,.625f};for(int k=0;k<4;k++){V d=c.ray(x+ox[k],y+oy[k]);F t=march(g,c.p,d,S->grass?.3f:5.f,70000);V q=t>0?shadeT(g,c.p+d*t,d,t,c.p):skyc(d);a+=V(min(q.x,30.f),min(q.y,30.f),min(q.z,30.f));}C2[i]=a/4;}Cb.swap(C2);}
 auto doC=[&](){if(!S->c.on)return;int w=WW/2,h=HH/2;vector<V>C(w*h);vector<F>T(w*h),D(w*h);
#pragma omp parallel for schedule(dynamic,2)
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){V d=c.ray(2*x+1,2*y+1);F z=min(min(Zb[(size_t)2*y*WW+2*x],Zb[(size_t)2*y*WW+2*x+1]),min(Zb[(size_t)(2*y+1)*WW+2*x],Zb[(size_t)(2*y+1)*WW+2*x+1]));F z2=max(Zb[(size_t)2*y*WW+2*x],Zb[(size_t)(2*y+1)*WW+2*x+1]);(void)z2;z=Zb[(size_t)2*y*WW+2*x];D[y*w+x]=1/z;F j=fmodf(52.9829189f*fmodf(.06711056f*x+.00583715f*y,1),1);clouds(c.p,d,z/dot(d,c.f),j,C[y*w+x],T[y*w+x]);}
  vector<V>C1(C);vector<F>T1(T);
#pragma omp parallel for
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){V a;F b=0,W=0;for(int j=-2;j<=2;j++)for(int i=-2;i<=2;i++){int X=min(max(x+i,0),w-1),Y=min(max(y+j,0),h-1);F q=(3-abs(i))*(3-abs(j));F d0=D[y*w+x],d1=D[Y*w+X];if(fabsf(d0-d1)>.10f*max(d0,d1)&&max(d0,d1)>1e-7f)q*=.002f;a+=C[Y*w+X]*q;b+=T[Y*w+X]*q;W+=q;}C1[y*w+x]=a/W;T1[y*w+x]=b/W;}
#pragma omp parallel for
  for(int y=0;y<HH;y++)for(int x=0;x<WW;x++){F u=cl((x+.5f)/2-.5f,0,w-1.01f),v=cl((y+.5f)/2-.5f,0,h-1.01f);int i=u,j=v;F a=u-i,b=v-j;int k=j*w+i;size_t q=(size_t)y*WW+x;F dz=1/Zb[q];int kk[4]={k,k+1,k+w,k+w+1};F ww[4]={(1-a)*(1-b),a*(1-b),(1-a)*b,a*b};V cc;F tt=0,sw=0;for(int e=0;e<4;e++){F r=fabsf(D[kk[e]]-dz)/(max(D[kk[e]],dz)+1e-7f);F g=(ww[e]+.02f)/(.02f+r*r*8);cc+=C1[kk[e]]*g;tt+=T1[kk[e]]*g;sw+=g;}cc=cc/sw;tt/=sw;Cb[q]=Cb[q]*tt+cc;}};
 if(cfirst)doC();if(S->trees)trees(c);props(c);if(S->grass)grass(c);if(!cfirst)doC();}
int main(int ac,char**av){string nm=av[1];F q0=0,q1=1;int step=1;string out=av[2];if(ac>3)q0=atof(av[3]);if(ac>4)q1=atof(av[4]);if(ac>5){WW=atoi(av[5]);HH=WW*804/1920/2*2;}initNoise();mkScenes();S=0;for(auto&s:SC)if(s.name==nm)S=&s;if(!S)return 1;
 if(S->geo==0)G[0].load("altai",7800,6700);else G[1].load("hulun",2200,1900);Geo&g=G[S->geo];F az=S->az*PI/180;g.bake(az);A.mie=S->mie;A.initT();int N=S->dur*24+.5f;bool still=ac>4&&q0==q1;int f0=still?q0*(N-1):0,f1=still?f0+1:N;if(ac>6){f0=atoi(av[6]);f1=min(N,atoi(av[7]));}
 FILE*fp;if(still)fp=popen(("ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s "+to_string(WW)+"x"+to_string(HH)+" -i - "+out).c_str(),"w");else fp=popen(("ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -r 24 -s "+to_string(WW)+"x"+to_string(HH)+" -i - -c:v libx264 -threads 2 -preset veryfast -crf 11 -pix_fmt yuv444p "+out).c_str(),"w");
 vector<uint8_t>o((size_t)WW*HH*3);double T0=omp_get_wtime();for(int f=f0;f<f1;f++){TT=f/24.f;F u=f/(F)(N-1);sel=S->el(u)*PI/180;sdir=V(sinf(az)*cosf(sel),cosf(az)*cosf(sel),sinf(sel));Cam c;S->cam(u,c);A.build(sdir,c.p.z);nightAmb=V(.017f,.026f,.046f);frame(c);post(o,f,S->fade?S->fade(u):1);fwrite(o.data(),1,o.size(),fp);if((f-f0)%24==0){fprintf(stderr,"%s %d/%d %.2fs/f\n",nm.c_str(),f,N,(omp_get_wtime()-T0)/(f-f0+1));}}pclose(fp);}
