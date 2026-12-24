// 巴比伦: 组件与各处建筑. 约定: 立面 y=0 朝 -y
void strip(V a,V b,V c,V d,int k,F u0,F u1){V nn=norm(cross(b-a,d-a));auto A=M->vt(a,nn,u0,0),B=M->vt(b,nn,u1,0),C=M->vt(c,nn,u1,1),D=M->vt(d,nn,u0,1);M->tri(A,B,C,k);M->tri(A,C,D,k);}
// 水平/竖直饰带, 略凸出墙面
void hband(const Fr&f,F x0,F x1,F z,F h,F y=-.03f,int k=GLF,F asp=1){F L=x1-x0;if(L<=.01f)return;F n=max(1.f,roundf(L/h/asp*2)/2);strip(f(x0,y,z),f(x1,y,z),f(x1,y,z+h),f(x0,y,z+h),k,0,n);M->quad(f(x0,y,z+h),f(x1,y,z+h),f(x1,0,z+h),f(x0,0,z+h),GLZ);}
void vband(const Fr&f,F x,F w,F z0,F z1,F y=-.03f,int k=GLF){F n=max(1.f,roundf((z1-z0)/w*2)/2);strip(f(x+w,y,z0),f(x+w,y,z1),f(x,y,z1),f(x,y,z0),k,0,n);}
// 半圆拱缘饰带
void aband(const Fr&f,F cx,F r,F zs,F w,F y=-.03f,int k=GLF){int n=28;F T=roundf(PI*(r+w*.5f)/w*2)/2;for(int i=0;i<n;i++){F a0=PI*i/n,a1=PI*(i+1)/n;auto P=[&](F a,F q){return f(cx-cosf(a)*q,y,zs+sinf(a)*q);};strip(P(a0,r),P(a1,r),P(a1,r+w),P(a0,r+w),k,T*i/n,T*(i+1)/n);}}
void gq(const Fr&f,F x0,F x1,F z0,F z1,int k,F y=0){M->quad(f(x0,y,z0),f(x1,y,z0),f(x1,y,z1),f(x0,y,z1),k,x0+400,z0,x1+400,z1);}
void rlf(const Fr&f,int proto,F x,F z,F s,bool right,F y=0){Fr g=f.at(x,y,z);IN.push_back({proto+(right?0:1),g.o,atan2f(g.s,g.c),s,1,0,V(),0});}
// 阶梯雉堞, 沿 x
void merl(const Fr&f,F x0,F x1,F z,int k,F s=1,F sp=2.1f,F th=.55f){F L=x1-x0;int n=max(1,(int)roundf(L/(sp*s)));F w=L/n;for(int i=0;i<n;i++){F c=x0+(i+.5f)*w;for(int j=0;j<3;j++){F h=w*(.36f-.115f*j);box(f,c-h,c+h,0,th*s,z+j*.38f*s,z+(j+1)*.38f*s,k);}}}
// 带壁柱凹槽的墙面
void niches(const Fr&f,F x0,F x1,F z0,F z1,int k,F sp=5.6f,F w=2.6f,F d=.45f){F L=x1-x0;gq(f,x0,x1,z0,z1,k);int n=max(1,(int)roundf(L/sp));F s=L/n;w=min(w,s*.5f);for(int i=0;i<=n;i++){F c=x0+i*s,a=max(x0,c-w/2),b=min(x1,c+w/2);if(b-a<.1f)continue;F g=w*.10f;if(i==0||i==n)box(f,a,b,-d,.02f,z0,z1,k);else{box(f,a,c-g,-d,.02f,z0,z1,k);box(f,c+g,b,-d,.02f,z0,z1,k);box(f,c-g,c+g,-d*.5f,.02f,z0,z1,k);}}}
struct BO{int k=BBR,roof=MROOF;F sp=5.6f,w=2.6f,d=.45f;int band=-1;int mk=-1;F ms=1;bool mer=true;int sides=15;};
// 矩形大体量
void mass(const Fr&f,F x0,F x1,F y0,F y1,F z0,F z1,BO o=BO()){int mk=o.mk<0?o.k:o.mk;Fr S[4]={f.at(x0,y0,0),f.at(x1,y0,0,PI/2),f.at(x1,y1,0,PI),f.at(x0,y1,0,-PI/2)};F L[4]={x1-x0,y1-y0,x1-x0,y1-y0};
 for(int s=0;s<4;s++){if(!(o.sides>>s&1))continue;if(o.sp>0)niches(S[s],0,L[s],z0,z1-.9f,o.k,o.sp,o.w,o.d);else gq(S[s],0,L[s],z0,z1-.9f,o.k);box(S[s],-o.d-.08f,L[s]+o.d+.08f,-o.d-.10f,.05f,z1-.9f,z1,o.k);if(o.band>=0)hband(S[s],-o.d-.08f,L[s]+o.d+.08f,z1-.85f,.8f,-o.d-.14f,o.band);if(o.mer)merl(S[s].at(0,-o.d-.05f,0),-o.d,L[s]+o.d,z1,mk,o.ms);}
 M->quad(f(x0,y0,z1-.02f),f(x1,y0,z1-.02f),f(x1,y1,z1-.02f),f(x0,y1,z1-.02f),o.roof);}
// 庭院: 四臂体量, 内院 (a0,a1,b0,b1)
void courtB(const Fr&f,F x0,F x1,F y0,F y1,F a0,F a1,F b0,F b1,F h,BO o=BO()){mass(f,x0,a0,y0,y1,-1,h,o);mass(f,a1,x1,y0,y1,-1,h,o);BO q=o;mass(f,a0,a1,y0,b0,-1,h,q);mass(f,a0,a1,b1,y1,-1,h,q);M->quad(f(a0,b0,.05f),f(a1,b0,.05f),f(a1,b1,.05f),f(a0,b1,.05f),BPAV);}
void trapdoor(const Fr&f,F hw,F zs){AO_ o;(void)o;box(f,-hw,hw,-.05f,.1f,0,zs,DHOLE);}
AO_ aop(int wall,int in,F d,int back,F rim=0){AO_ o;o.wall=wall;o.in=in;o.d=d;o.back=back;o.rim=rim;o.n=18;return o;}
//---------------------------------------------------------------- 伊什塔尔门. 局部: 来者自 -y 向 +y, 城在 +y
Fr GT(V(345,724,0),PI);
// 塔面: 宽 w, 高 h, 底 z=0; 浮雕逐排交替
void tface(const Fr&f,F w,F h,F bw,bool right,int rows,F z1,F dz,F s,int per,bool txt){gq(f,0,w,0,h,GLZ);hband(f,0,w,.35f,bw);hband(f,0,w,h-bw-.25f,bw);if(txt){vband(f,.02f,bw*.62f,.35f+bw,h-bw-.25f);vband(f,w-.02f-bw*.62f,bw*.62f,.35f+bw,h-bw-.25f);}
 for(int r=0;r<rows;r++){F z=z1+r*dz;if(z+1.3f*s>h-bw-.3f)break;bool bull=r%2==0;F in=txt?bw*.62f:0.f;for(int i=0;i<per;i++){F x=in+(w-2*in)*(i+.5f)/per;rlf(f,bull?P_BULL:P_DRAG,x,z,s,right,-.005f);}}}
