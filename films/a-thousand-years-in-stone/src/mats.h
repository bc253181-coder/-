struct Mt{V a;V e;F f0=0,gl=0;V n;F tr=0;F ao=1;};
static inline F aaw(F p,F px){return cl(1.4f-px/p*2.8f);}
static inline F blk(F u,F v,F w,F h,F f,F&id,F jw=.025f){F b=v/h;int r=floorf(b);F a=u/w+.5f*(r&1);int q=floorf(a);id=h01(q,r,5)-.5f;F fa=a-q,fb=b-r;F k=aaw(h,f);id*=k;return k*max(ss(jw/h,0.f,min(fb,1-fb)),ss(jw/w,0.f,min(fa,1-fa)));}
// 高度纹理 -> 法线+AO
void bump(Mt&r,const Hit&h,int tx,F su,F sv,F amp,F f,F*out=0){F u=h.u/su,v=h.v/sv,fp=f/min(su,sv);F e=max(1.2f/TX[tx].m[0].w,fp*.6f);F c=TX[tx].g(u,v,fp),cu=TX[tx].g(u+e,v,fp),cv=TX[tx].g(u,v+e,fp);V t=fabsf(r.n.z)>.96f?V(1,0,0):norm(cross(V(0,0,1),r.n)),b=cross(r.n,t);r.n=norm(r.n-t*((cu-c)/(e*su)*amp)-b*((cv-c)/(e*sv)*amp));r.ao*=mix(.80f,mix(.42f,1.06f,ss(.0f,.62f,c)),cl(1.3f-fp*14));if(out)*out=c;}
V pal(uint32_t id,int s){static const V C[12]={V(.62f,.05f,.06f),V(.75f,.32f,.03f),V(.70f,.50f,.05f),V(.55f,.03f,.22f),V(.04f,.28f,.20f),V(.05f,.12f,.42f),V(.70f,.68f,.62f),V(.62f,.60f,.55f),V(.40f,.05f,.30f),V(.10f,.35f,.45f),V(.55f,.20f,.10f),V(.25f,.25f,.28f)};return C[min(11,(int)(h01(id,s)*12))];}
const V CM(.72f,.695f,.65f),CR(.40f,.150f,.085f),CPK(.585f,.355f,.25f),CWH(.67f,.515f,.40f),CHP(.53f,.200f,.135f),CGR(.42f,.250f,.142f);
Mt mat(const Hit&h,V d,F px){Mt r;r.n=h.n;V p=h.p;F f=px/max(.18f,-dot(d,h.ng));F q=n2(p.x*.013f+p.z*.011f,p.y*.013f+p.z*.017f),g=n2(p.x*.11f+p.z*.05f,p.y*.11f+p.z*.13f)*cl(1.3f-f*3);F u=h.u,v=h.v,id=0;auto T=[&](int t,F su,F sv){return TX[t].g(u/su,v/sv,f/min(su,sv));};
 auto marb=[&](F id_){V c=CM*(1+q*.10f+g*.09f+id_*.13f);F s=n2(p.x*.05f+p.y*.05f,p.z*.008f);c=mix(c,V(.60f,.53f,.43f),cl(s*.55f+.02f)*.55f);r.f0=.04f;r.gl=.13f;return c;};
 auto redc=[&](F id_){V c=CR*(1+q*.25f+g*.2f+id_*.35f);return mix(c,V(.46f,.23f,.14f),cl(n2(p.x*.2f+p.z*.3f,p.y*.2f)*.8f));};
 switch(h.m){
 case MAR:case MARD:{F j=h.m==MARD?blk(u,v,2.0f,.95f,f,id,.03f):blk(u,v,1.7f,.8f,f,id,.02f);r.a=marb(id)*(1-.30f*j);break;}
 case MARJ:{F b=v/.62f;F w=aaw(.62f,f);F fz=b-floorf(b);F a=u+.5f*((int)floorf(b)&1),fa=a-floorf(a);id=(h01(floorf(a),floorf(b),5)-.5f)*w;r.a=marb(id*1.3f);F e=max(ss(.10f,.05f,min(fz,1-fz)),ss(.05f,.02f,min(fa,1-fa)));r.a=r.a*(1-.52f*e*w-.10f*(1-w));break;}
 case MARI:{r.a=marb(0);F t=T(0,2.6f,2.6f),w=ss(.30f,.62f,t);w=mix(t*.9f,w,aaw(.3f,f));V ink=mix(V(.055f,.075f,.06f),V(.20f,.05f,.035f),ss(-.2f,.4f,n2(p.x*.7f+p.y*.7f,p.z*.7f)));r.a=mix(r.a,ink,w*.86f);break;}
 case MARL:{r.a=marb(0);F t=T(0,.62f,.62f);r.a=mix(r.a,V(.07f,.075f,.065f),ss(.15f,.75f,t)*.80f);break;}
 case MARL2:{r.a=marb(0);F x=u/1.7f;F a=fabsf(x-floorf(x)-.5f)*2,b=fabsf(v*2-1);F k=fabsf(sinf(x*PI))*.72f;F e=min(fabsf(b-k),1.f);F w=ss(.16f,.06f,e)+ss(.34f,.22f,hypotf(a*1.2f,b*.9f));if(b>.88f)w=1;r.a=mix(r.a,V(.10f,.095f,.08f),cl(w)*.75f);break;}
 case MARC:{r.a=marb(0);F t=TX[1].g(-u/(1.45f*16),v,f/(1.45f)*.0625f*1.f);if(v<.05f||v>.95f)t=.8f;r.a=mix(r.a,V(.02f,.02f,.022f),ss(.12f,.55f,t)*.94f);break;}
 case MARF:{r.a=marb(0);bump(r,h,0,1.5f,1.5f,.022f,f);break;}
 case MARV:{r.a=marb(0)*.98f;F a=u*4,b=v*9;F e=min(fabsf(sinf((a+b)*PI*.5f)),fabsf(sinf((a-b)*PI*.5f)));r.a=r.a*(1-.28f*ss(.20f,.05f,e));r.ao*=.84f+.2f*e;break;}
 case CREN:{r.a=marb(0);F x=u/1.15f;F a=fabsf(x-floorf(x)-.5f)*2,vv=p.z*1.f;(void)vv;F b=v-floorf(v+1e-3f);F w=ss(.10f,.03f,fabsf(a-(1-b)*.9f));F wa=aaw(1.1f,f);r.a=mix(r.a,V(.09f,.09f,.08f),.6f*w*wa+.12f*(1-wa));break;}
 case JALI:case JALR:{V c=h.m==JALI?marb(0):redc(0);F t=T(3,.9f,.9f);F w=aaw(.22f,f);F k=mix(.62f,ss(.4f,.6f,t),w);r.a=mix(V(.018f,.015f,.012f),c,k);r.gl=0;break;}
 case REDS:{F j=blk(u,v,1.3f,.55f,f,id,.018f);r.a=redc(id)*(1-.34f*j);break;}
 case REDI:{r.a=redc(0);F t=T(0,2.2f,2.2f);r.a=mix(r.a,CM*.92f,ss(.25f,.7f,t)*.85f);break;}
 case REDL:{r.a=redc(0);F t=T(0,.7f,.7f);r.a=mix(r.a,CM*.9f,ss(.2f,.7f,t)*.7f);break;}
 case REDV:{r.a=redc(0);F a=u*4,b=v*8;F e=min(fabsf(sinf((a+b)*PI*.5f)),fabsf(sinf((a-b)*PI*.5f)));r.a=mix(r.a,CM*.9f,.7f*ss(.18f,.06f,e));break;}
 case CRER:{r.a=redc(0);F x=u/1.2f;F a=fabsf(x-floorf(x)-.5f)*2,b=v-floorf(v+1e-3f);r.a=mix(r.a,CM*.9f,.7f*ss(.12f,.04f,fabsf(a-(1-b)*.9f))*aaw(1.f,f));break;}
 case RPAV:case PAVE2:case GPAV:case MPAV:case SARO:{F s=h.m==MPAV?1.1f:.8f;F j=blk(p.x*.9997f+p.y*.026f,p.y*.9997f-p.x*.026f,s*1.6f,s,f,id,.02f);V c=h.m==RPAV?mix(redc(0),V(.42f,.30f,.23f),.55f):h.m==MPAV?CM*.86f:h.m==SARO?mix(CPK,CR,.55f):V(.40f,.275f,.185f);r.a=c*(1+q*.35f+g*.2f+id*.4f)*(1-.35f*j);r.f0=.04f;r.gl=h.m==MPAV?.35f:.12f;break;}
 case LAWN:case GRAS:{F n=n2(p.x*.09f,p.y*.09f)+(f<.2f?n2(p.x*1.3f,p.y*1.3f)*.55f+n2(p.x*5.f,p.y*5.f)*.4f:0);r.a=V(.068f,.125f,.026f)*(1+n*.6f+q*.4f);r.a=mix(r.a,V(.13f,.135f,.05f),cl(q*.8f));if(h.n.z>.9f&&f<.05f){V t(n2(p.x*3.f,p.y*3.f+.3f),n2(p.x*3.f+.5f,p.y*3.f),0);r.n=norm(r.n+t*.5f);}break;}
 case FLWR:{F n=h01(floorf(p.x*7),floorf(p.y*7));V c=n<.55f?V(.05f,.10f,.03f):n<.75f?V(.60f,.30f,.03f):n<.9f?V(.55f,.05f,.10f):V(.65f,.60f,.50f);r.a=mix(V(.20f,.14f,.05f),c,aaw(.14f,f));break;}
 case HEDG:{F n=h01(floorf(p.x*9),floorf(p.y*9),floorf(p.z*9));r.a=V(.05f,.095f,.028f)*(.7f+.6f*mix(.5f,n,aaw(.12f,f)));r.n=norm(r.n+V(h01(floorf(p.x*9),3,floorf(p.y*9))-.5f,h01(floorf(p.y*9),4,floorf(p.x*9))-.5f,0)*(.9f*aaw(.12f,f)));break;}
 case GOLD:r.a=V(.62f,.37f,.075f);r.f0=.55f;r.gl=.75f;break;case GOLDK:r.a=V(.20f,.13f,.045f);r.f0=.35f;r.gl=.6f;break;
 case WATR:r.a=V(.02f,.035f,.03f);r.f0=.03f;r.gl=.95f;r.n=norm(V(n2(p.x*.07f+TT*.01f,p.y*.07f)*.02f,n2(p.x*.07f+.5f,p.y*.07f-TT*.01f)*.02f,1));break;
 case STAT:{V c=SITE==4?CGR:SITE==2?CPK:CR;F s=n2(u*.6f,v*.6f)*.35f;r.a=c*(1.0f+q*.2f+s);r.ao=.9f;break;}
 case NAND:{r.a=V(.075f,.066f,.058f)*(1+q*.3f+n2(u*.8f,v*.8f)*.4f);r.f0=.05f;r.gl=.4f;break;}
 case CLTH:{V c=pal(h.id,3)*(.75f+.5f*h01(h.id,4));F l=dot(c,V(.3f,.5f,.2f));c=mix(V(l*1.02f,l*.95f,l*.88f),c,.72f)*.72f;if(TK[h.id]==P_MAN){c=v<.86f?V(.30f,.27f,.23f)*(.25f+1.2f*h01(h.id,5)):mix(c,V(.55f,.52f,.47f),h01(h.id,6)<.5f?.8f:.15f);}else{if(v<.10f||fabsf(v-.62f-.35f*u)<.035f)c=V(.55f,.36f,.09f);else if(v>1.02f&&v<1.30f)c=mix(c,pal(h.id,8)*.6f,.7f);}r.a=c;break;}case SKIN:r.a=V(.17f,.095f,.06f);if(p.z>0&&h01(h.id,9)>.0f&&h.n.z>.35f)r.a=V(.025f,.02f,.018f);break;
 case BIRD:r.a=mix(V(.17f,.175f,.19f),V(.34f,.34f,.35f),h01(h.id,2));r.tr=.12f;break;
 case RKG:r.a=V(.035f,.125f,.06f);r.f0=.04f;r.gl=.4f;break;case RKY:r.a=V(.56f,.36f,.045f);r.f0=.04f;r.gl=.25f;break;case WOOD:r.a=V(.115f,.075f,.045f)*(1+n2(u*.03f,v*.5f)*.8f);break;
 case PALM:{F k=h01(h.id,7);r.a=mix(V(.060f,.100f,.022f),V(.105f,.130f,.030f),k);r.tr=.5f;break;}
 case GRAN:case GRNC:case GRNL:{F j=h.m==GRAN?blk(u,v,1.9f,.62f,f,id,.022f):0;F n=n2(p.x*.35f+p.z*.21f,p.y*.35f+p.z*.4f);r.a=CGR*(1+q*.35f+g*.25f+id*.32f+n*.22f)*(1-.4f*j);r.a=mix(r.a,V(.50f,.24f,.12f),cl(n2(p.x*.045f+7,p.y*.045f+p.z*.06f)*.9f)*.6f);
   if(h.m==GRNC)bump(r,h,2,5.2f,5.2f,.42f,f);if(h.m==GRNL)bump(r,h,4,1.9f,.95f,.045f,f);
   F s=n2((p.x+p.y)*.11f,p.z*.02f)+n2(p.x*.02f,p.y*.02f+p.z*.01f)*.6f;r.a=mix(r.a,V(.10f,.088f,.072f),cl(s*1.3f+.02f)*.62f*ss(2,30,p.z)+.35f*ss(.6f,1.f,h.n.z)*ss(10,20,p.z));break;}
 case GRSH:r.a=CGR*.16f;break;
 case RSTN:{F j=blk(u,v,1.3f,.55f,f,id,.012f);r.a=V(.46f,.215f,.135f)*(1+q*.12f+g*.14f+id*.12f)*(1-.2f*j);break;}
 case WINL:{r.a=V(.10f,.12f,.10f);F t=TX[3].g(u/.6f,v/.6f,f/.6f);r.a=mix(r.a,CWH,ss(.4f,.6f,t)*aaw(.14f,f)+.6f*(1-aaw(.14f,f)));if(S->flood.x>0)r.e=V(1.f,.62f,.28f)*(.55f*(1-.5f*t));break;}
 case STUC:{r.a=mix(V(.50f,.34f,.21f),V(.56f,.42f,.28f),cl(q+.5f))*(1+g*.35f);F s=n2((p.x+p.y)*.2f,p.z*.05f);r.a=mix(r.a,V(.13f,.11f,.09f),cl(s)*.55f);break;}
 case PNK:case PNKC:case PNKL:{F j=h.m==PNK?blk(u,v,1.5f,.6f,f,id,.012f):0;r.a=CPK*(1+q*.10f+g*.12f+id*.12f)*(1-.22f*j);if(h.m==PNKC)bump(r,h,2,3.6f,3.6f,.26f,f);if(h.m==PNKL)bump(r,h,4,2.4f,1.2f,.06f,f);break;}
 case WHT:case WHTL:{r.a=CWH*(1+q*.07f+g*.06f);r.f0=.04f;r.gl=.12f;if(h.m==WHTL)bump(r,h,0,1.8f,1.8f,.035f,f);break;}
 case HPK:case HPT:case HWH:case HDOM:{F s=n2((p.x+p.y)*.12f,p.z*.015f);V c=CHP*(1+q*.25f+g*.14f+s*.22f);c=mix(c,V(.60f,.33f,.22f),cl(n2(p.x*.06f+p.z*.05f,p.y*.06f+3)*.9f));r.a=c;V w=V(.80f,.72f,.62f)*(1+g*.1f+s*.12f);if(h.m==HPT){F t=T(0,1.25f,1.25f);r.a=mix(c,w,ss(.25f,.7f,t)*.85f);}if(h.m==HWH)r.a=w;if(h.m==HDOM){F a=u*2.2f;F e=fabsf(a-floorf(a)-.5f);r.a=mix(c*1.08f,w,.55f*ss(.40f,.47f,e)*aaw(.4f,f));}break;}
 case HIN:{r.a=mix(V(.76f,.62f,.46f),V(.70f,.54f,.38f),cl(q+.5f))*(1+g*.10f);if(p.z<0)break;break;}
 case FLOR:{F j=blk(u,v,.9f,.9f,f,id,.012f);r.a=V(.34f,.20f,.14f)*(1+id*.18f+g*.2f)*(1-.3f*j);r.f0=.04f;r.gl=.42f;break;}
 case HWN:{F t=T(3,.42f,.42f);F w=aaw(.10f,f);F k=mix(.60f,ss(.4f,.6f,t),w);V c=mix(V(.030f,.018f,.014f),CHP*.95f,k);int s=(int)(h01(floorf(p.z*1.7f),floorf(p.x*1.9f+p.y*3.1f),4)*5);if(s==0&&w>.0f&&k<.5f)c=V(.03f,.10f,.12f);r.a=c;break;}
 case GLS:{static const V G[6]={V(.95f,.10f,.05f),V(1.f,.55f,.04f),V(.10f,.62f,.16f),V(.06f,.24f,.95f),V(.90f,.80f,.15f),V(.65f,.10f,.60f)};V c=G[((int)(v+.01f))%6];r.a=c*.10f;r.e=c;r.f0=.04f;r.gl=.3f;break;}
 case SHOP:{F x=u/3.6f;F fx=x-floorf(x);V c=CHP*(1+q*.2f);bool in=fx>.12f&&fx<.88f&&v<3.0f;if(in){int i=floorf(x);V s=pal(i*13+(int)(v*2.2f)*7+(int)(fx*9)*31,1)*.35f;r.a=v>2.55f?V(.75f,.72f,.65f)*(.5f+.5f*h01(i,3)):mix(s*.7f,V(.05f,.035f,.03f),.45f);r.ao=.6f;}else r.a=c;break;}
 case AWN:{F x=u/.5f;r.a=(int)floorf(x+50)&1?V(.60f,.55f,.45f):pal((int)(u/7)+17,2)*.7f;break;}
 case FLAG:r.a=fabsf(v-.5f)<.17f?V(.75f,.7f,.65f):V(.70f,.05f,.04f);r.tr=.3f;break;
 case DARK:r.a=V(.02f,.015f,.012f);break;case CONC:r.a=V(.40f,.385f,.355f)*(1+q*.3f+g*.18f);break;
 case ASPH:{r.a=V(.095f,.090f,.085f)*(1+q*.3f+g*.2f);if(fabsf(u)<.08f&&fmodf(v+4000,6.f)<3)r.a=V(.42f);break;}
 case GLASS:r.a=V(.08f,.10f,.11f);r.f0=.06f;r.gl=.8f;break;case LAMP:r.a=V(.8f);if(Lel<.03f||S->night)r.e=V(1.f,.62f,.26f)*7;break;
 case MOD:{F fl=3.0f,wd=2.7f;F x=u/wd,y=v/fl;F fx=x-floorf(x),fy=y-floorf(y);F s=h01(floorf(u/330*41),3),s2=h01(floorf(p.x/17),floorf(p.y/17),3);V wl;if(SITE==3)wl=s2<.55f?mix(V(.50f,.24f,.15f),V(.55f,.31f,.21f),s):s2<.8f?V(.56f,.44f,.32f):V(.60f,.56f,.50f);else if(SITE==4)wl=s2<.35f?V(.52f,.48f,.41f):s2<.55f?V(.46f,.36f,.24f):s2<.62f?V(.32f,.38f,.37f):s2<.75f?V(.44f,.31f,.25f):V(.40f,.38f,.34f);else wl=s2<.35f?V(.38f,.25f,.19f):s2<.7f?V(.52f,.48f,.41f):V(.46f,.40f,.33f);wl=wl*(1+.25f*n2((p.x+p.y)*.1f,p.z*.02f));F w=aaw(2.2f,f*.8f);bool win=fx>.30f&&fx<.70f&&fy>.30f&&fy<.78f&&v>.4f;V gc(.05f,.045f,.042f);r.a=mix(wl*.86f+gc*.14f,win?gc:wl,w);if(S->night||S->star>0){F L=h01(floorf(x),floorf(y),13);V wc=mix(V(1.f,.62f,.30f),V(.95f,.85f,.72f),h01(floorf(x),floorf(y),17));r.e=mix(wc*.014f,win?wc*(L>.72f?.22f:0.f):V(0),w);}break;}
 case FLAT:{F s=h01(floorf(p.x/23),floorf(p.y/23));r.a=(s<.35f?V(.40f,.37f,.33f):s<.7f?V(.33f,.29f,.25f):SITE==4?V(.34f,.17f,.11f):V(.46f,.42f,.37f))*(1+q*.4f+g*.3f);break;}
 case LEAF:{F k=h01(h.id,7);V c=mix(V(.040f,.080f,.018f),V(.078f,.108f,.024f),k);r.a=c*(1+q*.4f);r.tr=.55f;break;}
 case CYP:{F k=h01(h.id,7);r.a=mix(V(.026f,.056f,.020f),V(.040f,.070f,.024f),k);r.tr=.25f;break;}
 case BARK:r.a=V(.10f,.08f,.062f);break;
 case TER:{if(fabsf(p.x)>1985||fabsf(p.y)>1985){if(FW){F u_=(p.x-FARP[0].x)/50,v_=(FARP[0].y-p.y)/50;if(u_>0&&v_>0&&u_<FW-1.01f&&v_<FH-1.01f){int i=u_,j=v_;F a=u_-i,b=v_-j;const V*c=&FARC[j*FW+i];V k=mix(mix(c[0],c[1],a),mix(c[FW],c[FW+1],a),b);r.a=k*k*.58f;break;}}r.a=(SITE==4?V(.10f,.13f,.055f):SITE==3?V(.24f,.19f,.135f):V(.15f,.15f,.09f))*(1+n2(p.x*.0004f,p.y*.0004f)*.5f+n2(p.x*.003f,p.y*.003f)*.4f);break;}
   F m[6];cls(p.x,p.y,log2f(max(f,.5f)),m);V c(m[0]*m[0]*.55f,m[1]*m[1]*.55f,m[2]*m[2]*.55f);F vg=m[5],rd=m[4];F gr=n2(p.x*.05f,p.y*.05f)+g*.7f+(f<.3f?n2(p.x*.8f,p.y*.8f)*.4f:0);V grass=V(.085f,.115f,.032f)*(1+gr*.55f),soil=(SITE==1?V(.37f,.315f,.235f):SITE==4?V(.36f,.23f,.14f):V(.29f,.23f,.165f))*(1+gr*.3f);V nr=mix(soil,grass,ss(.25f,.75f,vg+gr*.15f));r.a=mix(c*V(1.05f,1,.9f),nr,ss(6,1.5f,f)*.8f);F ra=ss(.35f,.7f,rd);r.a=mix(r.a,V(.16f,.152f,.142f)*(1+q*.2f),ra*.9f);if(SITE==1&&p.z<-7.9f)r.a=r.a*.62f;break;}
 default:r.a=V(.5f);}
 return r;}
