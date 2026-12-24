// 网格与古建生成器
enum{TER=0,T_GREY,T_YEL,T_BLUE,T_GRN,R_GREY,R_YEL,R_BLUE,R_GRN,REDW,REDP,LAT,BEAM,DOU,SOF,MARB,BRICK,PAVE,GOLD,BLACK,PLQ,MOD,FLAT,STEEL,GLASS,LEAF,CYP,BARK,GRNW,CONC,LAMP,WILL,LED,TBASE,ASPH,EDGE,LEGS,GABR,DARK,MAR,MARI,MARL,MARL2,MARC,MARF,MARV,MARJ,MARD,CREN,JALI,REDS,REDI,REDV,REDL,CRER,JALR,RPAV,MPAV,LAWN,FLWR,GOLDK,WATR,STAT,NAND,CLTH,SKIN,BIRD,RKG,RKY,WOOD,PALM,GRAN,GRNC,GRNL,GPAV,PNK,PNKC,PNKL,WHT,WHTL,HPK,HPT,HWN,HWH,GLS,FLOR,HEDG,GRSH,PAVE2,STUC,WINL,RSTN,FLAG,SARO,HDOM,HIN,SHOP,AWN,GRAS,GLZ,GLF,GLC,GLP,RLW,RLY,RLB,RLO,RLK,MBR,BBR,PLW,MUD,MROOF,MAT_,TMBR,LIME,BREC,BPAV,WFALL,VINE,FLWP,REEDP,FLAME,BRNZ,TUNI,SOIL,JAR,SAIL,TAMR,DHOLE,FOAM,PLSTR};
struct Mesh{vector<V>p,n;vector<F>uv;vector<uint32_t>ix;vector<uint8_t>m;
 uint32_t vt(V a,V b,F u,F v){p.push_back(a);n.push_back(b);uv.push_back(u);uv.push_back(v);return p.size()-1;}
 void tri(uint32_t a,uint32_t b,uint32_t c,int k){ix.push_back(a);ix.push_back(b);ix.push_back(c);m.push_back(k);}
 void quad(V a,V b,V c,V d,int k,F u0=0,F v0=0,F u1=-1,F v1=-1){V nn=norm(cross(b-a,d-a));if(u1<0){u1=len(b-a);v1=len(d-a);}auto A=vt(a,nn,u0,v0),B=vt(b,nn,u1,v0),C=vt(c,nn,u1,v1),D=vt(d,nn,u0,v1);tri(A,B,C,k);tri(A,C,D,k);}
 void patch(int nu,int nv,function<V(F,F)>f,int k,function<void(F,F,V,F&,F&)>uvf,bool fl=false){vector<V>q((nu+1)*(nv+1));for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)q[j*(nu+1)+i]=f(i/(F)nu,j/(F)nv);uint32_t b=p.size();
  for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){V du=q[j*(nu+1)+min(i+1,nu)]-q[j*(nu+1)+max(i-1,0)],dv=q[min(j+1,nv)*(nu+1)+i]-q[max(j-1,0)*(nu+1)+i];if(len(du)<1e-4f)du=q[max(j-1,0)*(nu+1)+min(i+1,nu)]-q[max(j-1,0)*(nu+1)+max(i-1,0)];V nn=cross(du,dv);F l=len(nn);nn=l>1e-9f?nn/l:V(0,0,1);if(fl)nn=nn*-1;F u,v;uvf(i/(F)nu,j/(F)nv,q[j*(nu+1)+i],u,v);vt(q[j*(nu+1)+i],nn,u,v);}
  for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){uint32_t a=b+j*(nu+1)+i;tri(a,a+1,a+nu+2,k);tri(a,a+nu+2,a+nu+1,k);}}
};
Mesh*M;
struct Fr{V o;F c=1,s=0;Fr(V a=V(),F an=0):o(a),c(cosf(an)),s(sinf(an)){}V operator()(F x,F y,F z)const{return V(o.x+x*c-y*s,o.y+x*s+y*c,o.z+z);}Fr at(F x,F y,F z,F an=0)const{Fr r;r.o=(*this)(x,y,z);r.c=c*cosf(an)-s*sinf(an);r.s=s*cosf(an)+c*sinf(an);return r;}};
void box(const Fr&f,F x0,F x1,F y0,F y1,F z0,F z1,int k,bool nv=false,int top=-1){F vv=nv?1:z1-z0,L=x1-x0,D=y1-y0;auto P=[&](F x,F y,F z){return f(x,y,z);};if(top<0)top=k;
 M->quad(P(x0,y0,z0),P(x1,y0,z0),P(x1,y0,z1),P(x0,y0,z1),k,0,0,L,vv);M->quad(P(x1,y1,z0),P(x0,y1,z0),P(x0,y1,z1),P(x1,y1,z1),k,0,0,L,vv);
 M->quad(P(x1,y0,z0),P(x1,y1,z0),P(x1,y1,z1),P(x1,y0,z1),k,0,0,D,vv);M->quad(P(x0,y1,z0),P(x0,y0,z0),P(x0,y0,z1),P(x0,y1,z1),k,0,0,D,vv);
 M->quad(P(x0,y0,z1),P(x1,y0,z1),P(x1,y1,z1),P(x0,y1,z1),top,0,0,L,D);M->quad(P(x0,y1,z0),P(x1,y1,z0),P(x1,y0,z0),P(x0,y0,z0),k,0,0,L,D);}
