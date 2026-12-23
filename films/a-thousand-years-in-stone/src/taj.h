void deck(const Fr&f,F x0,F x1,F y0,F y1,F z,int k){M->quad(f(x0,y0,z),f(x1,y0,z),f(x1,y1,z),f(x0,y1,z),k);}
//-------------------------------------------------- 泰姬陵. 局部: 原点陵墓中心, -y 朝南(花园), +y 朝亚穆纳河
Fr TJ(V(-4,-13.7f,0),1.5f*PI/180);
void minaret(const Fr&f){// 基座八角 -> 收分塔身 -> 三层挑台 -> 亭
 drum(f,8,4.0f,-5.8f,.9f,MAR,PI/8*0);disk(f,8,0,4.0f,.9f,MAR);F Z[4]={.9f,10.0f,20.2f,31.0f};F R[4]={2.78f,2.55f,2.30f,2.02f};for(int i=0;i<3;i++){F r0=R[i],r1=R[i+1]+.06f;M->patch(48,10,[&](F u,F v){F a=u*2*PI,r=mix(r0,r1,v);return f(cosf(a)*r,sinf(a)*r,mix(Z[i],Z[i+1],v));},MARJ,[&](F u,F v,V,F&a,F&b){a=u*24;b=mix(Z[i],Z[i+1],v);});
  F z=Z[i+1];lathe(f,{{r1,z-1.5f},{r1+.18f,z-1.25f},{r1+.2f,z-1.0f},{r1+.95f,z-.12f},{r1+1.02f,z-.1f},{r1+1.02f,z+.08f},{r1-.3f,z+.08f}},48,MARF,false);for(int q=0;q<24;q++){F a=q*2*PI/24;V A=f(cosf(a)*(r1+.12f),sinf(a)*(r1+.12f),z-1.1f),B=f(cosf(a)*(r1+.95f),sinf(a)*(r1+.95f),z-.14f);rod(A,B,.09f,.09f,5,MAR,false);}
  F rr=r1+.95f;for(int q=0;q<32;q++){F a=q*2*PI/32,b=a+2*PI/32;V A=f(cosf(a)*rr,sinf(a)*rr,z+.08f),B=f(cosf(b)*rr,sinf(b)*rr,z+.08f);M->quad(A,B,B+V(0,0,.85f),A+V(0,0,.85f),JALI,0,0,len(B-A),.85f);rod(A+V(0,0,.85f),B+V(0,0,.85f),.07f,.07f,5,MAR,false);}}
 chhatri(f.at(0,0,31.1f),8,2.05f,3.1f,MAR,MAR,1.05f,1.1f,GOLDK);}
void tajNiche(const Fr&f,F x0,F x1,F z0,F zm,F z1,F w){F cx=(x0+x1)/2;for(int i=0;i<2;i++){F a=i?zm:z0,b=i?z1:zm;AO_ o;o.wall=MAR;o.sp=MARI;o.in=MARV;o.back=MAR;o.sty=1;o.d=2.6f;o.rim=.09f;F H=b-a;wallArch(f,x0,x1,a,b,cx,w,a+.9f,a+H*.52f,a+H*.80f,o);
  // 外框: 花卉镶嵌带
  for(int s:{-1,1})box(f,cx+s*(w+.75f)-.16f,cx+s*(w+.75f)+.16f,-.07f,.1f,a+.5f,b-.55f,MARL);box(f,cx-w-.91f,cx+w+.91f,-.07f,.1f,b-.87f,b-.55f,MARL);box(f,x0,x1,-.12f,.05f,b-.22f,b+.0f,MAR);
  // 龛内门窗
  Fr g=f.at(cx,2.55f,a+.9f);F dw=w*.40f,dh=H*.40f;box(g,-dw,dw,-.05f,.06f,.0f,dh,JALI);box(g,-dw-.14f,-dw,-.12f,.1f,0,dh+.14f,MAR);box(g,dw,dw+.14f,-.12f,.1f,0,dh+.14f,MAR);box(g,-dw-.14f,dw+.14f,-.12f,.1f,dh,dh+.14f,MAR);if(i)rail(f(cx-w,.12f,a+.9f),f(cx+w,.12f,a+.9f),.75f,1.4f,MAR);}}