void gate(const Fr&f,F hw,F zs,F tw,F gap,F pj,F H,F Hm,F dep,F bw,int rows,F z1,F dz,F s,int per){F x0=hw+gap;
 AO_ o=aop(GLZ,GLZ,dep,-1);wallArch(f,-x0-.1f,x0+.1f,0,Hm,0,hw,0,zs,zs+hw,o);aband(f,0,hw,zs,bw);for(int e:{-1,1}){vband(f,e<0?-hw-bw:hw,bw,.35f,zs);}hband(f,-x0,x0,Hm-bw-.25f,bw);
 for(F y:{1.6f,dep-1.8f}){Fr g=f.at(0,y,0);aband(g,0,hw-.02f,zs,.01f);}
 {Fr b=f.at(0,dep,0,PI);wallArch(b,-x0-.1f,x0+.1f,0,Hm,0,hw,0,zs,zs+hw,aop(GLZ,GLZ,.01f,-1));aband(b,0,hw,zs,bw);}
 M->quad(f(-x0,0,Hm),f(x0,0,Hm),f(x0,dep,Hm),f(-x0,dep,Hm),MROOF);merl(f,-x0,x0,Hm,GLZ,1.05f);merl(f.at(0,dep,0,PI),-x0,x0,Hm,GLZ,1.05f);
 // 甬道内壁浮雕
 for(int e:{-1,1}){Fr g=e<0?f.at(-hw,0,0,PI/2):f.at(hw,dep,0,-PI/2);int n=max(1,(int)(dep/(s*2.6f)));for(int r=0;r<rows;r++){F z=z1+r*dz;if(z+1.2f*s>zs)break;for(int i=0;i<n;i++)rlf(g,r%2?P_DRAG:P_BULL,dep*(i+.5f)/n,z,s,e>0,-.005f);}hband(g,0,dep,.35f,bw);}
 for(int e:{-1,1}){F a=e<0?-x0-tw:x0;Fr t=f.at(a,-pj,0);bool rt=e<0;F D=dep+pj*2;tface(t,tw,H,bw,rt,rows,z1,dz,s,per,true);// 正面: 走向门洞
  Fr si=e<0?f.at(a+tw,-pj,0,PI/2):f.at(a,0,0,-PI/2);tface(si,pj,H,bw,e<0?false:true,rows,z1,dz,s,max(1,(int)(pj/(s*2.4f))),false);
  Fr so=e<0?f.at(a,dep+pj,0,-PI/2):f.at(a+tw,-pj,0,PI/2);tface(so,D,H,bw,e<0,rows,z1,dz,s,max(1,(int)(D/(s*3.f))),false);
  tface(f.at(a+tw,dep+pj,0,PI),tw,H,bw,!rt,rows,z1,dz,s,per,true);Fr sb=e<0?f.at(a+tw,dep,0,PI/2):f.at(a,dep+pj,0,-PI/2);gq(sb,0,pj,0,H,GLZ);gq(e<0?f.at(a+tw,0,0,PI/2):f.at(a,dep,0,-PI/2),0,dep,Hm,H,GLZ);
  // 顶: 出挑 + 雉堞
  Fr c=f.at(a,-pj,0);box(c,-.25f,tw+.25f,-.25f,D+.25f,H,H+.55f,GLZ,false,MROOF);Fr S[4]={c.at(0,-.25f,0),c.at(tw+.25f,0,0,PI/2),c.at(tw,D+.25f,0,PI),c.at(-.25f,D,0,-PI/2)};F L[4]={tw,D,tw,D};for(int q=0;q<4;q++)merl(S[q],-.25f,L[q]+.25f,H+.55f,GLZ,1.05f);}}
void lionWall(const Fr&f,F L,F H,F T,bool right){// 迎神道墙: 下部釉砖狮带, 上部烧砖壁柱
 gq(f,0,L,0,3.7f,GLZ);hband(f,0,L,.30f,.62f);hband(f,0,L,2.72f,.62f);int n=roundf(L/3.05f);for(int i=0;i<n;i++)rlf(f,P_LION,(i+.5f)*L/n,1.26f,1.16f,right,-.005f);box(f,0,L,-.10f,.02f,3.62f,3.86f,GLZ);
 niches(f.at(0,.12f,0),0,L,3.8f,H-1.0f,BBR,7.6f,3.2f,.42f);box(f,0,L,-.36f,.3f,H-1.0f,H,BBR);hband(f,0,L,H-.92f,.80f,-.40f);merl(f.at(0,-.34f,0),0,L,H,GLZ,1.1f);M->quad(f(0,0,H-.02f),f(L,0,H-.02f),f(L,T,H-.02f),f(0,T,H-.02f),MROOF);Fr b=f.at(L,T,0,PI);gq(b,0,L,0,H,BBR);merl(b,0,L,H,BBR,1.1f);for(int e:{0,1}){Fr g=e?f.at(L,0,0,PI/2):f.at(0,T,0,-PI/2);gq(g,0,T,0,H,BBR);merl(g,0,T,H,BBR,1.1f);}}