void rod(V a,V b,F r0,F r1,int n,int k,bool cap=true){V d=norm(b-a),x=norm(fabsf(d.z)>.9f?cross(d,V(1,0,0)):cross(d,V(0,0,1))),y=cross(d,x);uint32_t s=M->p.size();F L=len(b-a);for(int i=0;i<=n;i++){F t=i*2*PI/n;V q=x*cosf(t)+y*sinf(t);M->vt(a+q*r0,q,t*r0,0);M->vt(b+q*r1,q,t*r0,L);}for(int i=0;i<n;i++){uint32_t c=s+2*i;M->tri(c,c+2,c+3,k);M->tri(c,c+3,c+1,k);}
 if(cap&&n>4){uint32_t c=M->vt(b,d,0,0);uint32_t e=M->p.size();for(int i=0;i<=n;i++){F t=i*2*PI/n;M->vt(b+(x*cosf(t)+y*sinf(t))*r1,d,0,0);}for(int i=0;i<n;i++)M->tri(c,e+i,e+i+1,k);}}
void ball(V c,F rx,F rz,int nu,int nv,int k){M->patch(nu,nv,[&](F u,F v){F a=u*2*PI,b=(v-.5f)*PI;return c+V(cosf(a)*cosf(b)*rx,sinf(a)*cosf(b)*rx,sinf(b)*rz);},k,[](F u,F v,V,F&a,F&b){a=u;b=v;});}
// 沿折线扫一条方截面的脊
void ridge(const vector<V>&q,F w,F h,int k){for(size_t i=0;i+1<q.size();i++){V a=q[i],b=q[i+1],d=norm(b-a),s=norm(cross(d,V(0,0,1)))*(w*.5f),u=V(0,0,h);M->quad(a+s,b+s,b+s+u,a+s+u,k);M->quad(b-s,a-s,a-s+u,b-s+u,k);M->quad(a+s+u,b+s+u,b-s+u,a-s+u,k);if(!i)M->quad(a-s,a+s,a+s+u,a-s+u,k);if(i+2==q.size())M->quad(b+s,b-s,b-s+u,b+s+u,k);}}
static inline F prof(F t){return .58f*t+.42f*t*t;}
struct Prov{int tile,rid;};static inline int ridOf(int t){return t+4;}
// 走兽
void beasts(V a,V b,int n,F s,int k){for(int i=0;i<n;i++){V p=a+(b-a)*(i/(F)max(n,1));rod(p,p+V(0,0,s),s*.28f,s*.12f,5,k,false);}}
// 矩形屋顶: a,b 檐口半长/半宽; t1=1 庑殿, 0 硬山/悬山, 其间 歇山; t2<1 只做到 t2(重檐下层)
void roofRect(const Fr&f,F a,F b,F z0,F rise,F t1,int tile,F lift,F ov,int gab,F t2=1,F rs=1){int rk=ridOf(tile);F sl=sqrtf(b*b+rise*rise);
 auto pt=[&](int side,F u,F t){F hx=t<=t1?a-t*b:a-t1*b,c=max(0.f,(fabsf(u)-.55f)/.45f),up=t1>0?lift*c*c*powf(max(0.f,1-t/max(t1,.25f)),1.5f):0;F x,y;if(side<2){x=u*hx;y=(side?1:-1)*(b-t*b);}else{y=u*(b-t*b);x=(side==2?1:-1)*(a-t*b);}return f(x,y,z0+rise*prof(t)+up);};
 for(int s=0;s<4;s++){F te=s<2?t2:min(t1,t2);if(te<=0)continue;int nu=s<2?20:14;F hw=s<2?a:b;auto U=[&](F lo,F hi,int nv){M->patch(nu,nv,[&](F u,F v){return pt(s,u*2-1,mix(lo,hi,v));},tile,[&](F u,F v,V,F&uu,F&vv){F t=mix(lo,hi,v);F hx=s<2?(t<=t1?a-t*b:a-t1*b):b-t*b;uu=(u*2-1)*hx+hw+50;vv=t*sl;},(s==1||s==3)?false:false);};
  if(t1>0&&t1<te){U(0,t1,5);U(t1+1e-4f,te,6);}else U(0,te,9);
  F to=min(te,ov/b);F th=.10f+.03f*b*.3f;M->patch(nu,2,[&](F u,F v){return pt(s,u*2-1,v*to)-V(0,0,th+.02f);},SOF,[&](F u,F v,V,F&uu,F&vv){uu=(u*2-1)*hw+50;vv=v*to*sl;});
  for(int i=0;i<nu;i++){F u0=i*2.f/nu-1,u1=(i+1)*2.f/nu-1;V p0=pt(s,u0,0),p1=pt(s,u1,0),d(0,0,-th);M->quad(p0+d,p1+d,p1,p0,EDGE,(u0*hw+50),tile,(u1*hw+50),tile+.9f);}}
 F rw=.16f+.02f*b,rh=(.22f+.035f*b)*rs;
 if(t2>=1){F rx=a-t1*b;V A=f(-rx,0,z0+rise),B=f(rx,0,z0+rise);if(rx>.2f){ridge({A-V(0,0,.1f),B-V(0,0,.1f)},rw*1.3f,rh*1.7f,rk);F q=rh*1.5f;for(int s:{-1,1}){Fr g=f.at(s*(rx-q*.4f),0,z0+rise);box(g,-q*.45f,q*.45f,-rw*.8f,rw*.8f,0,q*1.9f,rk);box(g.at(-s*q*.35f,0,0),-q*.28f,q*.28f,-rw*.6f,rw*.6f,q*1.7f,q*2.5f,rk);}}}
 for(int s:{0,1})for(int e:{-1,1}){if(t1>0){vector<V>q;F te=min(t1,t2);for(int i=0;i<=8;i++)q.push_back(pt(s,e,te*i/8.f)-V(0,0,.05f));ridge(q,rw,rh,rk);if(rs>.9f&&b>3)beasts(q[0]+V(0,0,rh),q[2]+V(0,0,rh),4,rh*1.1f,rk);}
  if(t1<1&&t2>=1){vector<V>q;for(int i=0;i<=8;i++)q.push_back(pt(s,e*.995f,mix(max(t1,1e-3f)+1e-3f,1.f,i/8.f))-V(0,0,.05f));ridge(q,rw,rh,rk);}}
 if(t1<1&&t2>=1)for(int e:{-1,1}){F x=e*(a-t1*b-(t1>0?.45f:ov>0&&gab==BRICK?.12f:.5f));for(int i=0;i<12;i++){F y0=(i/6.f-1),y1=((i+1)/6.f-1);F B=(1-t1)*b;auto zz=[&](F y){F t=1-fabsf(y)*(1-t1);return z0+rise*prof(t)-.05f;};F zb=z0+rise*prof(t1)-.1f;V p0=f(x,y0*B,zb),p1=f(x,y1*B,zb),p2=f(x,y1*B,zz(y1)),p3=f(x,y0*B,zz(y0));if(e>0)M->quad(p0,p1,p2,p3,gab,y0*B+50,0,y1*B+50,1);else M->quad(p1,p0,p3,p2,gab,y0*B+50,0,y1*B+50,1);}}}
