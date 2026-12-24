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
 V tr(F h,F mu)const{h=max(h,0.f);F v=sqrtf(cl(h/60000))*(TH-1),u=sqrtf(cl((mu+.2f)/1.2f))*(TW-1);int i=min((int)u,TW-2),j=min((int)v,TH-2);F a=u-i,b=v-j;return mix(mix(T[j*TW+i],T[j*TW+i+1],a),mix(T[(j+1)*TW+i],T[(j+1)*TW+i+1],a),b);}
 void build(V s,F al){sd=s;alt=al;lut.resize(AW*AH);F saz=atan2f(s.x,s.y);sunc=tr(al,s.z)*sunI;
#pragma omp parallel for
  for(int j=0;j<AH;j++)for(int i=0;i<AW;i++){F e=j/(F)(AH-1);e=e*e*PI/2+0.0f;F a=saz+i*PI/(AW-1);V d(sinf(a)*cosf(e),cosf(a)*cosf(e),sinf(e));F r0=RE+al;F c=r0*d.z;F E=-c+sqrtf(c*c-r0*r0+RA*RA);const int N=40;V od,L;F ct=dot(d,s);F pr=3/(16*PI)*(1+ct*ct);F g=.78f;F pm=3/(8*PI)*(1-g*g)*(1+ct*ct)/((2+g*g)*powf(1+g*g-2*g*ct,1.5f));F tp=0;
   for(int k=0;k<N;k++){F f=(k+1)/(F)N;F t1=E*f*f;F dt=t1-tp;F t=(t1+tp)/2;tp=t1;V P=V(0,0,r0)+d*t;F r=len(P);V up=P/r;F h=max(0.f,r-RE);V ds=dens(h);V o=ext(ds)*dt;V Tm=vexp((od+o*.5f)*-1);od+=o;V ts=tr(h,dot(up,s));V ms=tr(h,cl(dot(up,s)+.12f,-.2f,1))*.045f;
    L+=Tm*dt*(bR*ds.x*(ts*pr+ms)+V(mie*ds.y)*(ts*pm+ms));}lut[j*AW+i]=L*sunI;}
  amb=V(0);F W=0;for(int j=0;j<AH;j++)for(int i=0;i<AW;i++){F q=j/(F)(AH-1);F e=q*q*PI/2;F w=cosf(e)*sinf(e)*q;amb+=lut[j*AW+i]*w;W+=w;}amb=amb/W*PI;horz=V(0);for(int i=0;i<AW;i++)horz+=lut[(AH/8)*AW+i]/AW;}
 V sky(V d)const{F e=asinf(cl(d.z,0,1));F q=sqrtf(e/(PI/2))*(AH-1);F a=atan2f(d.x,d.y)-atan2f(sd.x,sd.y);a=fabsf(remainderf(a,2*PI))/PI*(AW-1);int i=min((int)a,AW-2),j=min((int)q,AH-2);F u=a-i,v=q-j;const V*p=&lut[j*AW+i];return mix(mix(p[0],p[1],u),mix(p[AW],p[AW+1],u),v);}
};