void tajFace(const Fr&f){// f: 立面中心, z=0 台面. 面宽中段 ±19.9
 F P=11.6f,T=21.4f,H=26.0f;Fr g=f.at(0,-1.1f,0);AO_ o;o.wall=MAR;o.sp=MARI;o.in=MARV;o.back=MAR;o.sty=1;o.d=6.8f;o.rim=.16f;o.n=22;
 wallArch(g,-7.3f,7.3f,0,21.0f,0,6.25f,.5f,11.6f,19.0f,o);
 for(int s:{-1,1})qd(g,s<0?-P:7.3f,0,s<0?-7.3f:P,0,s<0?-7.3f:P,H,s<0?-P:7.3f,H,0,MAR);qd(g,-7.3f,21.0f,7.3f,21.0f,7.3f,H,-7.3f,H,0,MAR);
 {// 经文带 ∏ 形. u 沿路径: 右下起
  F xi=7.55f,xo=9.0f,zt=22.9f,y=-.06f,L1=zt,L2=2*xi;auto q=[&](V a,V b,V c,V d,F u0,F u1){V nn=norm(f(0,-1,0)-f(0,0,0));auto A=M->vt(g(a.x,y,a.z),nn,u0,0),B=M->vt(g(b.x,y,b.z),nn,u0,1),C=M->vt(g(c.x,y,c.z),nn,u1,1),D=M->vt(g(d.x,y,d.z),nn,u1,0);M->tri(A,B,C,MARC);M->tri(A,C,D,MARC);};
  q(V(xi,0,.4f),V(xo,0,.4f),V(xo,0,zt),V(xi,0,zt),0,L1);q(V(xi,0,zt),V(xi,0,zt+1.45f),V(-xi,0,zt+1.45f),V(-xi,0,zt),L1,L1+L2);q(V(-xi,0,zt),V(-xo,0,zt),V(-xo,0,.4f),V(-xi,0,.4f),L1+L2,2*L1+L2);
  for(int s:{-1,1}){box(g,s*9.35f-.18f,s*9.35f+.18f,-.10f,.05f,.3f,24.9f,MARL);box(g,s*7.28f-.14f,s*7.28f+.14f,-.12f,.05f,.3f,22.7f,MAR);}box(g,-9.53f,9.53f,-.10f,.05f,24.55f,24.9f,MARL);box(g,-7.4f,7.4f,-.12f,.05f,21.0f,21.35f,MAR);box(g,-P,P,-.15f,.1f,25.3f,25.6f,MARL);}
 // 门洞内两层门
 {Fr d=g.at(0,6.7f,.5f);for(int i=0;i<2;i++){F z=i*7.0f;AO_ e;e.wall=MARF;e.sp=MARI;e.in=MAR;e.back=JALI;e.d=.5f;e.rim=.07f;wallArch(d.at(0,-.25f,z),-2.9f,2.9f,0,6.4f,0,1.75f,0,3.2f,5.0f,e);box(d,-3.1f,3.1f,-.35f,.05f,z+6.3f,z+6.65f,MAR);}for(int s:{-1,1})box(d.at(s*4.6f,0,0),-.9f,.9f,-1.2f,-1.05f,.6f,4.6f,MARF);}
 box(g,-P,P,.02f,5.0f,21.f,H,MAR);for(int s:{-1,1})box(g,s*P-(s>0?.6f:0),s*P+(s<0?.6f:0),.01f,5.f,0,H,MAR);
 box(g,-P,P,-.05f,.3f,H,H+1.0f,CREN);
 for(int s:{-1,1}){F x=s*P;lathe(g.at(x,0,0),{{.42f,0},{.42f,H+.4f},{.62f,H+.7f},{.40f,H+1.0f},{.38f,H+4.6f},{.62f,H+4.9f},{.30f,H+5.4f},{.42f,H+5.9f},{.05f,H+6.7f}},14,MARJ,false);tajNiche(f,s<0?-19.9f:P,s<0?-P:19.9f,0,10.4f,T-.4f,2.75f);
  lathe(f.at(s*19.9f,0,0),{{.34f,0},{.34f,T+.6f},{.52f,T+.9f},{.32f,T+1.1f},{.30f,T+4.0f},{.50f,T+4.2f},{.25f,T+4.6f},{.36f,T+5.0f},{.04f,T+5.7f}},12,MARJ,false);F a=min(s*P,s*19.9f),b=max(s*P,s*19.9f);box(f,a,b,-.15f,.2f,T-.4f,T,MARL);box(f,a,b,-.05f,.25f,T,T+.9f,CREN);}}
