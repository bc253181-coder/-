// 拱、穹顶、亭子等通用构件. 约定: 立面在 y=0, 朝 -y, 进深向 +y
static inline F rho(F t){return t<=0?1.f:t>=1?0.f:powf(1-powf(t,2.3f),.8f);}
void qd(const Fr&f,F x0,F z0,F x1,F z1,F x2,F z2,F x3,F z3,F y,int k){V nn=norm(f(0,-1,0)-f(0,0,0));auto a=M->vt(f(x0,y,z0),nn,x0+500,z0),b=M->vt(f(x1,y,z1),nn,x1+500,z1),c=M->vt(f(x2,y,z2),nn,x2+500,z2),d=M->vt(f(x3,y,z3),nn,x3+500,z3);M->tri(a,b,c,k);M->tri(a,c,d,k);}
// 环带: 沿拱线, 内外缘
void archRim(const Fr&f,F cx,F w,F z0,F zs,F za,F r,F y,int k,int n=14){V p=f(cx-w,y,z0);auto P=[&](int i){if(i<=0)return f(cx-w,y,zs);F t=i/(F)n;if(t<=1)return f(cx-w*rho(t),y,mix(zs,za,t));t=2-t;return f(cx+w*rho(t),y,mix(zs,za,t));};for(int i=0;i<=2*n;i++){V q=P(i);if(len(q-p)>.01f)rod(p,q,r,r,5,k,false);p=q;}rod(p,f(cx+w,y,z0),r,r,5,k,false);}
struct AO_{int wall=1,in=1,back=1;int sty=0;F d=1;F rim=.05f;int rk=-1;int sp=-1;F spz=1e9;int n=14;};
// 带拱洞的墙板
void wallArch(const Fr&f,F x0,F x1,F z0,F z1,F cx,F w,F zb,F zs,F za,AO_ o){int n=o.n;if(zb>z0+.01f)qd(f,x0,z0,x1,z0,x1,zb,x0,zb,0,o.wall);qd(f,x0,zb,cx-w,zb,cx-w,z1,x0,z1,0,o.wall);qd(f,cx+w,zb,x1,zb,x1,z1,cx+w,z1,0,o.wall);int ks=o.sp<0?o.wall:o.sp;
 for(int i=0;i<n;i++){F t0=i/(F)n,t1=(i+1)/(F)n;F a=w*rho(t0),b=w*rho(t1),za0=mix(zs,za,t0),zb0=mix(zs,za,t1);for(int s:{-1,1}){if(s<0)qd(f,cx-a,za0,cx-b,zb0,cx-b,z1,cx-a,z1,0,ks);else qd(f,cx+b,zb0,cx+a,za0,cx+a,z1,cx+b,z1,0,ks);}}
 if(o.sty==0){// 直筒 + 平背
  auto J=[&](F xa,F zA,F xb,F zB){V A=f(xa,0,zA),B=f(xb,0,zB),d=f(0,o.d,0)-f(0,0,0);M->quad(B,A,A+d,B+d,o.in);};J(cx-w,zb,cx-w,zs);J(cx+w,zs,cx+w,zb);for(int i=0;i<n;i++){F t0=i/(F)n,t1=(i+1)/(F)n;J(cx-w*rho(t0),mix(zs,za,t0),cx-w*rho(t1),mix(zs,za,t1));J(cx+w*rho(t1),mix(zs,za,t1),cx+w*rho(t0),mix(zs,za,t0));}
  M->quad(f(cx-w,0,zb),f(cx+w,0,zb),f(cx+w,o.d,zb),f(cx-w,o.d,zb),o.in);
  if(o.back>=0){qd(f,cx-w,zb,cx+w,zb,cx+w,zs,cx-w,zs,o.d,o.back);for(int i=0;i<n;i++){F t0=i/(F)n,t1=(i+1)/(F)n;qd(f,cx-w*rho(t0),mix(zs,za,t0),cx+w*rho(t0),mix(zs,za,t0),cx+w*rho(t1),mix(zs,za,t1),cx-w*rho(t1),mix(zs,za,t1),o.d,o.back);}}}
 else{// 半八角龛 + 半穹
  int m=o.sty==2?24:6;auto P=[&](int j,F r){F a=PI*j/m;F X=-cosf(a)*w,Y=sinf(a)*o.d;if(m==6){static const F px[7]={-1,-.62f,-.62f,0,.62f,.62f,1},py[7]={0,.62f,.62f,1,.62f,.62f,0};X=px[j]*w;Y=py[j]*o.d;if(j==1||j==2){X=-(j==1?.95f:.58f)*w;Y=(j==1?.55f:1.f)*o.d;}if(j==3){X=0;Y=o.d;}if(j==4||j==5){X=(j==5?.95f:.58f)*w;Y=(j==5?.55f:1.f)*o.d;}}return V(cx+X*r,Y*mix(.25f,1.f,r)*1.f,0);};
  for(int j=0;j<m;j++){V a=P(j,1),b=P(j+1,1);M->quad(f(a.x,a.y,zb),f(b.x,b.y,zb),f(b.x,b.y,zs),f(a.x,a.y,zs),o.back,0,0,len(b-a),zs-zb);for(int i=0;i<n;i++){F t0=i/(F)n,t1=(i+1)/(F)n;V p0=P(j,rho(t0)),p1=P(j+1,rho(t0)),p2=P(j+1,rho(t1)),p3=P(j,rho(t1));F zA=mix(zs,za,t0),zB=mix(zs,za,t1);M->quad(f(p0.x,p0.y,zA),f(p1.x,p1.y,zA),f(p2.x,p2.y,zB),f(p3.x,p3.y,zB),o.in,j,t0,j+1,t1);}}
  for(int j=0;j<m;j++){V a=P(j,1),b=P(j+1,1);auto q=M->vt(f(cx,0,zb),V(0,0,1),0,0),r=M->vt(f(a.x,a.y,zb),V(0,0,1),0,0),s=M->vt(f(b.x,b.y,zb),V(0,0,1),0,0);M->tri(q,r,s,o.in);}}
 if(o.rim>0)archRim(f,cx,w,zb,zs,za,o.rim,-o.rim*.3f,o.rk<0?o.wall:o.rk,n);}