void cityWall(V a,V b,F H,F T,F gap,F tw,F tp,F th,int k){V d=b-a;F L=len(d);Fr f(a,atan2f(d.y,d.x));BO o;o.k=k;o.sp=0;o.roof=MROOF;gq(f,0,L,-1,H,k);gq(f.at(L,T,0,PI),0,L,-1,H,k);M->quad(f(0,0,H),f(L,0,H),f(L,T,H),f(0,T,H),MROOF);merl(f,0,L,H,k,1.4f);int n=roundf(L/gap);for(int i=0;i<n;i++){F x=(i+.5f)*L/n;o.sp=4;o.w=1.6f;o.d=.3f;mass(f,x-tw/2,x+tw/2,-tp,T+tp,-1,H+th,o);}}
//---------------------------------------------------------------- 王宫. 主院立面 TF: 局部 -y 朝院
Fr TF(V(150,612,0),PI);
void throne(const Fr&f){const F H=14.2f;auto seg=[&](F x0,F x1,F cx,F hw,F zs){wallArch(f.at(0,0,0),x0,x1,0,H,cx,hw,0,zs,zs+hw,aop(GLC,PLW,6,-1));aband(f,cx,hw,zs,.62f);for(int e:{-1,1})vband(f,e<0?cx-hw-.62f:cx+hw,.62f,0,zs);};
 // qd 的 u 偏移 500 -> 立柱周期 4.2: 500/4.2 非整, 以整体平移解决
 seg(-30,-9.0f,-14.7f,1.6f,4.6f);seg(-9.0f,9.0f,0,2.9f,6.6f);seg(9.0f,30,14.7f,1.6f,4.6f);box(f,-30,30,-.22f,6,H-1.0f,H,GLZ,false,MROOF);hband(f,-30,30,H-.95f,.85f,-.27f);merl(f.at(0,-.2f,0),-30,30,H,GLZ,1.15f);
 auto lions=[&](F a,F b,bool r){int n=roundf((b-a)/2.55f);for(int i=0;i<n;i++)rlf(f,P_LION,a+(i+.5f)*(b-a)/n,1.22f,1.12f,r,-.005f);};lions(-29.6f,-17.1f,true);lions(-12.3f,-3.7f,true);lions(3.7f,12.3f,false);lions(17.1f,29.6f,false);
 // 殿内
 F W=26,D=17;Fr g=f.at(0,6,0);gq(g.at(-W,0,0,PI/2),0,D,0,12,PLW);gq(g.at(W,D,0,-PI/2),0,D,0,12,PLW);gq(g.at(-W,D,0),0,2*W,0,12,PLW);wallArch(g.at(0,-.02f,0,0),-W,W,12.5f,12.6f,0,.1f,12.5f,12.5f,12.55f,aop(PLW,PLW,.1f,-1));
 M->quad(g(-W,0,.06f),g(W,0,.06f),g(W,D,.06f),g(-W,D,.06f),LIME);for(int i=0;i<26;i++){F x=-W+1+i*2.f;box(g,x-.22f,x+.22f,0,D,11.5f,12.f,TMBR);}M->quad(g(-W,D,12),g(W,D,12),g(W,0,12),g(-W,0,12),TMBR);
 for(int s=0;s<3;s++)box(g,-3.2f+s*.5f,3.2f-s*.5f,D-4.4f+s*.7f,D,0,.32f*(s+1),LIME);box(g,-.6f,.6f,D-1.9f,D-1.1f,.96f,1.6f,GOLD);box(g,-.6f,.6f,D-1.25f,D-1.05f,1.6f,2.5f,GOLD);box(g,-.75f,-.6f,D-1.9f,D-1.05f,.96f,2.0f,TMBR);box(g,.6f,.75f,D-1.9f,D-1.05f,.96f,2.0f,TMBR);hband(g.at(0,D-.55f,0),-3.4f,3.4f,4.6f,1.f,-.05f,GLP);gq(g.at(0,D-.55f,0),-3.4f,3.4f,.9f,4.6f,GLZ);box(g,-3.4f,3.4f,D-.55f,D,.9f,5.6f,GLZ);{Fr k=g.at(0,D-2.35f,.96f);IN.push_back({P_PRS,k.o,atan2f(k.s,k.c),1.12f,1,0,V(),0});for(int e:{-1,1}){Fr q=g.at(e*2.0f,D-3.4f,.64f);IN.push_back({P_GRD,q.o,atan2f(q.s,q.c),1.05f,1,0,V(),0});}}
 for(int e:{-1,1})for(int i=0;i<3;i++){V p=g(e*(4.2f+6.5f*i),D-3.2f,0);rod(p,p+V(0,0,1.9f),.05f,.05f,6,BRNZ);lathe(Fr(p+V(0,0,1.9f)),{{.05f,0},{.34f,.16f},{.30f,.18f}},12,BRNZ,false);IN.push_back({P_FLM,p+V(0,0,2.0f),0,1.4f,1,0,V(),0});lamp(p+V(0,0,2.6f),V(1.f,.60f,.28f)*55);}for(int e:{-1,0,1})lamp(g(e*3.f,D-6.5f,7.5f),V(1.f,.66f,.36f)*90);}
void palace(){BO o;o.k=PLW;o.roof=MROOF;o.sp=5.2f;o.w=2.4f;o.band=GLF;o.mk=PLW;o.ms=1.1f;Fr f;const F Y0=530,Y1=708;
 // 主院
 mass(f,108,120,Y0,Y1,-1,15,o);mass(f,180,192,Y0,Y1,-1,15,o);{BO q=o;q.sides=5;mass(f,120,180,Y0,589,-1,13.5f,q);}
 throne(TF);
 // 北臂, 中有门道 (镜头由此入)
 {BO q=o;q.sides=15;mass(f,120,145.4f,667,Y1,-1,13.5f,q);mass(f,154.6f,180,667,Y1,-1,13.5f,q);Fr g(V(150,667,0));for(F y:{0.f,12.f,41.f}){Fr a=g.at(0,y,0,y>0&&y<20?0:0);wallArch(a,-4.7f,4.7f,0,14.4f,0,2.9f,0,6.0f,8.9f,aop(PLW,PLW,2.2f,-1));wallArch(a.at(0,2.2f,0,PI),-4.7f,4.7f,0,14.4f,0,2.9f,0,6.0f,8.9f,aop(PLW,PLW,.02f,-1));}
  Fr n(V(150,667,0),0);aband(n,0,2.9f,6.0f,.6f);for(int e:{-1,1})vband(n,e<0?-3.5f:2.9f,.6f,0,6.0f);hband(n,-4.6f,4.6f,12.6f,.8f,-.5f);merl(n.at(0,-.4f,0),-4.6f,4.6f,14.4f,GLZ,1.1f);M->quad(f(145,667,14.38f),f(155,667,14.38f),f(155,Y1,14.38f),f(145,Y1,14.38f),MROOF);for(int e:{-1,1})gq(g.at(e*4.65f,e<0?0.f:41.f,0,e<0?PI/2:-PI/2),0,41,0,10.5f,PLW);M->quad(g(-4.7f,41,10.4f),g(4.7f,41,10.4f),g(4.7f,0,10.4f),g(-4.7f,0,10.4f),TMBR);}
 M->quad(f(119,606,.05f),f(181,606,.05f),f(181,Y1+3,.05f),f(119,Y1+3,.05f),LIME);
 // 其余四院
 auto ct=[&](F x0,F x1,F a0,F a1,F b0,F b1,F h){courtB(f,x0,x1,Y0,Y1,a0,a1,b0,b1,h,o);};ct(192,256,206,244,596,662,13);ct(256,330,272,316,600,670,14.5f);ct(56,108,66,98,604,660,13);ct(12,56,20,48,606,654,12.5f);
 for(auto q:{V(98,560,17),V(200,560,17),V(262,690,18.5f),V(20,690,17.5f),V(323,545,18.5f)}){BO t=o;t.sp=3.6f;t.w=1.5f;mass(f,q.x-6,q.x+6,q.y-6,q.y+6,-1,q.z+2,t);}
 for(int i=0;i<16;i++){F x=i<8?272+6.0f*i:206+5.2f*(i-8);IN.push_back({P_PALM+i%3,V(x,h01(i,3)<.5f?612.f:650.f,0),(F)i,.9f,1,0,V(),0});}
 // 院中盆树
 for(int e:{-1,1})for(int i=0;i<3;i++){V p(150+e*24.5f,622.f+i*15,0);box(Fr(p),-1.1f,1.1f,-1.1f,1.1f,0,.7f,BBR,false,SOIL);IN.push_back({P_PALM+(i%2),p+V(0,0,.6f),(F)i*2,.62f,1,0,V(),0});for(int j=0;j<4;j++)IN.push_back({P_SHR+j%2,p+V(j&1?.7f:-.7f,j&2?.7f:-.7f,.55f),(F)j,.62f,1,0,V(),0});}}