void tajTomb(const Fr&t){// t: 台面 z
 for(int i=0;i<4;i++){Fr r=t.at(0,0,0,i*PI/2);tajFace(r.at(0,-28.5f,0));F c=8.6f;Fr q=r.at(28.5f-c/2,-28.5f+c/2,0,PI/4);F L=c*sqrtf(2)/2;tajNiche(q,-L,L,0,10.4f,21.0f,2.75f);box(q,-L,L,-.15f,.2f,21.0f,21.4f,MARL);box(q,-L,L,-.05f,.25f,21.4f,22.3f,CREN);chhatri(r.at(16.0f,-16.0f,22.6f),8,3.7f,4.9f,MAR,MAR,1.05f,1.0f,GOLDK);drum(r.at(16.f,-16.f,21.f),8,4.4f,0,1.6f,MARF);}
 deck(t,-28.3f,28.3f,-19.9f,19.9f,21.35f,MAR);deck(t,-19.9f,19.9f,-28.3f,28.3f,21.35f,MAR);for(int i=0;i<4;i++){Fr r=t.at(0,0,0,i*PI/2);auto A=M->vt(r(19.9f,-28.3f,21.35f),V(0,0,1),0,0),B=M->vt(r(28.3f,-19.9f,21.35f),V(0,0,1),0,0),C=M->vt(r(19.9f,-19.9f,21.35f),V(0,0,1),0,0);M->tri(A,B,C,MAR);}
 drum(t,96,12.35f,21.f,35.2f,MARD);M->patch(96,1,[&](F u,F v){F a=u*2*PI;return t(cosf(a)*12.75f,sinf(a)*12.75f,mix(31.9f,33.6f,v));},MARL2,[&](F u,F v,V,F&a,F&b){a=u*2*PI*12.75f;b=v;});lathe(t,{{12.35f,31.4f},{12.85f,31.7f},{12.85f,31.9f},{12.4f,31.95f}},96,MAR,false);lathe(t,{{12.4f,33.55f},{12.95f,33.7f},{12.95f,34.1f},{12.3f,34.4f}},96,MAR,false);lathe(t,{{12.3f,35.0f},{12.6f,35.25f},{12.3f,35.6f}},96,MAR,false);
 lathe(t,{{12.05f,34.8f},{12.55f,36.2f},{13.15f,38.2f},{13.55f,40.6f},{13.6f,42.6f},{13.3f,45.0f},{12.5f,47.4f},{11.2f,49.6f},{9.4f,51.6f},{7.3f,53.3f},{5.0f,54.7f},{2.8f,55.7f},{1.3f,56.2f}},160,MARD,true,6);
 petals(t,2.6f,55.1f,1.15f,16,MAR);petals(t,1.5f,55.9f,.9f,12,MAR);lathe(t,{{1.7f,55.8f},{1.0f,56.8f},{.55f,57.3f}},24,MAR);finial(t.at(0,0,57.0f),9.4f,GOLDK);}
