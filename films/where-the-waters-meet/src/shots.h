void mkScenes(){auto add=[&](Scene s){SC.push_back(s);};auto C=[](F a){return [a](F){return a;};};auto E=[](F u){return u*u*(3-2*u);};
 {Scene s;s.name="s1";s.site=1;s.dur=10;s.az=C(108);s.el=[](F u){return 5.5f+1.5f*u;};s.cam=[](F u,Cam&c){c.look(V(-90-60*u,-250+150*u,13+7*u),V(-290,472,50-2*u),42);};s.expo=.86f;s.mie=9e-6f;s.cir=.7f;s.fog=2.4e-3f;s.fogz=1;s.fogh=7;s.wave=.012f;s.grade=V(1.04f,.97f,1.0f);add(s);}
 {Scene s;s.name="s2";s.site=1;s.dur=9;s.az=C(146);s.el=C(34);s.cam=[=](F u,Cam&c){F e=E(u);c.look(V(-268-18*e,196+22*e,9+34*e),V(-300,455,38+14*e),40);};s.expo=.56f;s.cir=.5f;s.wave=.02f;add(s);}
 {Scene s;s.name="s3";s.site=1;s.dur=10;s.az=C(238);s.el=[](F u){return 5.2f-1.0f*u;};s.cam=[](F u,Cam&c){c.look(V(-66+30*u,-318-6*u,6.5f-1.5f*u),V(2+4*u,-458,6.5f),50);};s.expo=1.0f;s.mie=9e-6f;s.cir=.9f;s.wave=.020f;s.grade=V(1.05f,.97f,.97f);add(s);}
 {Scene s;s.name="s4";s.site=2;s.dur=9;s.az=C(152);s.el=C(36);s.cam=[=](F u,Cam&c){F e=E(u);c.look(V(-9+13*u,357+9*e,3.4f+3.0f*e),V(2.5f,457,17.2f+.8f*e),62);};s.expo=.56f;s.cir=.6f;add(s);}
 {Scene s;s.name="s5";s.site=2;s.dur=10;s.az=C(238);s.el=C(15);s.cam=[=](F u,Cam&c){F e=mix(u,E(u),.5f);c.look(V(70-40*e,-480+470*e,96-16*e),V(12,230+190*e,0+6*e),48);};s.expo=.74f;s.cir=.7f;s.mie=1.2e-5f;s.haze=2.6f;s.grade=V(1.03f,.99f,.97f);add(s);}
 {Scene s;s.name="s6";s.site=3;s.dur=9;s.az=C(138);s.el=C(30);s.cam=[=](F u,Cam&c){F e=E(u);c.look(ZL(-14+11*e,-72+76*e,16-13.2f*e),ZL(0,46,17.5f-12.6f*e),54);};s.expo=.58f;s.cir=.5f;add(s);}
 {Scene s;s.name="s7";s.site=3;s.dur=10;s.az=C(124);s.el=C(33);s.cam=[=](F u,Cam&c){F e=E(u);c.look(ZL(22-20*e,14+44*e,38-21*e),ZL(0,104+20*e,3+1*e),50);};s.expo=.58f;s.cir=.4f;add(s);}
 {Scene s;s.name="s8";s.site=4;s.dur=9;s.az=C(292);s.el=[](F u){return 2.6f-1.4f*u;};s.cam=[](F u,Cam&c){c.look(V(168-14*u,-290+18*u,-1+4*u),V(4,0,43),55);};s.expo=.95f;s.mie=9e-6f;s.cir=1.0f;s.wave=.030f;s.grade=V(1.05f,.96f,1.03f);add(s);}
 {Scene s;s.name="s9";s.site=4;s.dur=9;s.az=C(300);s.el=C(-9);s.night=true;s.cam=[](F u,Cam&c){c.look(V(196-22*u,-330+36*u,5+16*u),V(-4,0,41+3*u),54);};s.grade=V(.90f,.98f,1.10f);s.expo=2.6f;s.wave=.035f;s.sat=1.08f;add(s);}
}
