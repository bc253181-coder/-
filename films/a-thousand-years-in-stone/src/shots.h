V TJL(F x,F y,F z){return TJ(x,y,z);}V TNL(F x,F y,F z){return TN(x,y,z);}
void walkers(const Fr&f,F x0,F x1,F y0,F y1,F z,int n,int seed,F dir){for(int i=0;i<n;i++){F x=mix(x0,x1,h01(i,1,seed)),y=mix(y0,y1,h01(i,2,seed)),a=dir+(h01(i,3,seed)<.5f?PI:0)+.3f*(h01(i,4,seed)-.5f);Fr g=f.at(x,y,z,a);V d=g(0,-1,0)-g(0,0,0);IN.push_back({h01(i,6,seed)<.55f?P_SARI:P_MAN,g.o,atan2f(g.s,g.c),.95f+.1f*h01(i,7,seed),1,1,d*(.8f+.4f*h01(i,5,seed)),h01(i,8,seed)});}}
void ride(const Fr&f,F x,F y,F z,F sp){Fr g=f.at(x,y,z,sp>0?PI/2:-PI/2);V d=g(0,-1,0)-g(0,0,0);IN.push_back({P_RICK,g.o,atan2f(g.s,g.c),1.f,1,1,d*fabsf(sp),h01(x*9,y)});}
void dress(const string&n){
 if(n=="s1"){V d=TJ(-1,.12f,0)-TJ(0,0,0);IN.push_back({P_BOAT,TJ(58,168,-8.42f),atan2f(d.y,d.x),1.15f,1,3,d*.85f,0});Fr b(TJ(54.6f,168.4f,-8.15f),atan2f(d.y,d.x)+PI/2);IN.push_back({P_MAN,b.o,atan2f(b.s,b.c),1.02f,1,3,d*.85f,0});flock(TJ(95,120,46),V(-6.5f,-1.2f,.25f),26,9,46,1,1.25f);flock(TJ(20,185,1),V(-5.f,.6f,.1f),14,1.6f,12,2,1.1f);}
 if(n=="s2"){crowd(TN,50,88,-36,-12,.05f,34,3);crowd(TN,40,75,-24,24,.05f,24,4);flock(TN(30,-30,40),V(4,7,.4f),24,8,34,6,1.2f);}
 if(n=="s3"){crowd(TN,-60,110,-40,-17,.05f,60,3);crowd(TN,45,110,-30,34,.05f,50,4);flock(TN(-50,-70,34),V(6.5f,4.0f,1.2f),16,8,30,6,1.1f);}
 if(n=="s4"){for(int s:{-1,1}){walkers(TJ,s*3.7f,s*6.3f,-118,-60,.22f,30,7+s,0);walkers(TJ,s*13.2f,s*19,-128,-60,.16f,34,17+s,0);}crowd(TJ,-46,46,-46.5f,-31,7.0f,70,9,.35f);crowd(TJ,-60,60,-55,-51,1.2f,40,10);flock(TJ(-70,-60,38),V(6.8f,1.6f,.3f),20,7,40,6,1.2f);}
 if(n=="s5"){walkers(HW,-45,45,-4.6f,-1.2f,.06f,46,21,PI/2);walkers(HW,-45,45,-30,-27.6f,.06f,30,22,PI/2);crowd(HW,-40,40,-26,-6,.09f,10,23,.9f);for(int i=0;i<9;i++)ride(HW,-46+i*13+4*h01(i,1),-8.2f-4*h01(i,2),.09f,3.2f+1.2f*h01(i,3));for(int i=0;i<5;i++)ride(HW,38+i*13+4*h01(i,4),-20.f-2.5f*h01(i,5),.09f,-2.2f-.5f*h01(i,6));flock(HW(-26,-15,7),V(3.2f,1.2f,2.0f),9,4,70,24,1.15f);flock(HW(22,-8,24),V(-5.2f,1.5f,.2f),14,4,34,25,1.15f);}
 if(n=="s7"||n=="s8"){crowd(AK,-48,-39,-18,18,6.0f,26,31,.0f);crowd(AK,-28,8,-40,-34,6.0f,34,32,.0f);crowd(AK,22,37,-20,20,6.0f,30,33,.0f);walkers(AK,-96,40,-81,-74,.28f,50,34,PI/2);walkers(AK,-92,-85,-70,70,.28f,34,35,0);if(n=="s7")flock(AK(-60,-40,34),V(5.5f,3.4f,.4f),20,7,46,36,1.2f);}
 if(n=="s9"){flock(TJ(-150,120,16),V(5.5f,-3.0f,.3f),16,4,14,41,1.2f);V d=TJ(1,.1f,0)-TJ(0,0,0);IN.push_back({P_BOAT,TJ(-196,118,-8.42f),atan2f(d.y,d.x),1.15f,1,3,d*.5f,0});}
}
void mkScenes(){auto add=[&](Scene s){SC.push_back(s);};auto C=[](F a){return [a](F){return a;};};
auto E=[](F u){return u*u*(3-2*u);};auto L=[](F a,F b,F u){return a+(b-a)*u;};
 {Scene s;s.name="s1";s.site=1;s.dur=10;s.az=C(112);s.el=[](F u){return 3.4f+1.8f*u;};s.cam=[=](F u,Cam&c){c.look(TJL(172-44*u,196-6*u,-6.2f+3.4f*u),TJL(46-6*u,0,14+3.0f*u),64);};s.expo=1.12f;s.mie=1.1e-5f;s.cir=.9f;s.wave=.012f;s.vol=3.5e-3f;s.volz=-8.5f;s.volh=8;s.fog=9e-3f;s.fogz=-8.5f;s.fogh=2.6f;s.grade=V(1.04f,.96f,1.02f);add(s);}
 {Scene s;s.name="s2";s.site=4;s.dur=9;s.az=C(112);s.el=C(11);s.cam=[=](F u,Cam&c){F e=E(u);c.look(TNL(124-16*e,-27+4*e,1.9f+1.6f*e),TNL(-4,0,23-1*e),59+4*e);};s.expo=.82f;s.mie=1e-5f;s.cir=.8f;s.vol=1.2e-3f;s.volz=0;s.volh=16;s.grade=V(1.03f,.98f,.97f);add(s);}
 {Scene s;s.name="s3";s.site=4;s.dur=10;s.az=C(128);s.el=C(30);s.cam=[=](F u,Cam&c){F e=mix(u,E(u),.45f);F a=-1.95f+.62f*e,R=31+26*e;c.look(TNL(-28.5f+cosf(a)*R,sinf(a)*R,5.5f+59*e),TNL(-28.5f+3*e,-3*(1-e),11+44*e),64-6*e);};s.expo=.60f;s.cir=.7f;s.mie=1e-5f;s.haze=1.5f;add(s);}
 {Scene s;s.name="s4";s.site=1;s.dur=9;s.az=C(118);s.el=C(25);s.cam=[=](F u,Cam&c){F e=E(u);c.look(TJL(0,-190+24*e,1.7f+.6f*e),TJL(0,0,25.5f+4.5f*e),59);};s.expo=.50f;s.cir=1.0f;s.wave=.004f;add(s);}
 {Scene s;s.name="s5";s.site=3;s.dur=10;s.az=C(160);s.el=C(31);s.cam=[=](F u,Cam&c){F e=E(u);c.look(HW(-20+20*e,-28.0f-4.0f*e,2.0f+14.0f*e),HW(2-2*e,0,6.6f+11.2f*e),68+17*e);};s.expo=.68f;s.cir=.8f;add(s);}
 {Scene s;s.name="s6";s.site=3;s.dur=9;s.az=C(134);s.el=C(31);s.cam=[=](F u,Cam&c){F e=mix(u,E(u),.5f);c.look(HW(-14.6f+4.2f*e,2.9f-.5f*e,15.15f+.35f*e),HW(4+3*e,1.9f,15.55f),68);};s.expo=2.05f;s.glass=1;s.vol=.030f;s.volz=14;s.volh=100;s.passes=5;s.sat=1.0f;add(s);}
 {Scene s;s.name="s7";s.site=2;s.dur=10;s.az=C(238);s.el=C(13.5);s.cam=[=](F u,Cam&c){F e=E(u);c.look(AK(-79+2*e,-68+24*e,.8f+1.4f*e),AK(-5,0,14.5f+.5f*e),70);};s.expo=.84f;s.mie=1.1e-5f;s.cir=1.0f;s.wave=.006f;s.grade=V(1.02f,.97f,1.0f);add(s);}
 {Scene s;s.name="s8";s.site=2;s.dur=9;s.az=C(262);s.el=C(-6.2f);s.night=true;s.cam=[=](F u,Cam&c){F e=E(u);c.look(AK(34-26*e,-71.8f+1.2f*e,.6f+1.0f*e),AK(-5,-4,12.5f+1.5f*e),80+2*e);};s.expo=3.2f;s.flood=V(1.f,.66f,.38f)*.75f;s.fldh=26;s.star=.10f;s.wave=.009f;add(s);}
 {Scene s;s.name="s9";s.site=1;s.dur=9;s.az=C(262);s.el=C(-5.0f);s.night=true;s.cam=[=](F u,Cam&c){c.look(TJL(-262+16*u,152-10*u,-3.5f+2.5f*u),TJL(6,0,21+1.5f*u),44);};s.expo=4.0f;s.flood=V(1.f,.80f,.74f)*.9f;s.fldh=60;s.maz=107;s.mel=10.5f;s.moon=.75f;s.star=.16f;s.wave=.010f;s.mie=2.5e-6f;s.vol=4e-4f;s.volz=-8.5f;s.volh=7;add(s);}
 {Scene s;s.name="a1";s.site=1;s.az=C(150);s.el=C(38);s.cam=[=](F u,Cam&c){c.look(TJL(0,-215+40*u,3.6f),TJL(0,0,27),46);};s.expo=.56f;s.cir=.5f;s.wave=.01f;add(s);}
 {Scene s;s.name="a2";s.site=1;s.az=C(150);s.el=C(38);s.cam=[=](F u,Cam&c){c.look(TJL(-30,-105,14),TJL(0,-20,24),46);};s.expo=.56f;s.cir=.5f;s.wave=.01f;add(s);}
 {Scene s;s.name="a3";s.site=1;s.az=C(110);s.el=C(13.5);s.cam=[=](F u,Cam&c){c.look(TJL(120,260,0),TJL(-10,0,22),46);};s.expo=.8f;s.cir=.5f;s.wave=.02f;add(s);}
 {Scene s;s.name="b1";s.site=4;s.az=C(120);s.el=C(35);s.cam=[=](F u,Cam&c){c.look(TNL(-22,-44,1.7f),TNL(-28,0,31),82);};s.expo=.56f;s.cir=.5f;add(s);}
 {Scene s;s.name="b2";s.site=4;s.az=C(120);s.el=C(35);s.cam=[=](F u,Cam&c){c.look(TNL(110,-95,60),TNL(0,0,15),50);};s.expo=.56f;s.cir=.5f;add(s);}
 {Scene s;s.name="b3";s.site=4;s.az=C(120);s.el=C(35);s.cam=[=](F u,Cam&c){c.look(TNL(-50,-38,30),TNL(-28,-8,32),50);};s.expo=.56f;s.cir=.5f;add(s);}
 {Scene s;s.name="c1";s.site=2;s.az=C(150);s.el=C(35);s.cam=[=](F u,Cam&c){c.look(AK(-20,-110,14),AK(0,0,18),50);};s.expo=.56f;s.cir=.5f;s.wave=.012f;add(s);}
 {Scene s;s.name="c2";s.site=2;s.az=C(150);s.el=C(35);s.cam=[=](F u,Cam&c){c.look(AK(85,-60,18),AK(-4,0,18),46);};s.expo=.56f;s.cir=.5f;add(s);}
 {Scene s;s.name="c3";s.site=2;s.az=C(150);s.el=C(35);s.cam=[=](F u,Cam&c){c.look(AK(10,-62,4),AK(-6,-30,9),50);};s.expo=.56f;s.cir=.5f;add(s);}
 {Scene s;s.name="c4";s.site=2;s.az=C(290);s.el=C(-6);s.cam=[=](F u,Cam&c){c.look(AK(-76,-66,4),AK(-4,0,17),52);};s.expo=3.0f;s.flood=V(1.f,.62f,.30f)*2.2f;s.cir=.5f;s.night=true;s.wave=.012f;add(s);}
 {Scene s;s.name="d1";s.site=3;s.az=C(140);s.el=C(32);s.cam=[=](F u,Cam&c){c.look(HW(0,-30,9),HW(0,0,14),66);};s.expo=.56f;s.cir=.5f;add(s);}
 {Scene s;s.name="d2";s.site=3;s.az=C(140);s.el=C(32);s.cam=[=](F u,Cam&c){c.look(HW(-9,-9,15),HW(2,0,17),62);};s.expo=.56f;s.cir=.5f;add(s);}
 {Scene s;s.name="d3";s.site=3;s.az=C(132);s.el=C(30);s.cam=[=](F u,Cam&c){c.look(HW(-14,2.7f,15.6f),HW(6,1.7f,15.4f),66);};s.expo=1.6f;s.glass=1;s.vol=.02f;s.volz=14;s.volh=100;s.passes=5;add(s);}
 {Scene s;s.name="d4";s.site=3;s.az=C(140);s.el=C(32);s.cam=[=](F u,Cam&c){c.look(HW(40,-60,40),HW(0,0,10),52);};s.expo=.56f;s.cir=.5f;add(s);}
}