void mosque(const Fr&f){// 面宽 56(沿 x), 进深 23, 朝 -y. 红砂岩+白穹
 F H=12.f;Fr g=f.at(0,-11.5f,0);AO_ o;o.wall=REDS;o.sp=REDI;o.in=REDV;o.back=REDS;o.sty=1;o.d=6;o.rim=.14f;o.rk=MAR;wallArch(g.at(0,-.8f,0),-7.5f,7.5f,0,17.5f,0,4.9f,.4f,8.2f,13.6f,o);box(g.at(0,-.8f,0),-7.5f,7.5f,.02f,4.f,14.f,17.5f,REDS);for(int s:{-1,1})box(g.at(s*7.3f,-.8f,0),-.2f,.2f,.01f,4.f,0,17.5f,REDS);
 o.d=4;for(int s:{-1,1}){F a=s<0?-28:7.5f,b=s<0?-7.5f:28;wallArch(g,a,(a+b)/2,0,H,(a*3+b)/4,3.2f,.4f,5.6f,9.2f,o);wallArch(g,(a+b)/2,b,0,H,(a+b*3)/4,3.2f,.4f,5.6f,9.2f,o);box(g,s<0?-28:27.7f,s<0?-27.7f:28,0.02f,23,0,H,REDS);for(F y:{.0f,23.f})chhatri(f.at(s*27,y-11.5f+(y>0?-1:1),H+.6f),8,2.0f,2.9f,REDS,MAR,1.f,1,GOLDK);box(f,min(s*7.5f,s*28.f),max(s*7.5f,s*28.f),-11.7f,-11.3f,H,H+.8f,CRER);chhatri(g.at(s*7.3f,.6f,17.6f),8,.8f,1.4f,REDS,MAR,1,1,GOLDK,0);}
 box(f,-28,28,11.2f,11.5f,0,H,REDS);box(f,-28,28,-11.4f,11.4f,H-.3f,H,REDS);box(g.at(0,-.8f,0),-7.5f,7.5f,-.05f,.3f,17.5f,18.3f,CRER);
 for(int i=-1;i<=1;i++){F R=i?5.2f:6.4f,z=H;Fr d=f.at(i*17.f,.5f,z);drum(d,48,R*.92f,0,i?2.6f:4.6f,MARD);lathe(d,{{R*.92f,(i?2.2f:4.2f)},{R*1.02f,(i?2.4f:4.4f)},{R*.94f,(i?2.8f:4.8f)}},48,REDS,false);onion(d.at(0,0,i?2.5f:4.5f),R,R*1.22f,MARD,64);petals(d,R*.16f,(i?2.5f:4.5f)+R*1.16f,R*.13f,10,MAR);finial(d.at(0,0,(i?2.5f:4.5f)+R*1.2f),R*.6f,GOLDK);}}
