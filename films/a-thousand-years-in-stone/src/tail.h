int SPP=4;
void frame(const Cam&c,int fr){int n=WW*HH;F px=2*c.tf/WW;Cb.assign(n,V());static vector<V>AL,EE,NN_;static vector<F>Z;static vector<V>VB;VB.assign(n,V());AL.assign(n,V());EE.assign(n,V());NN_.assign(n,V());Z.assign(n,0);const F X=S->expo;static const F ox0[8]={.125f,.625f,.375f,.875f,.25f,.75f,.0625f,.5625f},oy0[8]={.375f,.125f,.875f,.625f,.75f,.25f,.5625f,.0625f};
 auto tm=[&](V a){a=a*X;F m=max(a.x,max(a.y,a.z));return a/(1+m);};auto it=[&](V a){F m=max(a.x,max(a.y,a.z));return a/(max(1e-3f,1-m)*X);};
#pragma omp parallel for schedule(dynamic,2)
 for(int y=0;y<HH;y++)for(int x=0;x<WW;x++){size_t i=(size_t)y*WW+x;RS=hs(i*7+fr*(uint32_t)1000003);V C,al,ee,nn,vv;F z=0;for(int k=0;k<SPP;k++){F jx=ox0[k&7],jy=oy0[k&7];if(k>7){jx=fmodf(k*.7548777f+.5f,1.f);jy=fmodf(k*.5698403f+.5f,1.f);}VOLL=!(k&1);Sh s=pixel(c,c.ray(x+jx,y+jy),px);s.c=V(min(max(s.c.x,0.f),60.f),min(max(s.c.y,0.f),60.f),min(max(s.c.z,0.f),60.f));C+=tm(s.c);al+=s.al;ee+=s.e;nn+=s.n;vv+=s.v*2;z+=1/max(s.t,.1f);}F q=1.f/SPP;Cb[i]=it(C*q);AL[i]=al*q;EE[i]=ee*q;VB[i]=vv*q;NN_[i]=nn*q;Z[i]=z*q;}
 vector<V>T(n);for(int ps=0;ps<S->passes;ps++){int st=1<<ps;
#pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<HH;y++)for(int x=0;x<WW;x++){size_t i=(size_t)y*WW+x;if(AL[i].x+AL[i].y+AL[i].z<=0){T[i]=EE[i];continue;}V s=EE[i]*1.f;F w=1;F zi=Z[i];V ni=NN_[i];for(int b=-1;b<=1;b++)for(int a=-1;a<=1;a++){if(!a&&!b)continue;int X_=x+a*st,Y=y+b*st;if(X_<0||Y<0||X_>=WW||Y>=HH)continue;size_t j=(size_t)Y*WW+X_;F dz=fabsf(Z[j]-zi)/zi*60/st;V dn=NN_[j]-ni;F g=(a&&b?.6f:.8f)*expf(-dz-dot(dn,dn)*6);if(AL[j].x+AL[j].y+AL[j].z<=0)continue;s+=EE[j]*g;w+=g;}T[i]=s/w;}
  EE.swap(T);}
#pragma omp parallel for
 for(int i=0;i<n;i++)Cb[i]+=AL[i]*EE[i];
 if(S->vol>0){for(int ps=0;ps<5;ps++){int st=1<<ps;
#pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<HH;y++)for(int x=0;x<WW;x++){size_t i=(size_t)y*WW+x;V s=VB[i];F w=1,zi=Z[i];for(int b=-1;b<=1;b++)for(int a=-1;a<=1;a++){if(!a&&!b)continue;int X_=x+a*st,Y=y+b*st;if(X_<0||Y<0||X_>=WW||Y>=HH)continue;size_t j=(size_t)Y*WW+X_;F dz=fabsf(Z[j]-zi)/max(max(Z[j],zi),1e-4f);F g=(a&&b?.6f:.8f)*expf(-dz*6);s+=VB[j]*g;w+=g;}T[i]=s/w;}
  VB.swap(T);}
#pragma omp parallel for
  for(int i=0;i<n;i++)Cb[i]+=VB[i];}}
#include "post.h"
int main(int ac,char**av){string nm=av[1];F q0=0,q1=1;string out=av[2];if(ac>3)q0=atof(av[3]);if(ac>4)q1=atof(av[4]);if(ac>5){WW=atoi(av[5]);HH=WW*804/1920/4*4;}if(getenv("SPP"))SPP=atoi(getenv("SPP"));initNoise();mkScenes();S=0;for(auto&s:SC)if(s.name==nm)S=&s;if(!S)return 1;SITE=S->site;double B0=omp_get_wtime();build(SITE,nm);if(S->flood.x>0)buildLG();if(S->spp&&!getenv("SPP1")&&SPP>=8)SPP=S->spp;fprintf(stderr,"build %.1fs\n",omp_get_wtime()-B0);A.mie=S->mie;A.initT();int N=S->dur*24+.5f;bool still=ac>4&&q0==q1;int f0=still?q0*(N-1):0,f1=still?f0+1:N;if(ac>7){f0=atoi(av[6]);f1=min(N,atoi(av[7]));}
 string sz=to_string(WW)+"x"+to_string(HH);FILE*fp;if(still)fp=popen(("ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s "+sz+" -i - "+out).c_str(),"w");else fp=popen(("ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -r 24 -s "+sz+" -i - -c:v libx264 -threads 2 -preset veryfast -crf 11 -pix_fmt yuv444p "+out).c_str(),"w");
 vector<uint8_t>o((size_t)WW*HH*3);double T0=omp_get_wtime();for(int f=f0;f<f1;f++){TT=f/24.f;F u=f/(F)(N-1);sel=S->el(u)*PI/180;F az=S->az(u)*PI/180;sdir=V(sinf(az)*cosf(sel),cosf(az)*cosf(sel),sinf(sel));Cam c;S->cam(u,c);A.build(sdir,max(c.p.z,1.f));Ldir=sdir;Lcol=A.sunc;Lel=sel;if(S->moon>0){F a=S->maz*PI/180,e=S->mel*PI/180;Ldir=V(sinf(a)*cosf(e),cosf(a)*cosf(e),sinf(e));Lcol=V(.80f,.90f,1.f)*S->moon;Lel=e;}animate();frame(c,f);post(o,f,1);fwrite(o.data(),1,o.size(),fp);if((f-f0)%24==0)fprintf(stderr,"%s %d/%d %.2fs/f\n",nm.c_str(),f,N,(omp_get_wtime()-T0)/(f-f0+1));}pclose(fp);_Exit(0);}