//---------------------------------------------------------------- 埃特曼安基
void rcs(const Fr&f,F W,F z0,F z1,int k,int tk,F bnd,F sp,F w,F d,F ms,int mk){Fr S[4]={f.at(-W,-W,0),f.at(W,-W,0,PI/2),f.at(W,W,0,PI),f.at(-W,W,0,-PI/2)};F bh=max(1.f,(z1-z0)*.075f);for(int s=0;s<4;s++){niches(S[s],0,2*W,z0,z1-bh,k,sp,w,d);box(S[s],-d-.1f,2*W+d+.1f,-d-.12f,.05f,z1-bh,z1,k);if(bnd>0)hband(S[s],-d-.1f,2*W+d+.1f,z1-bh*.9f,bh*.8f,-d-.17f);merl(S[s].at(0,-d-.06f,0),-d,2*W+d,z1,mk,ms);}M->quad(f(-W,-W,z1),f(W,-W,z1),f(W,W,z1),f(-W,W,z1),tk);}
const F TZ[8]={0,33,51,57,63,69,75,90};
void flight(const Fr&f,F w,F run,F z0,F z1,int k,int ks,bool rail_=true){// 顶边 y=0, 向 -y 下降; 实心
 int n=roundf((z1-z0)/.22f);F r=run/n,dz=(z1-z0)/n;for(int i=0;i<n;i++){F y1=-i*r,y0=-(i+1)*r,z=z1-i*dz;M->quad(f(-w/2,y0,z),f(w/2,y0,z),f(w/2,y1,z),f(-w/2,y1,z),ks);M->quad(f(-w/2,y0,z-dz),f(w/2,y0,z-dz),f(w/2,y0,z),f(-w/2,y0,z),ks);}
 for(int e:{-1,1}){F x=e*(w/2+.55f);F a=x-.55f,b=x+.55f,hp=rail_?1.05f:.05f;auto P=[&](F X,F t,F up){return f(X,-run*t,mix(z1,z0,t)+up);};M->quad(P(a,1,hp),P(b,1,hp),P(b,0,hp),P(a,0,hp),k);V A=f(e<0?a:b,-run,z0-1),B=f(e<0?a:b,0,z0-1);{V p[4]={A,B,P(e<0?a:b,0,hp),P(e<0?a:b,1,hp)};int m=24;for(int i=0;i<m;i++){F t0=i/(F)m,t1=(i+1)/(F)m;F X=e<0?a:b;V q0=f(X,-run*(1-t0),z0-1),q1=f(X,-run*(1-t1),z0-1),q2=P(X,1-t1,hp),q3=P(X,1-t0,hp);auto nn=norm(f(e,0,0)-f(0,0,0));auto i0=M->vt(q0,nn,run*t0,z0-1),i1=M->vt(q1,nn,run*t1,z0-1),i2=M->vt(q2,nn,run*t1,mix(z0,z1,t1)+hp),i3=M->vt(q3,nn,run*t0,mix(z0,z1,t0)+hp);M->tri(i0,i1,i2,k);M->tri(i0,i2,i3,k);}(void)p;}
  F X=e<0?b:a;M->quad(P(X,1,-.3f),P(X,0,-.3f),P(X,0,hp),P(X,1,hp),k);M->quad(f(a,-run,z0-1),f(b,-run,z0-1),P(b,1,hp),P(a,1,hp),k);}}
void tower(){Fr f;const F W[6]={45.75f,39,30,25.5f,21,16.5f};const V T(0);for(int i=0;i<6;i++)rcs(f,W[i],TZ[i]-(i?0:1),TZ[i+1],BBR,BPAV,1,i==0?8.3f:i==1?7.8f:6.f,i==0?4.4f:i==1?4.f:3.0f,i==0?.95f:i==1?.8f:.5f,i<2?1.6f:1.25f,i<2?BBR:GLZ);
 // 顶庙: 蓝釉
 {F w=12,d=11.2f,z0=75,z1=88.4f;Fr S[4]={f.at(-w,-d,0),f.at(w,-d,0,PI/2),f.at(w,d,0,PI),f.at(-w,d,0,-PI/2)};F L[4]={2*w,2*d,2*w,2*d};for(int s=0;s<4;s++){if(s==0)wallArch(S[s],0,2*w,z0,z1,w,1.9f,z0,z0+4.6f,z0+6.5f,aop(GLZ,GLZ,3,DHOLE));else gq(S[s],0,L[s],z0,z1,GLZ);for(int e:{0,1}){F a=e?L[s]-4.2f:0;box(S[s],a,a+4.2f,-.8f,.05f,z0,z1,GLZ);hband(S[s],a,a+4.2f,z0+.5f,.9f,-.86f);}for(F x=6.2f;x<L[s]-5.5f;x+=3.4f)if(s||fabsf(x-w)>3.f)box(S[s],x-.55f,x+.55f,-.4f,.05f,z0,z1-1.4f,GLZ);hband(S[s],-.8f,L[s]+.8f,z1-1.5f,1.3f,-.9f,GLP);box(S[s],-.85f,L[s]+.85f,-.86f,.05f,z1-1.6f,z1+.1f,GLZ);merl(S[s].at(0,-.85f,0),-.85f,L[s]+.85f,z1+.1f,GOLD,1.15f);}aband(S[0],w,1.9f,z0+4.6f,.7f);M->quad(f(-w,-d,z1),f(w,-d,z1),f(w,d,z1),f(-w,d,z1),MROOF);}
 // 台阶: 中央直上一层, 两翼贴南墙
 flight(f.at(0,-45.75f-.6f,0),9,61,0,33,BBR,BBR);for(int e:{-1,1}){Fr g=f.at(e*6.2f,-45.75f-5.4f,0,e<0?-PI/2:PI/2);flight(g,8.2f,39,0,33,BBR,BBR);}
 box(f,-11.5f,11.5f,-56.0f,-45.7f,30.5f,33,BBR,false,BPAV);
 for(int e:{-1,1}){flight(f.at(e*3,-39-2.1f,0,e<0?-PI/2:PI/2),3.0f,28,33,51,BBR,BBR);}
 F q[5]={51,57,63,69,75};F wy[5]={30,25.5f,21,16.5f,0};for(int i=0;i<4;i++)flight(f.at(0,-wy[i]+.2f,0),5.0f,3.9f+ (i<0),q[i],q[i+1],BBR,BBR);}