// 多边形/圆形屋顶
void roofPoly(const Fr&f,int n,F R0,F R1,F z0,F rise,int tile,F lift,F ov,F rot=0){int rk=ridOf(tile);bool rd=n>=24;F W=R0-R1,sl=sqrtf(W*W+rise*rise);int S=rd?1:n;F th=.12f+.012f*R0;
 auto pt=[&](int k,F u,F t){F R=mix(R0,R1,t);if(rd){F a=u*2*PI;return f(cosf(a)*R,sinf(a)*R,z0+rise*prof(t));}F a0=rot+(k-.5f)*2*PI/n,a1=a0+2*PI/n;F c=fabsf(u*2-1);c=max(0.f,(c-.5f)*2);return f(mix(cosf(a0),cosf(a1),u)*R,mix(sinf(a0),sinf(a1),u)*R,z0+rise*prof(t)+lift*c*c*powf(1-t,1.6f));};
 for(int k=0;k<S;k++){int nu=rd?160:12;F Lu=rd?2*PI*R0:2*R0*sinf(PI/n);M->patch(nu,12,[&](F u,F v){return pt(k,u,v);},tile,[&](F u,F v,V,F&uu,F&vv){F q=rd?u*Lu:(u-.5f)*Lu*mix(R0,R1,v)/R0+50;uu=q;vv=v*sl;});
  M->patch(nu,2,[&](F u,F v){return pt(k,u,v*ov/W)-V(0,0,th+.02f);},SOF,[&](F u,F v,V,F&uu,F&vv){uu=u*Lu;vv=v*ov;});
  for(int i=0;i<nu;i++){V p0=pt(k,i/(F)nu,0),p1=pt(k,(i+1)/(F)nu,0),d(0,0,-th);M->quad(p0+d,p1+d,p1,p0,EDGE,i*Lu/nu,tile,(i+1)*Lu/nu,tile+.9f);}
  if(!rd){vector<V>q;for(int i=0;i<=8;i++)q.push_back(pt(k,1,i/8.f)-V(0,0,.05f));F rw=.16f+.018f*R0;ridge(q,rw,rw*1.5f,rk);beasts(q[0]+V(0,0,rw*1.5f),q[2]+V(0,0,rw*1.5f),4,rw*1.6f,rk);}}}