struct RZ{F r,z;};
V crom(V a,V b,V c,V d,F t){return (b*2+(c-a)*t+(a*2-b*5+c*4-d)*(t*t)+(b*3-a-c*3+d)*(t*t*t))*.5f;}
// 旋转体, rib>0 时起瓣
void lathe(const Fr&f,vector<RZ>q,int nu,int k,bool smooth=true,int sub=4,int rib=0,F amp=0,F us=1){int n=q.size();vector<V>P;for(int i=0;i<n-1;i++){V a(q[max(i-1,0)].r,0,q[max(i-1,0)].z),b(q[i].r,0,q[i].z),c(q[i+1].r,0,q[i+1].z),d(q[min(i+2,n-1)].r,0,q[min(i+2,n-1)].z);int s=smooth?sub:1;for(int j=0;j<s;j++)P.push_back(smooth?crom(a,b,c,d,j/(F)s):b);}P.push_back(V(q[n-1].r,0,q[n-1].z));
 int nv=P.size()-1;if(!smooth){for(int j=0;j<nv;j++)M->patch(nu,1,[&](F u,F v){V p=v<.5f?P[j]:P[j+1];F a=u*2*PI,r=max(p.x,.002f)*(1+(rib?amp*(fabsf(cosf(a*rib*.5f))-.6f):0));return f(cosf(a)*r,sinf(a)*r,p.z);},k,[&](F u,F v,V,F&a,F&b){a=u*2*PI*max(P[j].x,P[j+1].x)*us;b=(v<.5f?P[j]:P[j+1]).z;});return;}
 F rm=0;for(auto&p:P)rm=max(rm,p.x);M->patch(nu,nv,[&](F u,F v){V p=P[min(nv,(int)(v*nv+.5f))];F a=u*2*PI,r=max(p.x,.002f)*(1+(rib?amp*(fabsf(cosf(a*rib*.5f))-.6f):0));return f(cosf(a)*r,sinf(a)*r,p.z);},k,[&](F u,F v,V,F&a,F&b){a=u*2*PI*rm*us;b=P[min(nv,(int)(v*nv+.5f))].z;});}
