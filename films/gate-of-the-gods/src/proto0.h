// 地形/数据读取, 纹理, SDF 雕像原型, 实例
extern vector<uint8_t>CLS;
struct Tree{F x,y,z,t,s,r;};vector<Tree>TR;struct Bld{F x,y,h,ar;vector<V>P;};vector<Bld>BD;
const int RN=2000;vector<F>HG;vector<V>FARP;int FW=0,FH=0;vector<V>FARC;F WL=-99;
template<class T>void rdf(string n,vector<T>&a,size_t c){a.resize(c);FILE*f=fopen(("geo/"+n).c_str(),"rb");if(!f||fread(a.data(),sizeof(T),c,f)!=c){fprintf(stderr,"read %s\n",n.c_str());exit(1);}fclose(f);}
F gz(F x,F y){F u=cl(x/2+RN/2-.5f,0,RN-1.01f),v=cl(RN/2-y/2-.5f,0,RN-1.01f);int i=u,j=v;F a=u-i,b=v-j;const F*p=&HG[(size_t)j*RN+i];return mix(mix(p[0],p[1],a),mix(p[RN],p[RN+1],a),b);}
void loadT(string k){FILE*q=fopen(("geo/"+k+".tree").c_str(),"rb");Tree t;while(fread(&t,sizeof t,1,q)==1)TR.push_back(t);fclose(q);}
void loadB(string k){FILE*f=fopen(("geo/"+k+".bld").c_str(),"r");char nm[40];Bld b;int n;F a,c,d;while(fscanf(f,"%39s %f %f %f %f %f %f %f %d",nm,&b.x,&b.y,&a,&c,&d,&b.h,&b.ar,&n)==9){b.P.clear();for(int i=0;i<n;i++){F x,y;if(fscanf(f,"%f %f",&x,&y)!=2)break;b.P.push_back(V(x,y,0));}BD.push_back(b);}fclose(f);}
struct PLt{V p,c;};vector<PLt>PLS;void lamp(V p,V c){PLS.push_back({p,c});}
//---- 彩色釉砖纹理
struct Tex3{int w,h;struct L{int w,h;vector<V>d;};vector<L>m;V g(F u,F v,F fp)const{F l=cl(log2f(max(fp*w,1.f)),0,m.size()-1.01f);int I=l;F a=l-I;auto s=[&](const L&q){F x=(u-floorf(u))*q.w-.5f,y=(1-(v-floorf(v)))*q.h-.5f;int i=floorf(x),j=floorf(y);F fx=x-i,fy=y-j;int i0=i&(q.w-1),i1=(i+1)&(q.w-1),j0=j&(q.h-1),j1=(j+1)&(q.h-1);const V*p=q.d.data();return mix(mix(p[j0*q.w+i0],p[j0*q.w+i1],fx),mix(p[j1*q.w+i0],p[j1*q.w+i1],fx),fy);};return mix(s(m[I]),s(m[I+1]),a);}};
Tex3 CX[3];
void loadTex(){int W_[3]={512,1024,512},H_[3]={512,2048,512};for(int i=0;i<3;i++){vector<uint8_t>r;rdf("c"+to_string(i)+".raw",r,(size_t)W_[i]*H_[i]*3);Tex3&T=CX[i];T.w=W_[i];T.h=H_[i];Tex3::L a{T.w,T.h,vector<V>((size_t)T.w*T.h)};for(size_t q=0;q<a.d.size();q++){V c(r[q*3]/255.f,r[q*3+1]/255.f,r[q*3+2]/255.f);a.d[q]=c*c;}T.m.push_back(a);while(T.m.back().w>1&&T.m.back().h>1){auto&p=T.m.back();Tex3::L n{p.w/2,p.h/2,vector<V>((size_t)(p.w/2)*(p.h/2))};for(int y=0;y<n.h;y++)for(int x=0;x<n.w;x++)n.d[y*n.w+x]=(p.d[2*y*p.w+2*x]+p.d[2*y*p.w+2*x+1]+p.d[(2*y+1)*p.w+2*x]+p.d[(2*y+1)*p.w+2*x+1])*.25f;T.m.push_back(n);}}}
//---- SDF -> 网格 (marching tetrahedra)
typedef function<F(V)>SD;
static inline F smin(F a,F b,F k){F h=max(k-fabsf(a-b),0.f)/k;return min(a,b)-h*h*k*.25f;}
static inline F cap(V p,V a,V b,F r0,F r1){V pa=p-a,ba=b-a;F h=cl(dot(pa,ba)/dot(ba,ba));return len(pa-ba*h)-mix(r0,r1,h);}
static inline F ell(V p,V c,V r){V q=p-c;q=V(q.x/r.x,q.y/r.y,q.z/r.z);F k=len(q);V g(q.x/r.x,q.y/r.y,q.z/r.z);return k*(k-1)/max(len(g),1e-5f);}
void polygonize(Mesh&m,SD f,V lo,V hi,F h,int k){int nx=ceilf((hi.x-lo.x)/h),ny=ceilf((hi.y-lo.y)/h),nz=ceilf((hi.z-lo.z)/h);vector<F>g((size_t)(nx+1)*(ny+1)*(nz+1));auto I=[&](int i,int j,int l){return ((size_t)l*(ny+1)+j)*(nx+1)+i;};auto P=[&](int i,int j,int l){return lo+V(i*h,j*h,l*h);};
#pragma omp parallel for
 for(int l=0;l<=nz;l++)for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)g[I(i,j,l)]=f(P(i,j,l));
 static const int T[6][4]={{0,5,1,6},{0,1,2,6},{0,2,3,6},{0,3,7,6},{0,7,4,6},{0,4,5,6}};static const int C[8][3]={{0,0,0},{1,0,0},{1,1,0},{0,1,0},{0,0,1},{1,0,1},{1,1,1},{0,1,1}};
 auto nn=[&](V p){F e=h*.5f;return norm(V(f(p+V(e,0,0))-f(p-V(e,0,0)),f(p+V(0,e,0))-f(p-V(0,e,0)),f(p+V(0,0,e))-f(p-V(0,0,e)))+V(1e-9f,0,0));};
 auto tri=[&](V a,V b,V c){V na=nn(a),nb=nn(b),nc=nn(c);uint32_t x=m.vt(a,na,a.x+a.y,a.z),y=m.vt(b,nb,b.x+b.y,b.z),z=m.vt(c,nc,c.x+c.y,c.z);if(dot(cross(b-a,c-a),na)<0)swap(y,z);m.tri(x,y,z,k);};
 for(int l=0;l<nz;l++)for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){F v[8];V p[8];bool a=false,b=false;for(int c=0;c<8;c++){v[c]=g[I(i+C[c][0],j+C[c][1],l+C[c][2])];p[c]=P(i+C[c][0],j+C[c][1],l+C[c][2]);(v[c]<0?a:b)=true;}if(!a||!b)continue;
  for(auto&t:T){int in[4],ou[4],ni=0,no=0;for(int q=0;q<4;q++)if(v[t[q]]<0)in[ni++]=t[q];else ou[no++]=t[q];auto e=[&](int A_,int B_){F s=v[A_]/(v[A_]-v[B_]);return p[A_]+(p[B_]-p[A_])*s;};if(ni==1)tri(e(in[0],ou[0]),e(in[0],ou[1]),e(in[0],ou[2]));else if(ni==3)tri(e(ou[0],in[0]),e(ou[0],in[1]),e(ou[0],in[2]));else if(ni==2){V A_=e(in[0],ou[0]),B_=e(in[0],ou[1]),C_=e(in[1],ou[1]),D_=e(in[1],ou[0]);tri(A_,B_,C_);tri(A_,C_,D_);}}}}