void drum(const Fr&f,int n,F R,F z0,F z1,int k,F rot=0){bool rd=n>=24;if(rd){M->patch(n,1,[&](F u,F v){F a=u*2*PI;return f(cosf(a)*R,sinf(a)*R,mix(z0,z1,v));},k,[&](F u,F v,V,F&a,F&b){a=u*2*PI*R;b=v;});return;}
 for(int i=0;i<n;i++){F a0=rot+(i-.5f)*2*PI/n,a1=a0+2*PI/n;V A=f(cosf(a0)*R,sinf(a0)*R,z0),B=f(cosf(a1)*R,sinf(a1)*R,z0),u(0,0,z1-z0);M->quad(A,B,B+u,A+u,k,0,0,len(B-A),1);}}
void disk(const Fr&f,int n,F R0,F R1,F z,int k,F rot=0){for(int i=0;i<n;i++){F a0=rot+(i-.5f)*2*PI/n,a1=a0+2*PI/n;auto P=[&](F a,F r){return f(cosf(a)*r,sinf(a)*r,z);};V nn(0,0,1);auto w=[&](F a,F r){return M->vt(P(a,r),nn,cosf(a)*r+100,sinf(a)*r+100);};auto a=w(a0,R1),b=w(a1,R1),c=w(a1,R0),d=w(a0,R0);M->tri(a,b,c,k);M->tri(a,c,d,k);}}
void ringSide(const Fr&f,int n,F R,F z0,F z1,int k,F rot=0){M->patch(n,1,[&](F u,F v){F a=rot+u*2*PI;return f(cosf(a)*R,sinf(a)*R,mix(z0,z1,v));},k,[&](F u,F v,V,F&a,F&b){a=u*2*PI*R;b=v*(z1-z0);});}
// 汉白玉栏杆 (望柱+栏板)
void rail(V a,V b,F h,F sp,int k=MARB,bool lion=false){V d=b-a;F L=len(V(d.x,d.y,0));int n=max(1,(int)roundf(L/sp));F an=atan2f(d.y,d.x);F w=h*.17f;for(int i=0;i<=n;i++){V p=a+d*(i/(F)n);Fr f(p,an);box(f,-w*.5f,w*.5f,-w*.5f,w*.5f,0,h*1.0f,k);rod(f(0,0,h),f(0,0,h*1.33f),w*.55f,lion?w*.62f:w*.30f,6,k);
  if(i<n){V q=a+d*((i+1)/(F)n);Fr g(p,an);F e=L/n,dz=q.z-p.z;auto pl=[&](F z0,F z1,F t){V A=g(w*.5f,-t,z0),B=g(e-w*.5f,-t,z0+dz),C=g(e-w*.5f,-t,z1+dz),D=g(w*.5f,-t,z1);V o=g(0,2*t,0)-g(0,0,0);M->quad(A,B,C,D,k);M->quad(B+o,A+o,D+o,C+o,k);M->quad(D,C,C+o,D+o,k);M->quad(B,A,A+o,B+o,k);};pl(0,h*.55f,w*.22f);pl(h*.74f,h*.90f,w*.32f);Fr m=g.at(e*.5f,0,dz*.5f);box(m,-w*.35f,w*.35f,-w*.25f,w*.25f,h*.5f,h*.78f,k);}}}