void temenos(){BO o;o.k=BBR;o.sp=6.5f;o.w=3;o.ms=1.2f;const F X0=-98,X1=326,Y0=-196,Y1=330,T=13;Fr f;mass(f,X0,X0+T,Y0,Y1,-1,10,o);mass(f,X1-T,X1,Y0,Y1,-1,10,o);mass(f,X0+T,X1-T,Y1-T,Y1,-1,10,o);
 // 南墙: 三座门
 F gx[3]={-40,0,190},prev=X0+T;for(int i=0;i<3;i++){F g=gx[i];if(i!=1){mass(f,prev,g-12,Y0,Y0+T,-1,10,o);}else mass(f,prev,g-12,Y0,Y0+T,-1,10,o);prev=g+12;if(i==0){mass(f,g-12,g+12,Y0,Y0+T,-1,10,o);continue;}for(int e:{-1,1}){BO t=o;t.sp=3.4f;t.w=1.5f;t.band=GLF;t.mk=GLZ;F a=e<0?g-13:g+4.4f;mass(f,a,a+8.6f,Y0-3,Y0+T+3,-1,17,t);}Fr a(V(g,Y0,0));wallArch(a,-4.5f,4.5f,0,13,0,2.8f,0,6,8.8f,aop(GLZ,BBR,T,-1));aband(a,0,2.8f,6,.7f);wallArch(a.at(0,T,0,PI),-4.5f,4.5f,0,13,0,2.8f,0,6,8.8f,aop(GLZ,BBR,.02f,-1));M->quad(a(-4.5f,0,13),a(4.5f,0,13),a(4.5f,T,13),a(-4.5f,T,13),MROOF);merl(a,-4.5f,4.5f,13,GLZ);}
 mass(f,prev,X1-T,Y0,Y0+T,-1,10,o);
 // 东侧仓库与北院隔墙
 courtB(f,170,300,-120,40,190,280,-95,15,9,o);courtB(f,170,300,70,290,190,280,95,265,9.5f,o);mass(f,X0+T,170,120,128,-1,8,o);courtB(f,-70,60,170,300,-48,38,190,280,8.5f,o);
 M->quad(f(X0+T,Y0+T,.04f),f(170,Y0+T,.04f),f(170,120,.04f),f(X0+T,120,.04f),BPAV);M->quad(f(170,Y0+T,.03f),f(X1-T,Y0+T,.03f),f(X1-T,Y1-T,.03f),f(170,Y1-T,.03f),BPAV);M->quad(f(X0+T,128,.03f),f(170,128,.03f),f(170,Y1-T,.03f),f(X0+T,Y1-T,.03f),BPAV);
 for(int i=0;i<13;i++)IN.push_back({P_PALM+i%3,V(-70+11.f*i,108,0),(F)i,.95f,1,0,V(),0});
 // 倒影池, 神道, 祭坛, 棚
 auto pool=[&](F x0,F x1,F y0,F y1){F w=.9f;box(f,x0-w,x0,y0-w,y1+w,0,.28f,LIME);box(f,x1,x1+w,y0-w,y1+w,0,.28f,LIME);box(f,x0,x1,y0-w,y0,0,.28f,LIME);box(f,x0,x1,y1,y1+w,0,.28f,LIME);M->quad(f(x0,y0,.14f),f(x1,y0,.14f),f(x1,y1,.14f),f(x0,y1,.14f),WATR);};
 auto pav=[&](F x0,F x1,F y0,F y1,F z,int k){M->quad(f(x0,y0,z),f(x1,y0,z),f(x1,y1,z),f(x0,y1,z),k);};
 for(int e:{-1,1}){F a=e<0?-34:13,b=e<0?-13:34;pool(a,b,-172,-121);for(int i=0;i<7;i++){V p(e*38.5f,-171.f+8*i,0);IN.push_back({P_PALM+(i+e+1)%3,p,(F)i,.82f+.12f*h01(i,e+5),1,0,V(),0});box(Fr(p),-.9f,.9f,-.9f,.9f,0,.4f,LIME,false,SOIL);put(P_SHR+i%2,Fr(p+V(0,0,.3f)),.7f);}}
 pav(-8.6f,8.6f,Y0+T,-107,.07f,LIME);for(int e:{-1,1})pav(e<0?-10.4f:8.6f,e<0?-8.6f:10.4f,Y0+T,-107,.07f,BREC);pav(-62,62,-107,-98,.06f,LIME);pav(-62,-53,-98,62,.06f,LIME);pav(53,62,-98,62,.06f,LIME);pav(-62,62,53,62,.06f,LIME);pav(62,170,-24,-15,.06f,LIME);pav(-45,45,62,120,.05f,LIME);
 for(auto q:{V(78,-60,1.2f),V(80,30,1.f),V(-74,-20,1.f),V(-74,60,1.f),V(120,-80,1.4f),V(120,60,1.2f)}){for(int s=0;s<3;s++)box(f,q.x-(4-s)*q.z,q.x+(4-s)*q.z,q.y-(4-s)*q.z,q.y+(4-s)*q.z,s*.7f,(s+1)*.7f,s==2?LIME:BBR);}
 for(int i=0;i<20;i++){F x=i<10?92+7.6f*i:-80+7.2f*(i-10),y=i<10?103:96;if(i>=10&&fabsf(x)<9)continue;Fr g(V(x,y,0),.05f*sinf(i*9));for(int a:{-1,1})for(int b:{-1,1})rod(g(a*2.6f,b*2.f,0),g(a*2.6f,b*2.f,2.6f),.07f,.07f,5,WOOD,false);M->quad(g(-3.1f,-2.5f,2.5f),g(3.1f,-2.5f,2.5f),g(3.1f,2.5f,2.8f),g(-3.1f,2.5f,2.8f),i%3?MAT_:SAIL);for(int k=0;k<4;k++)lathe(g.at(-1.5f+k,.8f*sinf(k*5.f),0),{{.10f,0},{.26f,.22f},{.24f,.5f},{.11f,.66f},{.14f,.72f}},8,JAR,true,2);}
 for(int i=0;i<46;i++){F x=mix(196.f,276.f,h01(i,61)),y=i&1?mix(-90.f,10.f,h01(i,62)):mix(100.f,260.f,h01(i,62));Fr g(V(x,y,0),h01(i,63)*6);if(i%3==0)IN.push_back({P_PALM+i%3,V(x,y,0),(F)i,.9f,1,0,V(),0});else{M->quad(g(-2.8f,-2.2f,2.4f),g(2.8f,-2.2f,2.4f),g(2.8f,2.2f,2.7f),g(-2.8f,2.2f,2.7f),MAT_);for(int a:{-1,1})for(int b:{-1,1})rod(g(a*2.4f,b*1.9f,0),g(a*2.4f,b*1.9f,2.5f),.07f,.07f,5,WOOD,false);}}
 // 埃萨吉拉
 BO e=o;e.k=PLW;e.band=GLF;e.mk=GLZ;e.sp=5;courtB(f,-60,27,-379,-300,-34,1,-356,-322,18,e);courtB(f,27,66,-379,-262,36,57,-360,-285,13,e);for(auto q:{V(-17,-298,24),V(-58,-340,22),V(25,-340,22)})mass(f,q.x-7,q.x+7,q.y-6,q.y+6,-1,q.z,e);
 // 城内小庙
 BO m=o;m.k=PLW;m.sp=4.4f;m.w=2;for(auto q:{V(412,659,0),V(592,285,0),V(770,10,0),V(960,510,0),V(-570,155,0),V(-692,-270,0),V(590,-390,0),V(920,-525,0)})courtB(f,q.x-24,q.x+24,q.y-26,q.y+26,q.x-9,q.x+9,q.y-10,q.y+12,11,m);}
