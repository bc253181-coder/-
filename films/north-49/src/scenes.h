vector<Scene>SC;
static V pt(F x,F y,F z){return V(x,y,z);}
static F gh(int g,F x,F y){return G[g].bic(x,y);}
void props(const Cam&c){
 if(S->name=="s7"){V q=c.p;yurts(c,{{8290,5905,3.1f,-1.9f},{8276,5921,3.1f,-1.7f},{8262,5944,2.8f,-1.6f}},0);}
 if(S->name=="s9"){yurts(c,{{8254,5857,3.1f,1.15f},{8268,5846,3.0f,1.75f},{8281,5833,2.9f,2.0f}},.75f);}
 if(S->name=="s8"){struct H{F z;int i;};vector<pair<F,int>>o;const int N=26;F bx=8300,by=5960;for(int i=0;i<N;i++){F y=by-6+h01(i,1,77)*34;o.push_back({y,i});}sort(o.rbegin(),o.rend());
  for(auto&e:o){int i=e.second;F v=11.5f+h01(i,5,77)*.9f;F x=8222+h01(i,2,77)*52+v*TT*.98f;F y=e.first;V cc[6]={V(.16f,.065f,.025f),V(.09f,.040f,.018f),V(.030f,.022f,.018f),V(.26f,.14f,.055f),V(.42f,.39f,.35f),V(.13f,.055f,.025f)};int k=h01(i,3,77)*5.99f;V mn=k==3?V(.40f,.30f,.17f):k==4?V(.40f,.38f,.35f):V(.025f,.018f,.014f);bool rd=(i==7);horse(c,V(x,y,gh(1,x,y)-.12f),1,TT*2.05f+h01(i,4,77),cc[k],mn,rd,.92f+.16f*h01(i,6,77));}}
}
void mkScenes(){
 auto add=[&](Scene s){SC.push_back(s);};
 {Scene s;s.name="s1";s.geo=0;s.dur=10;s.az=62;s.el=[](F u){return -8.f+6.2f*u;};s.cam=[](F u,Cam&c){c.look(V(47500+900*u,36200+900*u,4350-60*u),V(60130,49390,3820),44);};s.expo=2.6f;s.grade=V(1.10f,.84f,1.16f);s.snowl=2500;s.c.on=1;s.c.sea=1;s.c.zb=2550;s.c.zt=4000;s.c.cov=.66f;s.c.scale=5600;s.c.ext=.012f;s.c.wind=V(16,6,0);add(s);}
 {Scene s;s.name="s2";s.geo=0;s.dur=9;s.az=128;s.el=[](F u){return -.9f+3.6f*u;};s.cam=[](F u,Cam&c){c.look(V(56200+900*u,36000+1100*u,4050+60*u),V(60000,49390,3850),36);};s.expo=1.35f;s.grade=V(1.06f,.92f,1.08f);s.snowl=2450;s.c.on=1;s.c.sea=1;s.c.zb=2600;s.c.zt=3950;s.c.cov=.60f;s.c.scale=5000;s.c.ext=.011f;s.c.wind=V(12,5,0);add(s);}
 {Scene s;s.name="s3";s.geo=0;s.dur=8;s.az=165;s.el=[](F u){return 30.f;};s.cam=[](F u,Cam&c){c.look(V(34800+2600*u,35000+900*u,3000+60*u),V(43500+2500*u,39800+1200*u,2050+250*u),52);};s.expo=.50f;s.snowl=2650;s.c.on=1;s.c.zb=4500;s.c.zt=5600;s.c.cov=.42f;s.c.scale=5000;s.c.ext=.02f;s.c.wind=V(20,5,0);s.c.shadow=.5f;add(s);}
 {Scene s;s.name="s4";s.geo=0;s.dur=11;s.az=215;s.el=[](F u){return 27.f;};s.cam=[](F u,Cam&c){c.look(V(1700+2500*u,7400+4700*u,2060-70*u),V(6600+2600*u,17200+4000*u,1300+60*u),54);};s.expo=.56f;s.snowl=2550;s.trees=1;s.c.on=1;s.c.zb=3700;s.c.zt=4900;s.c.cov=.40f;s.c.scale=4600;s.c.ext=.02f;s.c.wind=V(20,5,0);s.c.shadow=.5f;add(s);}
 {Scene s;s.name="s5";s.geo=0;s.dur=7;s.az=112;s.el=[](F u){return 9.f;};s.cam=[](F u,Cam&c){c.look(V(49500+2600*u,42600+500*u,4080-60*u),V(78000,50500,3750),54);};s.expo=.50f;s.snowl=2600;s.c.on=1;s.c.sea=1;s.c.zb=2750;s.c.zt=4250;s.c.cov=.64f;s.c.scale=5200;s.c.ext=.012f;s.c.wind=V(30,4,0);add(s);}
 {Scene s;s.name="s6";s.geo=1;s.dur=11;s.az=265;s.el=[](F u){return 26.f;};s.cam=[](F u,Cam&c){c.look(V(5200+2600*u,3300+1900*u,1130-90*u),V(8900+2400*u,6700+2100*u,640),56);};s.expo=.60f;s.c.on=1;s.c.zb=2100;s.c.zt=3100;s.c.cov=.50f;s.c.scale=3600;s.c.ext=.03f;s.c.wind=V(45,14,0);s.c.shadow=.6f;add(s);}
 {Scene s;s.name="s7";s.geo=1;s.dur=8;s.az=250;s.el=[](F u){return 24.f;};s.cam=[](F u,Cam&c){F x=8240+3*u,y=5880+2*u;c.look(V(x,y,gh(1,x,y)+1.15f+.9f*u),V(x+30,y+26,gh(1,x,y)+3.6f+.4f*u),50);};s.expo=.55f;s.grass=1;s.yurts=1;s.c.on=1;s.c.zb=1900;s.c.zt=3100;s.c.cov=.52f;s.c.scale=3300;s.c.ext=.03f;s.c.wind=V(40,10,0);s.c.shadow=.5f;add(s);}
 {Scene s;s.name="s8";s.geo=1;s.dur=9;s.az=345;s.el=[](F u){return 4.0f-.8f*u;};s.cam=[](F u,Cam&c){F x=8250+88*u,y=5925;c.look(V(x,y,gh(1,x,y)+1.5f),V(x+6,y+50,gh(1,x+6,y+50)+3.6f),44);};s.expo=.72f;s.grade=V(1.08f,.93f,1.0f);s.grass=1;s.horses=1;s.mie=8e-6f;s.c.on=1;s.c.zb=2600;s.c.zt=3500;s.c.cov=.46f;s.c.scale=4200;s.c.ext=.018f;s.c.wind=V(30,5,0);add(s);}
 {Scene s;s.name="s9";s.geo=1;s.dur=12;s.az=300;s.el=[](F u){return -18.f;};s.cam=[](F u,Cam&c){F x=8262,y=5876;c.look(V(x-1.2f*u,y,gh(1,x,y)+1.3f),V(x-4,y-34,gh(1,x,y)+6.0f+2.2f*u),66);};s.expo=6.5f;s.grass=1;s.night=1;s.wspd=.35f;s.sat=1.1f;add(s);}
}