void railRing(const Fr&f,F R,F z,F h,F sp,vector<F>gaps,F gw,F rot=0){int n=roundf(2*PI*R/sp);for(int i=0;i<n;i++){F a0=rot+i*2*PI/n,a1=a0+2*PI/n,am=(a0+a1)/2;bool sk=false;for(F g:gaps)if(fabsf(remainderf(am-g,2*PI))*R<gw)sk=true;if(sk)continue;rail(f(cosf(a0)*R,sinf(a0)*R,z),f(cosf(a1)*R,sinf(a1)*R,z),h,1e3f);}}
// 台阶: 沿 -y 方向下, 顶边在 y=0
void steps(const Fr&f,F w,F z0,F z1,F run,int k,bool rl=false){int n=max(2,(int)roundf((z1-z0)/.16f));F r=run/n;for(int i=0;i<n;i++){F z=z1-(i+1)*(z1-z0)/(n+0.f);if(z<z0-.01f)break;box(f,-w/2,w/2,-(i+1)*r,-i*r+.02f,z0-.2f,z+.0f,k);}for(int s:{-1,1}){F x=s*(w/2+.15f);V A=f(x-.17f,.1f,z1),B=f(x+.17f,.1f,z1),C=f(x+.17f,-run,z0+.06f),D=f(x-.17f,-run,z0+.06f);M->quad(D,C,B,A,k);V dn(0,0,-(z1-z0)-.2f);M->quad(D+V(0,0,-.3f),A+dn,A,D,k);M->quad(B+dn,C+V(0,0,-.3f),C,B,k);if(rl)rail((A+B)*.5f,(C+D)*.5f,.95f,1.5f);}}
struct HO{int roof=0,tile=T_GREY;F hb=.45f,hc=3.2f,ov=1.0f,rise=0;int bays=3;F porch=0;bool grand=false,open=false,dbl=false;int wall=BRICK,base=BRICK,col=REDW;int front=LAT;F t1=.42f;bool st=true;};
void hall(const Fr&f,F W,F D,HO o){F w=W/2,d=D/2;if(o.rise<=0)o.rise=(d+o.ov)*(.52f+.012f*D);F hb=o.hb,ht=hb+o.hc;F bm=o.grand?.75f:.38f,dg=o.grand?.8f:0;F cr=o.grand?.30f:.15f;
 box(f,-w-.8f,w+.8f,-d-.9f,d+.9f,-1.5f,hb,o.base,false,PAVE);if(o.st&&hb>.25f)steps(f.at(0,-d-.9f,0),W/o.bays*(o.grand?1.6f:1.0f),0,hb,hb*2.2f,o.base==MARB?MARB:BRICK,o.grand);
 F yf=-d+o.porch;int nb=o.bays;auto X=[&](int i){return -w+W*i/nb;};
 for(int i=0;i<=nb;i++){rod(f(X(i),-d,hb),f(X(i),-d,ht+bm*.3f),cr,cr*.93f,10,o.col,false);if(o.porch>0||o.open)rod(f(X(i),yf,hb),f(X(i),yf,ht),cr,cr*.93f,8,o.col,false);if(o.open)rod(f(X(i),d,hb),f(X(i),d,ht),cr,cr*.93f,8,o.col,false);}
 if(!o.open){for(int i=0;i<nb;i++){V A=f(X(i),yf,hb),B=f(X(i+1),yf,hb),u(0,0,o.hc);bool door=o.front==LAT||abs(2*i-nb+1)<=(nb>3?2:0);M->quad(A,B,B+u,A+u,door?o.front:BRICK,0,0,len(B-A),1);}
  for(int s:{-1,1})box(f,s*w-(s>0?.35f:.2f),s*w+(s>0?.2f:.35f),yf-(o.roof==0?o.porch+.35f:0),d+.15f,hb,ht+bm,o.wall);box(f,-w,w,d-.2f,d+.18f,hb,ht+bm,o.wall);box(f,-w+.02f,w-.02f,yf+.05f,d-.2f,ht-.05f,ht,DARK);}
 auto band=[&](F ex,F z0,F z1,int k){box(f,-w-ex,w+ex,-d-ex,-d+.18f,z0,z1,k,true);if(o.roof||o.open){box(f,-w-ex,w+ex,d-.18f,d+ex,z0,z1,k,true);box(f,-w-ex,-w+.18f,-d,d,z0,z1,k,true);box(f,w-.18f,w+ex,-d,d,z0,z1,k,true);}};
 band(.12f,ht-bm*.15f,ht+bm*.85f,BEAM);if(dg>0)band(.55f,ht+bm*.85f,ht+bm*.85f+dg,DOU);F ze=ht+bm*.85f+dg+(o.grand?-.05f:.16f);
 if(o.dbl){F in=o.ov+1.6f;roofRect(f,w+o.ov,d+o.ov,ze-.35f,in*.55f,1,o.tile,.45f,o.ov,GABR,in/(d+o.ov));F w2=w-1.6f,d2=d-1.6f,z2=ze+in*.40f;box(f,-w2,w2,-d2,d2,z2-1.2f,z2+.9f,BEAM,true);box(f,-w2-.4f,w2+.4f,-d2-.4f,d2+.4f,z2+.9f,z2+1.6f,DOU,true);roofRect(f,w2+o.ov*1.1f,d2+o.ov*1.1f,z2+1.35f,o.rise,o.roof==2?1:o.t1,o.tile,.5f,o.ov*1.1f,GABR);return;}
 if(o.roof==0)roofRect(f,w+.42f,d+o.ov,ze-.25f*o.ov,o.rise,0,o.tile,0,o.ov,BRICK);else roofRect(f,w+o.ov,d+o.ov,ze-.35f*o.ov*.6f,o.rise,o.roof==2?1:o.t1,o.tile,.25f+.12f*o.ov,o.ov,GABR);}