void bridge(){for(int i=0;i<8;i++){F x=-226+i*15.6f;vector<V>P={V(x-4.5f,-226,0),V(x+4.5f,-226,0),V(x+4.5f,-207,0),V(x,-200,0),V(x-4.5f,-207,0)};extrude(P,2.0f,LIME,LIME,.1f*i);for(auto&q:P)(void)q;for(size_t k=0;k<P.size();k++){V a=P[k],b=P[(k+1)%P.size()];M->quad(V(a.x,a.y,-10),V(b.x,b.y,-10),V(b.x,b.y,0),V(a.x,a.y,0),LIME);}}
 for(int j=0;j<7;j++)box(Fr(),-240,-104,-222+j*2.2f-.3f,-222+j*2.2f+.3f,2.0f,2.5f,WOOD);box(Fr(),-240,-104,-223.5f,-207.5f,2.5f,2.75f,TMBR);for(F y:{-223.3f,-207.7f}){for(int i=0;i<46;i++)box(Fr(),-240+i*3-.09f,-240+i*3+.09f,y-.09f,y+.09f,2.7f,3.8f,WOOD);box(Fr(),-240,-104,y-.07f,y+.07f,3.7f,3.85f,WOOD);}}
void quays(){// 河岸砖堤
 for(int e:{0,1}){V a=e?V(-111.5f,-790,0):V(-232.5f,760,0),b=e?V(-111.5f,770,0):V(-232.5f,-790,0);V d=b-a;F L=len(d);Fr f(a,atan2f(d.y,d.x));// 面朝河
  Fr g=e?Fr(b,-PI/2):Fr(b,PI/2);gq(g,0,L,-10,.9f,BBR);box(g,0,L,-.25f,1.4f,.2f,.95f,LIME);int n=L/26;for(int i=0;i<n;i++){F x=(i+.5f)*L/n;box(g,x-2.2f,x+2.2f,-.8f,.3f,-10,.95f,BBR);}(void)f;
  for(int i=0;i<9;i++){F x=60+i*165.f;flight(g.at(x,-.3f,0,PI/2),2.6f,9,-5.2f,.4f,BBR,LIME,false);}}}
