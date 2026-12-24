struct Mt{V a;V e;F f0=0,gl=0;V n;F tr=0;F ao=1;};
static inline F aaw(F p,F px){return cl(1.4f-px/p*2.8f);}
static inline F blk(F u,F v,F w,F h,F f,F&id,F jw=.025f){F b=v/h;int r=floorf(b);F a=u/w+.5f*(r&1);int q=floorf(a);id=h01(q,r,5)-.5f;F fa=a-q,fb=b-r;F k=aaw(h,f);id*=k;return k*max(ss(jw/h,0.f,min(fb,1-fb)),ss(jw/w,0.f,min(fa,1-fa)));}
// 泥塑起伏
void rough(Mt&r,V p,F s,F amp,F f){F w=aaw(s*.25f,f);if(w<=0)return;V n=r.n;V t=fabsf(n.z)>.9f?V(1,0,0):norm(cross(V(0,0,1),n)),b=cross(n,t);F k=1/(s*8);auto g=[&](V q){return n2((dot(q,t))*k,(dot(q,b))*k+.31f*n.x);};F e=s*.12f,c=g(p);r.n=norm(n-t*((g(p+t*e)-c)/e*amp*w)-b*((g(p+b*e)-c)/e*amp*w));}
V pal(uint32_t id,int s){static const V C[9]={V(.50f,.44f,.34f),V(.60f,.54f,.43f),V(.42f,.10f,.055f),V(.50f,.25f,.05f),V(.055f,.085f,.22f),V(.28f,.17f,.09f),V(.55f,.48f,.36f),V(.20f,.055f,.09f),V(.10f,.17f,.16f)};return C[min(8,(int)(h01(id,s)*9))];}
const V CG(.019f,.070f,.245f),CB(.475f,.325f,.200f);
// 釉色: 逐砖变化 + 砖缝
V glaze(Mt&r,V c,F u,F v,F f,F vr,F bw=.33f,F bh=.088f){{F b=cl((c.z-c.x*1.6f)/.09f)*cl((c.z-c.y*1.4f)/.05f);c=mix(c,V(c.x*1.25f+.003f,c.y*.98f,c.z*.70f),b);}F id,j=blk(u,v,bw,bh,f,id,.0055f);F id2=h01(floorf(u/bw*.5f+7*floorf(v/bh)),floorf(v/bh),9)-.5f;id2*=aaw(bh,f);c=c*(1+id*vr*1.1f);c=mix(c,c*V(1.1f,1.75f,1.05f),cl(id2*2.f-.35f)*vr);F w=n2(u*.09f,v*.09f);c=c*(1+.18f*w);r.f0=.045f;r.gl=.60f*(1-.8f*j);F wr=n2(u*.35f+.2f,v*.35f)+.6f*n2(u*1.3f,v*1.3f);c=mix(c,V(.20f,.155f,.11f),ss(.60f,.95f,wr*aaw(.10f,f))*.42f);return mix(c,c*.35f+V(.035f,.028f,.022f),j*.75f);}
Mt mat(const Hit&h,V d,F px){Mt r;r.n=h.n;V p=h.p;F f=px/max(.18f,-dot(d,h.ng));F q=n2(p.x*.013f+p.z*.011f,p.y*.013f+p.z*.017f),g=n2(p.x*.11f+p.z*.05f,p.y*.11f+p.z*.13f)*cl(1.3f-f*3);F u=h.u,v=h.v,id=0;
 auto brick=[&](V c,F vr){F j=blk(u,v,.33f,.088f,f,id,.010f);r.a=c*(1+id*vr+q*.16f+g*.12f)*(1-.38f*j);if(f<.02f)r.n=norm(r.n+V(id*.05f));F s=n2((p.x+p.y)*.09f,p.z*.012f);r.a=r.a*(1-.13f*cl(s*1.2f));};
 switch(h.m){
 case GLZ:r.a=glaze(r,CG,u,v,f,.55f);break;
 case GLF:{V c=CX[0].g(u,v,f);r.a=glaze(r,c,u*1.f,p.z,f,.28f);break;}
 case GLP:{V c=CX[2].g(u,v,f);r.a=glaze(r,c,u*1.2f,p.z,f,.28f);break;}
 case GLC:{// 王座殿立面: v=高度, u=米
   V c;u-=500;F a=u/4.2f+.5f;if(v<.35f)c=V(.03f,.028f,.03f);else if(v<1.05f)c=CX[0].g(u/.7f,(v-.35f)/.7f,f/.7f);else if(v<2.55f)c=CG;else if(v<3.25f)c=CX[0].g(u/.7f,(v-2.55f)/.7f,f/.7f);else if(v<11.65f)c=CX[1].g(a,(v-3.25f)/8.4f,f/4.2f);else if(v<12.95f)c=CX[2].g(u/1.3f,(v-11.65f)/1.3f,f/1.3f);else c=CG;r.a=glaze(r,c,u,v,f,.42f);break;}
 case RLW:{F t=n2(u*.12f+h01(h.id,3),v*.12f);r.a=glaze(r,mix(V(.60f,.565f,.46f),V(.56f,.49f,.33f),cl(t+.3f)),u,v,f,.20f);break;}
 case RLY:r.a=glaze(r,V(.60f,.350f,.055f),u,v,f,.30f);break;
 case RLO:{r.a=glaze(r,mix(V(.60f,.36f,.085f),V(.50f,.26f,.06f),cl(n2(u*.12f+h01(h.id,3),v*.1f)+.4f)),u,v,f,.22f);break;}
 case RLB:r.a=glaze(r,V(.060f,.22f,.36f),u,v,f,.3f);break;
 case RLK:r.a=V(.02f,.018f,.018f);r.f0=.04f;r.gl=.3f;break;
 case BBR:brick(CB,.34f);break;
 case MBR:brick(V(.43f,.315f,.205f),.22f);rough(r,p,.5f,.02f,f);break;
 case PLW:{r.a=V(.66f,.600f,.50f)*(1+q*.10f+g*.08f);F s=n2((p.x+p.y)*.13f,p.z*.02f);r.a=mix(r.a,V(.44f,.35f,.25f),cl(s*.8f)*.5f+.45f*ss(1.4f,.1f,p.z));rough(r,p,.7f,.012f,f);break;}
 case PLSTR:r.a=V(.62f,.58f,.50f)*(1+g*.1f);break;
 case MUD:{F k=h01(h.id,11),k2=h01(h.id,12);V c=k<.55f?mix(V(.42f,.305f,.195f),V(.50f,.375f,.250f),k2):k<.84f?mix(V(.55f,.45f,.33f),V(.62f,.55f,.44f),k2):V(.40f,.245f,.150f);F s=n2((p.x+p.y)*.11f,p.z*.03f)+n2(p.x*.05f+p.z*.03f,p.y*.05f)*.7f;r.a=c*(1+g*.22f+s*.16f);r.a=mix(r.a,V(.27f,.195f,.125f),cl(s*.9f)*.35f+.35f*ss(1.0f,.0f,p.z));rough(r,p,.8f,.03f,f);break;}
 case MROOF:{F k=h01(h.id,13);r.a=mix(V(.40f,.300f,.200f),V(.49f,.385f,.270f),k)*(1+q*.3f+g*.25f+n2(p.x*.045f,p.y*.045f)*.35f);rough(r,p,1.2f,.03f,f);break;}
 case MAT_:{F a=sinf(u*52)*sinf(v*52);r.a=V(.40f,.30f,.15f)*(1+.25f*a*aaw(.12f,f)+.3f*(h01(h.id,14)-.5f)+g*.2f);r.tr=.10f;break;}
 case TMBR:{F a=n2(u*.6f,v*.03f);r.a=V(.17f,.085f,.040f)*(1+a*.6f+g*.2f);r.f0=.04f;r.gl=.14f;break;}
 case WOOD:r.a=V(.155f,.100f,.058f)*(1+n2(u*.03f,v*.5f)*.8f);break;
 case LIME:{F j=blk(p.x,p.y,1.35f,1.05f,f,id,.022f);if(fabsf(r.n.z)<.5f)j=blk(u,v,1.6f,.7f,f,id,.018f);r.a=V(.52f,.470f,.385f)*(1+q*.22f+g*.16f+id*.20f)*(1-.40f*j);r.f0=.04f;r.gl=.20f;rough(r,p,.6f,.012f,f);break;}
 case BREC:{F j=blk(p.x,p.y,.95f,.66f,f,id,.02f);F w=n2(p.x*.35f,p.y*.35f)+.5f*n2(p.x*1.1f,p.y*1.1f);r.a=mix(V(.36f,.125f,.080f),V(.56f,.44f,.34f),ss(.05f,.4f,w*aaw(.2f,f)))*(1+id*.25f+q*.15f)*(1-.4f*j);r.f0=.04f;r.gl=.25f;break;}
 case BPAV:{F j=blk(p.x,p.y,.51f,.51f,f,id,.014f);r.a=V(.44f,.310f,.200f)*(1+q*.35f+g*.2f+id*.3f)*(1-.36f*j);r.f0=.04f;r.gl=.12f;rough(r,p,.5f,.012f,f);break;}
 case SOIL:r.a=V(.12f,.085f,.055f)*(1+g*.3f);break;
 case GOLD:r.a=V(.62f,.37f,.075f);r.f0=.55f;r.gl=.75f;break;case BRNZ:r.a=V(.26f,.150f,.055f);r.f0=.35f;r.gl=.6f;break;
 case WATR:r.a=V(.02f,.035f,.03f);r.f0=.03f;r.gl=.95f;break;
 case TUNI:{V c=pal(h.id,3)*(.8f+.4f*h01(h.id,4));F z=v;if(fabsf(z-.16f)<.05f||fabsf(z-1.02f)<.035f)c=mix(pal(h.id,8),V(.55f,.36f,.10f),.4f);if(TK.size()>h.id&&TK[h.id]==P_WOM&&z>1.2f)c=pal(h.id,5)*.9f;if(TK.size()>h.id&&TK[h.id]==P_GRD)c=mix(V(.42f,.09f,.045f),V(.50f,.38f,.12f),fabsf(z-.6f)<.07f?1.f:0.f);if(TK.size()>h.id&&TK[h.id]==P_MAN&&fabsf(u*1.4f+z-1.25f)<.10f)c=pal(h.id,9);r.a=c;break;}
 case SKIN:r.a=V(.235f,.130f,.078f);break;
 case BIRD:r.a=mix(V(.20f,.20f,.21f),V(.40f,.39f,.37f),h01(h.id,2));r.tr=.12f;break;
 case PALM:{F k=h01(h.id,7);r.a=mix(V(.062f,.088f,.030f),V(.100f,.118f,.040f),k);r.tr=.45f;break;}
 case TAMR:r.a=V(.20f,.115f,.045f);r.tr=.1f;break;
 case VINE:{F k=h01((int)(h.id),7);F n=n2(p.x*.05f,p.y*.05f+p.z*.05f);r.a=mix(V(.045f,.095f,.018f),V(.090f,.140f,.028f),cl(k*.6f+n*.6f+.25f));r.tr=.60f;break;}
 case FLWP:{int k=(int)(h01(h.id,17)*4);r.a=k==0?V(.62f,.10f,.16f):k==1?V(.62f,.50f,.42f):k==2?V(.62f,.30f,.05f):V(.40f,.10f,.36f);r.tr=.45f;break;}
 case REEDP:r.a=V(.120f,.150f,.050f)*(1+.5f*(h01(h.id,7)-.5f));r.tr=.45f;break;
 case FLAME:{F t=cl((p.z-floorf(p.z))*1.f);(void)t;r.a=V(0);r.e=V(1.f,.50f,.13f)*(9+2.5f*sinf(TT*17+h.id*3.1f)+1.5f*sinf(TT*29+h.id));break;}
 case JAR:r.a=V(.36f,.185f,.100f)*(1+.4f*(h01(h.id,21)-.5f)+g*.3f);break;
 case SAIL:{F a=n2(u*.12f,v*.12f);r.a=V(.56f,.48f,.36f)*(1+a*.35f)*(1-.2f*ss(.46f,.5f,fabsf(u-floorf(u)-.5f)));r.tr=.40f;break;}
 case DHOLE:case DARK:r.a=V(.028f,.020f,.014f);break;
 case WFALL:case FOAM:{r.a=V(.80f,.86f,.88f);r.tr=.5f;break;}
 case FLAT:{F s=h01(floorf(p.x/23),floorf(p.y/23));r.a=(s<.35f?V(.44f,.40f,.34f):s<.7f?V(.36f,.31f,.25f):V(.50f,.45f,.38f))*(1+q*.4f+g*.3f);break;}
 case MOD:{F fl=3.0f,wd=3.2f;F x=u/wd,y=v/fl;F fx=x-floorf(x),fy=y-floorf(y);F s2=h01(floorf(p.x/17),floorf(p.y/17),3);V wl=s2<.4f?V(.50f,.43f,.33f):s2<.8f?V(.44f,.35f,.25f):V(.60f,.56f,.48f);F w=aaw(2.2f,f*.8f);bool win=fx>.36f&&fx<.64f&&fy>.32f&&fy<.76f&&v>.4f;r.a=mix(wl*.9f,win?V(.05f,.045f,.042f):wl,w);break;}
 case LEAF:{F k=h01(h.id,7);V c=mix(V(.050f,.080f,.024f),V(.085f,.105f,.034f),k);r.a=c*(1+q*.4f);r.tr=.55f;break;}
 case CYP:{F k=h01(h.id,7);r.a=mix(V(.030f,.056f,.022f),V(.046f,.070f,.028f),k);r.tr=.25f;break;}
 case BARK:r.a=V(.125f,.092f,.065f);break;
 case TER:{if(fabsf(p.x)>1985||fabsf(p.y)>1985){V c;if(SITE==1){F a=.28f,cs=cosf(a),sn=sinf(a);F U=p.x*cs+p.y*sn,W=-p.x*sn+p.y*cs;F cu=floorf(U/240);F W2=W+fmodf(fabsf(cu),2.f)*70;F cv=floorf(W2/170);F hh=h01(cu,cv,1);F su=floorf((U-cu*240)/(hh<.5f?24.f:240.f)),sv=floorf((W2-cv*170)/(hh<.5f?170.f:21.f));F t=h01(cu*97+su,cv*89+sv,2);V k=t<.30f?V(.115f,.150f,.045f):t<.54f?V(.085f,.125f,.035f):t<.66f?V(.30f,.235f,.10f):t<.78f?V(.26f,.20f,.13f):t<.92f?V(.145f,.165f,.06f):V(.20f,.15f,.095f);V m_(.145f,.150f,.066f);c=mix(m_,k,aaw(60.f,f)*.85f);F gv=ss(.15f,.45f,n2(p.x*.00035f,p.y*.00035f)+.5f*n2(p.x*.0016f,p.y*.0016f));c=mix(c,V(.045f,.062f,.024f),gv*.75f);}
     else{F gv=ss(-.15f,.35f,n2(p.x*.0004f,p.y*.0004f)+.4f*n2(p.x*.002f,p.y*.002f));c=mix(V(.36f,.28f,.19f),V(.075f,.090f,.040f),gv*.8f);}r.a=c*(1+n2(p.x*.003f,p.y*.003f)*.35f);break;}
   F m[6];cls(p.x,p.y,log2f(max(f,.5f)),m);V c(m[0]*m[0]*.55f,m[1]*m[1]*.55f,m[2]*m[2]*.55f);F vg=m[5],rd=m[4];F fn=f<.3f?n2(p.x*.8f,p.y*.8f)*.5f:0;F gr=n2(p.x*.05f,p.y*.05f)+g*.7f+fn;
   if(SITE==1){r.a=c*(1+gr*.42f);if(f<.12f&&vg>.4f)r.a=r.a*(1+.5f*n2(p.x*2.6f,p.y*2.6f));F ra=ss(.35f,.7f,rd);r.a=mix(r.a,V(.47f,.375f,.265f)*(1+q*.2f+gr*.18f),ra*.85f);if(p.z<-1.2f)r.a=mix(r.a,V(.20f,.150f,.095f)*(1+gr*.3f),.8f);rough(r,p,1.6f,.05f,f);}
   else{V soil=mix(c,V((c.x+c.y+c.z)/3)*V(1.24f,1.02f,.76f),.65f)*1.18f*(1+gr*.45f);F cr=n2(p.x*.02f+.2f,p.y*.02f);soil=mix(soil,V(.60f,.545f,.45f),cl(cr*.9f-.12f)*.45f);V grass=V(.115f,.125f,.048f)*(1+gr*.5f);r.a=mix(soil,grass,ss(.22f,.75f,vg+gr*.20f)*.72f);r.a=mix(r.a,V(.42f,.36f,.275f)*(1+q*.2f+g*.1f),ss(.25f,.6f,rd)*.7f);if(p.z<-1.2f)r.a=mix(r.a,V(.11f,.085f,.055f),ss(-1.2f,-2.2f,p.z));rough(r,p,1.4f,.09f,f);}
   break;}
 default:r.a=V(.5f);}
 return r;}