void wallSeg(V a,V b,F h,F t,int k,int tile){V d=b-a;F L=len(d);if(L<.3f)return;Fr f(a,atan2f(d.y,d.x));box(f,0,L,-t/2,t/2,-1,h,k);roofRect(f.at(L/2,0,0),L/2,t/2+.28f,h,.42f,0,tile,0,.2f,k,1,.55f);}
// 建筑轮廓拉伸
void extrude(vector<V>P,F h,int wk,int rk,F id){F A=0;int n=P.size();for(int i=0;i<n;i++){V a=P[i],b=P[(i+1)%n];A+=a.x*b.y-b.x*a.y;}if(A<0)reverse(P.begin(),P.end());F u=id*1000;for(int i=0;i<n;i++){V a=P[i],b=P[(i+1)%n];F L=len(V(b.x-a.x,b.y-a.y,0));if(L<.05f)continue;M->quad(V(a.x,a.y,-1),V(b.x,b.y,-1),V(b.x,b.y,h),V(a.x,a.y,h),wk,u,-1,u+L,h);u+=ceilf(L/3.3f)*3.3f;}
 vector<int>I(n);for(int i=0;i<n;i++)I[i]=i;auto cr=[&](V a,V b,V c){return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);};int g=0;vector<uint32_t>vi;for(auto&p:P)vi.push_back(M->vt(V(p.x,p.y,h),V(0,0,1),p.x,p.y));while(I.size()>2&&g<4000){bool ok=false;int m=I.size();for(int i=0;i<m;i++){int a=I[(i+m-1)%m],b=I[i],c=I[(i+1)%m];g++;if(cr(P[a],P[b],P[c])<=0)continue;bool in=false;for(int q:I)if(q!=a&&q!=b&&q!=c&&cr(P[a],P[b],P[q])>0&&cr(P[b],P[c],P[q])>0&&cr(P[c],P[a],P[q])>0){in=true;break;}if(in)continue;M->tri(vi[a],vi[b],vi[c],rk);I.erase(I.begin()+i);ok=true;break;}if(!ok)break;}}