//---------------------------------------------------------------- 空中花园. 局部: 河在 -y, 台地向 +y 升高; x 沿河
Fr HGN(V(-108,662,0),-PI/2);
const F GZ[6]={0,8.0f,14.8f,21.2f,27.2f,32.6f};const F GS=10.6f;const F HW_=112.f/15;
vector<Inst>WF0;Mesh WFM;
void fall(const Fr&f,F x,F w,F y,F z0,F z1,F out){Mesh*o=M;M=&WFM;M->patch(10,14,[&](F u,F v){F X=x+(u-.5f)*w;return f(X,y-out*sqrtf(v)-.05f*sinf(u*23),mix(z1,z0,v));},WFALL,[&](F u,F v,V,F&a,F&b){a=x+u*w;b=v*(z1-z0);});M=o;}
void plant(const Fr&f,F x,F y,F z,int seed,F d){F r=h01(seed,1);int k;F s;if(r<.40f){k=P_SHR+(h01(seed,2)<.45f);s=.8f+.9f*h01(seed,3);}else if(r<.62f){k=P_TREE+(int)(h01(seed,4)*2.99f);s=.42f+.35f*h01(seed,3);}else if(r<.84f){k=P_PALM+(int)(h01(seed,4)*2.99f);s=.55f+.35f*h01(seed,3);}else{k=P_COL+(h01(seed,4)<.5f);s=1.3f+1.2f*h01(seed,3);}if(d<2.4f&&k!=P_SHR&&k!=P_SHR+1){k=P_SHR;s=1;}Fr g=f.at(x,y,z,h01(seed,5)*6.28f);put(k,g,s);}
void gardens(){const Fr&f=HGN;const F HX=56;// 半宽
 for(int i=0;i<5;i++){F z0=GZ[i],z1=GZ[i+1],y0=4+i*GS,hx=HX-i*6.6f,Y1=92;F H=z1-z0;F sp=i==0?HW_:i==1?6.6f:5.8f,hw=i==0?2.7f:i==1?2.2f:1.95f,zs=i==0?3.9f:H-hw-1.15f-.45f;
  auto arcade=[&](const Fr&g,F L,bool deep,int s){int n=roundf(L/sp);F w=L/n;for(int k=0;k<n;k++){F c=(k+.5f)*w;bool open=!(i==0&&s==0&&k>0&&k<n-1)?false:true;wallArch(g,k*w,(k+1)*w,z0,z1,c,hw,z0+.02f,z0+zs,z0+zs+hw,aop(BBR,BBR,deep?(open?1.8f:7.f):4.f,open?-1:DHOLE));box(g,k*w-.55f,k*w+.55f,-.35f,.05f,z0,z1-.9f,LIME);box(g,k*w-.75f,k*w+.75f,-.45f,.05f,z0+zs-.25f,z0+zs+.15f,LIME);}
   box(g,-.5f,L+.5f,-.55f,.3f,z1-1.0f,z1-.12f,LIME);hband(g,-.5f,L+.5f,z1-.98f,.8f,-.58f);
   // 种植槽 + 垂藤
   box(g,-.4f,L+.4f,-.40f,.05f,z1-.12f,z1+.75f,BBR);box(g,-.4f,L+.4f,1.9f,2.15f,z1-.12f,z1+.6f,BBR);M->quad(g(0,0,z1+.55f),g(L,0,z1+.55f),g(L,1.95f,z1+.55f),g(0,1.95f,z1+.55f),SOIL);
   for(F x=1.2f;x<L-1;x+=2.0f){int sd=(int)(x*13)+i*977+s*131;if(h01(sd,9)<.80f)put(P_VINE+(h01(sd,8)<.5f),g.at(x,-.42f,z1+.62f),.85f+.55f*h01(sd,7),(i==0?1.15f:.95f));if(h01(sd,6)<.95f)put(P_SHR+(h01(sd,5)<.5f),g.at(x+.5f,.8f,z1+.5f,sd),.75f+.6f*h01(sd,4));}
   for(F x=3.5f;x<L-3;x+=6.9f){int sd=(int)(x*17)+i*577+s*331;F r=h01(sd,1);if(r<.46f)put(P_PALM+sd%3,g.at(x,1.f,z1+.5f,r*9),.36f+.20f*h01(sd,2));else if(r<.68f)put(P_COL+sd%2,g.at(x,1.f,z1+.5f,r*9),1.1f+.7f*h01(sd,2));else if(r<.86f)put(P_TREE+sd%3,g.at(x,1.1f,z1+.5f,r*9),.26f+.14f*h01(sd,2));}};
  arcade(f.at(-hx,y0,0),2*hx,true,0);arcade(f.at(hx,y0,0,PI/2),Y1-y0,false,1);arcade(f.at(-hx,Y1,0,-PI/2),Y1-y0,false,2);{Fr g=f.at(hx,Y1,0,PI);gq(g,0,2*hx,z0,z1,BBR);}
  M->quad(f(-hx,y0,z1),f(hx,y0,z1),f(hx,Y1,z1),f(-hx,Y1,z1),i==4?BPAV:BPAV);
  // 台面散植
  F ny=i<4?y0+GS:Y1;int m=i<4?34:190;for(int k=0;k<m;k++){int sd=k+i*3001;F x=(h01(sd,41)*2-1)*(hx-3),y=mix(y0+4.5f,(i<4?ny-2.4f:ny-3),h01(sd,42));if(fabsf(x)<5.5f)continue;F e=min(hx-fabsf(x),9.f);plant(f,x,y,z1,sd,e);}
  if(i<4)for(int k=0;k<12;k++){int sd=k+i*911+50000;for(int e:{-1,1}){F y=mix(ny,Y1-3,h01(sd,43)),x=e*(hx-3.0f-2.f*h01(sd,44+e));plant(f,x,y,z1,sd,3);}}
  // 中央水阶: 跌水与池
  box(f,-4.4f,4.4f,y0-.9f,y0+3.2f,z1-.1f,z1+.55f,LIME);M->quad(f(-3.9f,y0-.5f,z1+.57f),f(3.9f,y0-.5f,z1+.57f),f(3.9f,y0+2.8f,z1+.57f),f(-3.9f,y0+2.8f,z1+.57f),WATR);
  F pb=i?y0-3.2f:-0.5f;fall(f,0,i?6.2f:5.6f,y0-.95f,z0+(i?.45f:.35f),z1+.60f,1.1f);box(f,-5.0f,5.0f,pb-.4f,y0-.1f,z0,z0+.42f,LIME);M->quad(f(-4.6f,pb,z0+.45f),f(4.6f,pb,z0+.45f),f(4.6f,y0-.1f,z0+.45f),f(-4.6f,y0-.1f,z0+.45f),WATR);
  for(int e:{-1,1}){F x=e*hx*.56f;x=(roundf((x+hx)/(2*hx/roundf(2*hx/sp))))*(2*hx/roundf(2*hx/sp))-hx;x+=e*sp*.5f;if(i==0)x=(x>0?1:-1)*HW_*4;fall(f,x,1.6f+.6f*(i==0),y0-.66f,z0+.3f,z1+.62f,.7f);box(f,x-1.6f,x+1.6f,y0-3.0f,y0-.45f,z0,z0+.38f,LIME);M->quad(f(x-1.35f,y0-2.75f,z0+.40f),f(x+1.35f,y0-2.75f,z0+.40f),f(x+1.35f,y0-.45f,z0+.40f),f(x-1.35f,y0-.45f,z0+.40f),WATR);box(f,x-1.3f,x+1.3f,y0-.72f,y0+.1f,z1+.40f,z1+.60f,LIME);}
  // 两翼台阶
  if(i<4)for(int e:{-1,1})flight(f.at(e*(hx*.30f+3),y0+GS-.3f,0),2.6f,min(GS-2.6f,(GZ[i+2]-z1)*1.3f),z1,GZ[i+2],BBR,LIME);}
 // 顶亭
 {Fr g=f.at(0,84,GZ[5]);for(int a=0;a<6;a++)for(int b=0;b<3;b++)if(a==0||a==5||b==0||b==2)rod(g((a-2.5f)*4,(b-1)*5,0),g((a-2.5f)*4,(b-1)*5,5),.38f,.32f,12,TMBR);box(g,-11.2f,11.2f,-6.2f,6.2f,5,5.7f,TMBR);hband(g.at(0,-6.2f,0),-11.2f,11.2f,5.05f,.6f);box(g,-11.6f,11.6f,-6.6f,6.6f,5.7f,6.2f,BBR,false,MROOF);merl(g.at(0,-6.6f,0),-11.6f,11.6f,6.2f,GLZ,.9f);for(int i=0;i<11;i++)put(P_VINE+i%2,g.at(-10+2.f*i,-6.6f,6.1f),.9f);}
 // 底层拱厅: 柱阵 + 筒拱 (主镜头 6 在此)
 {const F hx=HX,y0=4,Y=38;int n=15;F w=2*hx/n;for(int k=0;k<n;k++){F c=-hx+(k+.5f)*w;int m=22;for(int i=0;i<m;i++){F a0=PI*i/m,a1=PI*(i+1)/m,r=2.7f;auto P=[&](F a,F y){return f(c+cosf(a)*r,y,3.9f+sinf(a)*r);};V A=P(a0,y0),B=P(a1,y0),C_=P(a1,Y),D=P(a0,Y);auto nn=[&](F a){V z=f(-cosf(a),0,0)-f(0,0,0);return norm(V(z.x,z.y,-sinf(a)));};F L=Y-y0;auto q=M->vt(A,nn(a0),0,a0*r),s=M->vt(B,nn(a1),0,a1*r),t=M->vt(C_,nn(a1),L,a1*r),x=M->vt(D,nn(a0),L,a0*r);M->tri(q,s,t,BBR);M->tri(q,t,x,BBR);}
   for(int j=0;j<=6;j++){F y=y0+1.2f+j*5.4f;if(j)box(f,-hx+k*w-1.05f,-hx+k*w+1.05f,y-1.05f,y+1.05f,0,3.95f,BBR);if(j)box(f,-hx+k*w-1.2f,-hx+k*w+1.2f,y-1.2f,y+1.2f,3.45f,3.95f,LIME);}
   box(f,-hx+k*w-1.05f,-hx+k*w+1.05f,y0+.5f,Y,3.9f,4.0f,BBR);}
  gq(f.at(0,Y,0),-hx,hx,0,8,BBR);M->quad(f(-hx,-14,.04f),f(hx,-14,.04f),f(hx,Y,.04f),f(-hx,Y,.04f),LIME);
  for(int e:{-1,1})box(f,e<0?-.95f:.75f,e<0?-.75f:.95f,5.2f,34,0,.16f,LIME);M->quad(f(-.75f,5.2f,.09f),f(.75f,5.2f,.09f),f(.75f,34,.09f),f(-.75f,34,.09f),WATR);
  for(int k=0;k<6;k++)for(int e:{-1,1}){if(k>(e<0?0:2))continue;F y=10.6f+5.4f*k;Fr g=f.at(e*2.35f,y-3.9f+3.9f,0);(void)g;put(P_SHR+(k+e)%2,f.at(e*2.0f,y+1.9f,.45f,k*2+e),.62f);lathe(f.at(e*2.0f,y+1.9f,0),{{.24f,0},{.44f,.24f},{.46f,.48f},{.40f,.56f}},14,JAR,true,3);if(k<5)for(int q=0;q<2;q++)put(P_VINE+(k+q)%2,f.at(e*2.62f,y+.7f+2.2f*q,4.35f,-e*PI/2),.62f,.7f);}
 }
 // 码头
 box(f,-60,60,-15.5f,-3.0f,-6,-.10f,BBR);box(f,-60.3f,60.3f,-15.8f,-3.0f,-.45f,.03f,LIME);for(int i=0;i<13;i++){F x=-57+9.5f*i;if(fabsf(fabsf(x)-20)<8.5f)continue;box(f,x-1.3f,x+1.3f,-16.3f,-15.4f,-6,-.45f,BBR);}for(int i=0;i<62;i++){F x=-59+1.95f*i;if(fabsf(fabsf(x)-20)<7.6f||h01(i,77)<.22f)continue;put(P_VINE+i%2,f.at(x,-15.75f,.10f),.75f+.45f*h01(i,78),1.1f);}for(int e:{-1,0,1})box(f,e*46.f-(e?13:11.5f),e*46.f+(e?13:11.5f),-15.4f,-14.2f,.03f,.62f,LIME,false,SOIL);for(int i=0;i<70;i++){F x=-58+1.68f*i;if(fabsf(fabsf(x)-20)<8.2f||(fabsf(x)>11&&fabsf(x)<33))continue;put(P_SHR+(h01(i,79)<.5f),f.at(x,-14.8f,.5f,i),.6f+.35f*h01(i,80));}for(int e:{-1,1})flight(f.at(e*20-7.5f*e,-15.6f-1.7f,0,e<0?-PI/2:PI/2),2.8f,9.5f,-5.6f,.03f,BBR,LIME,false);for(int e:{-1,1})box(f,e*20-8,e*20+8,-18.9f,-15.5f,-7,-4.5f,BBR,false,LIME);for(int e:{-1,1})box(f,e<0?-13.f:10.f,e<0?-10.f:13.f,-18.9f,-15.5f,-6,.03f,BBR,false,LIME);
 for(int i=0;i<18;i++){F x=-54+i*6.35f;if(fabsf(x)<8)continue;put(i%3?P_PALM+i%3:P_TREE+i%3,f.at(x,-2.6f-2.f*h01(i,3),0,i),i%3?.75f+.2f*h01(i,5):.55f);put(P_SHR+i%2,f.at(x+2.4f,-2.2f,0,i),1.f);}}