void siteTAJ(){WL=-8.5f;loadB("taj");const Fr&t=TJ;
 for(auto&b:BD)if(V o=TJ(0,0,0);!(b.x-o.x>150&&b.x-o.x<330&&b.y-o.y>-60&&b.y-o.y<170))extrude(b.P,b.h>1?min(b.h,40.f):b.ar<130?3.4f+2.6f*h01(b.x*7,b.y*7,5):4+6*h01(b.x*7,b.y*7,5),MOD,FLAT,floorf(h01(b.x*3,b.y*3)*4000)*.0033f);
 // 河台: 红砂岩
 F y0=-56,y1=62,X=150;box(t,-X,X,y0,y1,-10,1.2f,REDS,false,RPAV);{int n=60;F w=2*X/n;Fr g=t.at(X,y1+.02f,0,PI);for(int i=0;i<n;i++){AO_ o;o.wall=REDS;o.sp=REDI;o.in=REDS;o.back=REDS;o.d=.45f;o.rim=.05f;o.rk=MAR;o.n=8;wallArch(g.at(i*w,-.45f,0),0,w,-9.5f,.9f,w/2,w*.33f,-6.8f,-3.2f,-1.2f,o);}box(t,-X-.2f,X+.2f,y1+.3f,y1+.8f,.75f,1.25f,REDL);for(int i=0;i<150;i++)box(t.at(-X+1+i*2.f,y1+.4f,1.2f),-.92f,.92f,-.08f,.08f,.0f,.9f,JALR);box(t,-X,X,y1+.25f,y1+.55f,2.1f,2.3f,REDL);
  for(int i=0;i<30;i++){AO_ o;o.wall=REDS;o.in=o.back=REDS;o.d=.3f;o.rim=.04f;o.rk=MAR;o.n=7;}}
 for(int s:{-1,1}){Fr c=t.at(s*(X+1),y1-7,0);drum(c,8,7.4f,-10,9.2f,REDS);for(F z:{1.0f,8.6f})lathe(c,{{7.5f,z},{7.9f,z+.2f},{7.9f,z+.5f},{7.4f,z+.6f}},8*8,REDL,false);disk(c,8,0,7.4f,9.2f,REDS);for(int i=0;i<8;i++){F a=i*PI/4;AO_ o;o.wall=REDS;o.sp=REDI;o.in=o.back=REDS;o.d=.6f;o.rim=.06f;o.rk=MAR;F ap=7.4f*cosf(PI/8),hw=7.4f*sinf(PI/8);wallArch(c.at(cosf(a)*(ap+.6f),sinf(a)*(ap+.6f),0,a+PI/2),-hw,hw,1.6f,8.6f,0,1.8f,2.4f,4.9f,6.9f,o);}chhatri(c.at(0,0,10.2f),8,5.2f,5.2f,REDS,MARD,1.0f,1.0f,GOLDK);drum(c,8,6.2f,9.2f,10.2f,REDS);}
 mosque(t.at(-139,0,1.2f,PI/2));mosque(t.at(139,0,1.2f,-PI/2));
 // 大理石台基 95.2m, 盲拱
 F B=47.6f;Fr p=t.at(0,0,7.0f);for(int i=0;i<4;i++){Fr g=t.at(0,0,1.2f,i*PI/2).at(0,-B,0);int n=26;F w=2*(B-3.6f)/n;for(int q=0;q<n;q++){AO_ o;o.wall=MAR;o.sp=MARI;o.in=o.back=MARF;o.d=.28f;o.rim=.045f;o.n=7;if(i==0&&abs(q*2-n+1)<6)continue;wallArch(g.at(-B+3.6f+q*w,0,0),0,w,0,5.35f,w/2,w*.33f,.7f,2.9f,4.3f,o);}box(g,-B,B,-.18f,.2f,5.35f,5.85f,MARL);box(g,-B,B,-.10f,.1f,0,.5f,MAR);minaret(t.at(0,0,7.0f,i*PI/2).at(43.9f,-43.9f,0));}
 box(t,-B+.35f,B-.35f,-B+.35f,B-.35f,6.4f,7.0f,MAR,false,MPAV);{Fr g=t.at(0,-B,1.2f);box(g,-11.5f,11.5f,-3.6f,.1f,0,5.8f,MARF,false,MPAV);for(int q=0;q<6;q++){AO_ o;o.wall=MAR;o.sp=MARI;o.in=o.back=MARF;o.d=.28f;o.rim=.05f;o.n=7;wallArch(g.at(-11.5f+q*23/6.f,-3.9f,0),0,23/6.f,0,5.35f,23/12.f,1.3f,.7f,2.9f,4.3f,o);}box(g,-11.6f,11.6f,-4.05f,-3.6f,5.35f,5.85f,MARL);}
 tajTomb(p);
 // 花园
 {F ys=-56,ye=-356,yc=-206;auto G=[&](F x0,F x1,F ya,F yb,F z,int k){box(t,x0,x1,min(ya,yb),max(ya,yb),-.5f,z,k);};G(-X,X,ys,ye,.02f,LAWN);
  for(F s:{-1.f,1.f}){G(s*2.75f,s*3.35f,ys,yc+7,.34f,MAR);G(s*2.75f,s*3.35f,yc-7,ye,.34f,MAR);G(s*3.35f,s*6.6f,ys,yc+7,.22f,RPAV);G(s*3.35f,s*6.6f,yc-7,ye,.22f,RPAV);G(s*12.8f,s*19.5f,ys,ye,.16f,RPAV);
   for(int i=0;i<46;i++){F y=ys-4-i*6.4f;if(fabsf(y-yc)<13)continue;for(int q=0;q<8;q++){F a=q*PI/4;(void)a;}Fr b=t.at(s*9.7f,y,.05f);disk(b,8,1.75f,2.15f,.06f,RPAV);disk(b,8,0,1.55f,.12f,FLWR);}
   for(int i=0;i<44;i++){F y=ys-7.2f-i*6.4f;if(fabsf(y-yc)<12)continue;IN.push_back({P_COL+(i&1),t(s*11.9f,y,.0f),h01(i,3)*6.28f,1.0f+.18f*h01(i,s>0),1+.25f*h01(i,5+(s>0)),0,V(),0});}
   G(s*19.5f,s*X,yc-4,yc+4,.16f,RPAV);G(s*92,s*96,ys,ye,.14f,RPAV);G(s*19.5f,s*X,ys-72,ys-76,.14f,RPAV);G(s*19.5f,s*X,ys-222,ys-226,.14f,RPAV);
   box(t,min(s*150.f,s*151.f),max(s*150.f,s*151.f),-360,-56,-1,5.6f,REDS,false,REDL);chhatri(t.at(s*150.5f,yc,8.f),8,4.f,4.5f,REDS,MARD,1,1,GOLDK);box(t.at(s*150.5f,yc,0),-7,7,-9,9,-1,8,REDS);
   for(int i=0;i<430;i++){F x=24+(X-28)*h01(i,1,s>0),y=ys-6-292*h01(i,2,s>0);if(fabsf(y-yc)<9||fabsf(x-94)<4||fabsf(y-ys+74)<4||fabsf(y-ys+224)<4||x<44+8*h01(i,6))continue;V q=t(s*x,y,0);TR.push_back({q.x,q.y,0,0,.75f+.55f*h01(i,3,s>0),h01(i,4)*6.28f});}
   for(int i=0;i<40;i++){F y=ys-12-i*7.2f;if(fabsf(y-yc)<10)continue;V q=t(s*(23.5f),y,-1.2f);IN.push_back({P_TREE+i%3,q,h01(i,8)*6.f,.30f,.30f,0,V(),0});}}
  M->quad(t(-2.75f,yc+7,.12f),t(2.75f,yc+7,.12f),t(2.75f,ys,.12f),t(-2.75f,ys,.12f),WATR);M->quad(t(-2.75f,ye,.12f),t(2.75f,ye,.12f),t(2.75f,yc-7,.12f),t(-2.75f,yc-7,.12f),WATR);box(t,-3.35f,3.35f,ys,ys+.01f,-.5f,.3f,MAR);
  for(int i=0;i<44;i++){F y=ys-5-i*3.3f;if(y>yc+9)lathe(t.at(0,y,0),{{.05f,.0f},{.05f,.28f},{.13f,.36f},{.10f,.46f},{.02f,.56f}},8,MAR);}
  box(t.at(0,yc,0),-13,13,-13,13,-1,.9f,MAR,false,MPAV);box(t.at(0,yc,0),-7,7,-7,7,-1,1.25f,MAR);{Fr c=t.at(0,yc,0);M->quad(c(-6,-6,1.28f),c(6,-6,1.28f),c(6,6,1.28f),c(-6,6,1.28f),WATR);for(int s:{-1,1}){box(c,-6.4f,6.4f,min(s*6.f,s*6.4f),max(s*6.f,s*6.4f),1,1.5f,MAR);box(c,min(s*6.f,s*6.4f),max(s*6.f,s*6.4f),-6.4f,6.4f,1,1.5f,MAR);}}}
 // 大门
 {Fr g=t.at(3,-368,0);F H=23;box(g,-20,20,-14,14,-1,H-6,REDS);for(int e:{0,1}){Fr q=g.at(0,0,0,e*PI).at(0,-14.6f,0);AO_ o;o.wall=REDS;o.sp=MARI;o.in=MARV;o.back=REDS;o.sty=1;o.d=6;o.rim=.15f;o.rk=MAR;wallArch(q,-9,9,0,H,0,5.6f,.3f,10,16.5f,o);box(q,-9,9,.02f,3,17,H,REDS);for(int s:{-1,1}){box(q,s*7.6f-.5f,s*7.6f+.5f,-.06f,.1f,.5f,H-2.4f,MARL);box(q.at(s*9,0,0),-.3f,.3f,.0f,3,0,H,REDS);}box(q,-8.1f,8.1f,-.06f,.1f,H-2.4f,H-1.4f,MARL);for(int i=0;i<11;i++)chhatri(q.at(-7.5f+i*1.5f,1.4f,H+.1f),4,.55f,1.1f,REDS,MAR,1.1f,.8f,GOLDK,0);for(int s:{-1,1})chhatri(q.at(s*19,1.5f+0,H-3),8,2.6f,3.6f,REDS,MARD,1,1,GOLDK);}for(int s:{-1,1}){box(t,min(s*23.f,s*150.f),max(s*23.f,s*150.f),-362,-356,-1,6.5f,REDS);}}
}
