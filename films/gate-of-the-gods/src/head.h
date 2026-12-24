#include "base.h"
#include <embree4/rtcore.h>
#include "cam.h"
struct Scene{string name;int site=1;F dur=9;function<F(F)>az,el;function<void(F,Cam&)>cam;F expo=1,mie=6e-6f,haze=1,sat=1.05f;V grade=V(1);bool night=false;F mw=0;F cir=0;F fog=0,fogz=0,fogh=20;F wave=.03f;F star=0;F maz=0,mel=0,moon=0;F vol=0,volz=0,volh=30;V flood=V(0);F fldh=30;int glass=0,passes=3,spp=0;F gi=0,am2=.85f;};
Scene*S;vector<Scene>SC;F TT=0,sel=0;V sdir;Atm A;vector<V>Cb;V nightAmb(.010f,.015f,.028f);int SITE=0;V Ldir,Lcol;F Lel=0;
#include "stars.h"
V cirrus(V d,V c){if(S->cir<=0||d.z<.012f)return c;F t=9000/(d.z+.035f);F x=d.x*t+TT*14,y=d.y*t+TT*5;F u=x*.82f+y*.57f,v=-x*.57f+y*.82f;F w=n2(u*2.2e-6f+.1f,v*2.2e-6f)*.6f;F n=n2(u*5e-6f+w*.05f,v*1.6e-5f+w*.12f)*.75f+n2(u*2.1e-5f,v*6.5e-5f+w*.2f)*.33f+n2(u*8e-5f,v*2.4e-4f)*.14f;F m=n2(x*1.5e-6f+.6f,y*1.5e-6f+.3f);F a=ss(.05f,.75f,n+m*.55f+.02f)*S->cir*ss(.012f,.09f,d.z);
 F ct=dot(d,sdir);V sun=A.tr(9000,sdir.z+.045f)*A.sunI;V cc=sun*(.055f+.16f*powf(cl(ct*.5f+.5f),10))+A.amb*.16f;return mix(c,cc,cl(a*.8f));}
V tint(V c,F z){if(S->night){F k=expf(-max(z,0.f)*4.5f);return c*mix(V(.58f,.80f,1.38f),V(1.12f,.70f,.92f),k);}F k=expf(-max(z,0.f)*3.2f)*cl(1.2f-sel*1.6f);return c*mix(V(1),V(1.09f,.905f,1.05f),k);}
V skyc(V d,bool disc=true){V c=tint(A.sky(norm(V(d.x,d.y,max(d.z,.012f)))),d.z);if(!S->night)c=cirrus(d,c);if(sel>-.02f&&disc){V s=A.tr(A.alt,sdir.z)*A.sunI;F a=acosf(cl(dot(d,sdir),-1,1));c+=s*(ss(.0066f,.0050f,a)*10+expf(-a*50)*.20f);}
 if(S->night&&S->moon>0)c+=V(.0042f,.0078f,.0175f)*(.8f+1.5f*expf(-max(d.z,0.f)*5));
 if(S->star>0&&d.z>0)c+=stars(d,1)*S->star*ss(.02f,.3f,d.z);
 if(S->moon>0){F a=acosf(cl(dot(d,Ldir),-1,1));const F R=.0105f;F k=ss(R*1.03f,R*.97f,a);if(k>0){V x=norm(cross(Ldir,V(0,0,1))),y=cross(x,Ldir);F u=dot(d,x)/R,v=dot(d,y)/R;F m=1-.42f*ss(.02f,.45f,n2(u*.11f+.31f,v*.11f+.62f)+.25f*n2(u*.4f,v*.4f))-.10f*n2(u*.9f,v*.9f);c=mix(c,V(1.f,.965f,.88f)*(m*S->moon*1.05f*sqrtf(max(0.f,1-.35f*(u*u+v*v)))),k);}c+=V(.85f,.92f,1.f)*S->moon*(.10f*expf(-a*22)+.035f*expf(-a*5));}return c;}
V fogc(V d){V c=A.sky(norm(V(d.x,d.y,.06f)))*.75f;F ct=dot(d,sdir);c+=A.sunc*(.035f+.10f*powf(cl(ct*.5f+.5f),8))+A.amb*.06f;return c;}
V aerial(V c,V d,F t,V o,V*TO=0){F h0=max(o.z,0.f),h1=max(o.z+d.z*t,0.f);auto av=[&](F H){F a=expf(-h0/H),b=expf(-h1/H);F dd=(h1-h0)/H;return fabsf(dd)<1e-3f?a:(a-b)/dd;};F r=av(8000)*t,m=av(900)*t*S->haze;V od=bR*r+V(A.mie*1.65f)*m;V T=vexp(od*-1);V e=norm(V(d.x,d.y,max(d.z,.02f)));V in=tint(A.sky(e),e.z);if(S->night&&S->moon>0)in+=V(.0042f,.0078f,.0175f)*1.6f;if(S->night)in=in+V(.010f,.011f,.018f);c=c*T+in*(V(1)-T);if(TO)*TO=T;
 if(S->fog>0){F zt=S->fogz+S->fogh*4;F t0=0,t1=min(t,9000.f);if(o.z>zt){if(d.z>=0)return c;t0=(o.z-zt)/-d.z;}else if(d.z>0)t1=min(t1,(zt-o.z)/d.z);if(t1>t0){F s=0;const int N=5;for(int k=0;k<N;k++){F q=t0+(t1-t0)*(k+.5f)/N;V p=o+d*q;F n=.42f+1.25f*n2(p.x*2.6e-4f+TT*.0009f,p.y*2.6e-4f)+.7f*n2(p.x*1.1e-3f+TT*.002f,p.y*1.1e-3f);s+=expf(-max(p.z-S->fogz,0.f)/S->fogh)*max(n,0.f);}F a=1-expf(-s/N*(t1-t0)*S->fog);c=mix(c,fogc(d),a*.92f);if(TO)*TO=*TO*(1-a*.92f);}}return c;}
#include "mesh.h"
#include "arch.h"
#include "proto.h"
#include "bab.h"