//---------------------------------------------------------------- 全城
void siteANC(const string&nm){WL=-5;
 bool all=true;(void)all;gate(GT,2.5f,6.6f,8.0f,.55f,3.0f,16.2f,13.0f,7.5f,.78f,8,1.95f,1.62f,1.16f,3);{Fr g=GT.at(0,24,0);gate(g,3.1f,9.2f,10.5f,.7f,4.2f,26.5f,21,19,.95f,13,2.3f,1.85f,1.28f,3);}
 for(int e:{-1,1}){Fr g=e<0?GT.at(-14.3f,-2,0,PI/2):GT.at(14.3f,26,0,-PI/2);gq(g,0,28,0,14,GLZ);hband(g,0,28,.35f,.78f);hband(g,0,28,12.9f,.78f);merl(g,0,28,14,GLZ,1.05f);box(GT,e<0?-17.5f:14.35f,e<0?-14.35f:17.5f,-2,26,13.5f,14,BBR,false,MROOF);}
 lionWall(GT.at(-10.6f,-193.2f,0,PI/2),190,12.6f,7,false);// 东侧墙(局部-x)
 lionWall(GT.at(10.6f,-3.2f,0,-PI/2),190,12.6f,7,true);
 // 迎神道铺装
 {Fr f=GT;auto pv=[&](F x0,F x1,F y0,F y1,F z,int k){M->quad(f(x0,y0,z),f(x1,y0,z),f(x1,y1,z),f(x0,y1,z),k);};pv(-10.6f,10.6f,-420,-3,.03f,BPAV);pv(-14.3f,14.3f,-3,24,.03f,BPAV);pv(-3.6f,3.6f,-420,60,.05f,LIME);for(int e:{-1,1})pv(e<0?-6.0f:3.6f,e<0?-3.6f:6.0f,-420,60,.05f,BREC);pv(-10,10,43,938,.03f,BPAV);pv(-3.6f,3.6f,43,938,.05f,LIME);M->quad(V(-112,-226,.03f),V(355,-226,.03f),V(355,-204,.03f),V(-112,-204,.03f),BPAV);}
 // 城墙
 const F yN=724-30;cityWall(V(1250,yN,0),V(345+14,yN,0),16,6.5f,38,9,2.2f,4.5f,BBR);cityWall(V(345-18,736,0),V(-104,736,0),16,6.5f,38,9,2.2f,4.5f,BBR);cityWall(V(1250,yN+30,0),V(345+20,yN+30,0),10,4,44,7,1.5f,3.5f,BBR);
 cityWall(V(-880,724,0),V(-880,-790,0),14,6,42,9,2,4,BBR);cityWall(V(-238,724,0),V(-880,724,0),14,6,42,9,2,4,BBR);cityWall(V(-880,-790,0),V(-238,-790,0),14,6,42,9,2,4,BBR);cityWall(V(-106,-790,0),V(1250,-790,0),14,6,42,9,2,4,BBR);cityWall(V(1250,-790,0),V(1250,724,0),14,6,42,9,2,4,BBR);
 palace();tower();temenos();bridge();quays();gardens();}
void siteNOW(){WL=-2.45f;{BO o;o.k=BBR;o.sp=5.6f;o.w=2.4f;o.ms=1.1f;Fr f;const F Y0=521,Y1=710;courtB(f,30,96,Y0,Y1,44,80,600,664,11,o);courtB(f,96,204,Y0,Y1,120,180,612,667,13,o);courtB(f,204,262,Y0,Y1,214,250,600,662,11.5f,o);courtB(f,262,335,Y0,Y1,276,320,604,668,12,o);for(int i=0;i<9;i++){F x=48+32.f*i;courtB(f,x-14,x+14,535,575,x-5,x+5,548,562,12.4f,o);}box(f,-160,-100,815,850,0,17,PLW,false,MROOF);}
 for(auto&b:BD)if(!(fabsf(b.x-239)<4&&fabsf(b.y-618)<4)&&!(fabsf(b.x+129)<4&&fabsf(b.y-833)<4))extrude(b.P,min(b.h,12.f),MOD,FLAT,h01(b.x,b.y));}