void finial(const Fr&f,F h,int k){lathe(f,{{.10f*h,0},{.05f*h,.06f*h},{.12f*h,.16f*h},{.05f*h,.27f*h},{.045f*h,.32f*h},{.095f*h,.40f*h},{.035f*h,.50f*h},{.03f*h,.55f*h},{.055f*h,.62f*h},{.018f*h,.70f*h},{.004f*h,1.0f*h}},16,k);}
void onion(const Fr&f,F R,F h,int k,int nu=64){lathe(f,{{.90f*R,0},{.965f*R,.12f*h},{1.0f*R,.29f*h},{.975f*R,.45f*h},{.88f*R,.61f*h},{.70f*R,.76f*h},{.48f*R,.87f*h},{.25f*R,.955f*h},{.10f*R,1.0f*h}},nu,k,true,6);}
void petals(const Fr&f,F R,F z,F h,int n,int k){for(int i=0;i<n;i++){F a=i*2*PI/n;Fr g=f.at(cosf(a)*R,sinf(a)*R,z,a);M->patch(6,6,[&](F u,F v){F w=PI*R/n*1.05f*powf(max(0.f,sinf(PI*min(1.f,.30f+v*.70f))),.7f);F y=(u*2-1);return g(.10f*h+.55f*h*v*v-.10f*h*y*y,y*w,h*v);},k,[](F u,F v,V,F&a,F&b){a=u;b=v;});}}
// 八角(或方)亭: R 柱圈, hc 柱高
void chhatri(const Fr&f,int n,F R,F hc,int kc,int kd,F dm=1.f,F fin=1,int kf=-1,int lod=1){F rot=PI/n;F cr=R*.075f;disk(f,n,0,R*1.18f,.0f,kc,0);drum(f,n,R*1.18f,-.25f*R,0,kc,0);for(int i=0;i<n;i++){F a0=(i-.5f)*2*PI/n,a1=a0+2*PI/n;V A=f(cosf(a0)*R,sinf(a0)*R,0);rod(A,A+V(0,0,hc),cr,cr*.85f,8,kc,false);V B=f(cosf(a1)*R,sinf(a1)*R,0);F L=len(B-A);Fr g(A,atan2f(B.y-A.y,B.x-A.x));
  if(lod){AO_ o;o.wall=o.in=kc;o.back=-1;o.d=cr*1.2f;o.rim=0;o.n=8;wallArch(g.at(0,-cr*.6f,0),0,L,hc*.62f,hc*1.06f,L/2,L/2-cr,hc*.62f,hc*.66f,hc*.95f,o);}else box(g,0,L,-cr,cr,hc*.86f,hc*1.06f,kc);}
 (void)rot;for(int i=0;i<n;i++){F a0=(i-.5f)*2*PI/n,a1=a0+2*PI/n;auto Q=[&](F a,F r,F z){return f(cosf(a)*r,sinf(a)*r,z);};F r1=R*1.42f,z1=hc*1.0f,r0=R*1.02f,z0=hc*1.10f;M->quad(Q(a0,r1,z1),Q(a1,r1,z1),Q(a1,r0,z0),Q(a0,r0,z0),kc);M->quad(Q(a1,r1,z1-.04f*R),Q(a0,r1,z1-.04f*R),Q(a0,r0,z0-.04f*R),Q(a1,r0,z0-.04f*R),kc);M->quad(Q(a0,r1,z1-.04f*R),Q(a1,r1,z1-.04f*R),Q(a1,r1,z1),Q(a0,r1,z1),kc);}
 drum(f,n,R*1.02f,hc*1.02f,hc*1.18f,kc);disk(f,n,0,R*1.02f,hc*1.18f,kc);disk(f,n,0,R*1.02f,hc*1.02f,kc);F zd=hc*1.18f,hd=R*1.18f*dm;onion(f.at(0,0,zd),R*.94f,hd,kd,40);petals(f,R*.10f,zd+hd*.955f,R*.20f,8,kd);if(fin>0)finial(f.at(0,0,zd+hd*1.0f),R*.85f*fin,kf<0?GOLD:kf);}
void vrod(const Fr&f,F x,F y,F z0,F z1,F r,int k,int n=8){rod(f(x,y,z0),f(x,y,z1),r,r,n,k);}
void steps2(const Fr&f,F w,F z0,F z1,F run,int k){int n=max(2,(int)roundf((z1-z0)/.17f));F r=run/n;for(int i=0;i<n;i++){F z=z1-(i+1)*(z1-z0)/n;box(f,-w/2,w/2,-(i+1)*r,-i*r+.02f,z0-.2f,z,k);}}
