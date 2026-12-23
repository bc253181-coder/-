void blur(vector<V>&a,int w,int h,int r){vector<V>b(a.size());vector<F>k(2*r+1);F s=0;for(int i=-r;i<=r;i++)s+=k[i+r]=expf(-i*i*4.5f/(r*r)*.5f*1.0f);for(F&x:k)x/=s;
#pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){V c;for(int i=-r;i<=r;i++)c+=a[y*w+min(max(x+i,0),w-1)]*k[i+r];b[y*w+x]=c;}
#pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){V c;for(int i=-r;i<=r;i++)c+=b[min(max(y+i,0),h-1)*w+x]*k[i+r];a[y*w+x]=c;}}
F tone(F x){x=max(x,0.f);return cl((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));}
void post(vector<uint8_t>&out,int fr,F fade){int w=WW/4,h=HH/4;vector<V>B(w*h);
#pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){V c;for(int j=0;j<4;j++)for(int i=0;i<4;i++){V q=Cb[(size_t)(y*4+j)*WW+x*4+i]*S->expo;c+=V(min(q.x,12.f),min(q.y,12.f),min(q.z,12.f));}B[y*w+x]=c/16;}
 vector<V>B2=B;blur(B,w,h,5);blur(B2,w,h,36);
#pragma omp parallel for
 for(int y=0;y<HH;y++)for(int x=0;x<WW;x++){F u=cl((x+.5f)/4-.5f,0,w-1.01f),v=cl((y+.5f)/4-.5f,0,h-1.01f);int i=u,j=v;F a=u-i,b=v-j;auto sp=[&](vector<V>&q){V*p=&q[j*w+i];return mix(mix(p[0],p[1],a),mix(p[w],p[w+1],a),b);};V c=Cb[(size_t)y*WW+x]*S->expo;c=c*.88f+sp(B)*.06f+sp(B2)*.06f;c=c*S->grade;F X=(x-WW*.5f)/(WW*.5f),Y=(y-HH*.5f)/(WW*.5f);c=c*(1-.30f*(X*X+Y*Y));c=V(tone(powf(max(c.x,0.f)*1.02f,1.12f)*.6f),tone(powf(max(c.y,0.f),1.12f)*.6f),tone(powf(max(c.z,0.f)*.99f,1.12f)*.6f));F l=dot(c,V(.25f,.62f,.13f));c=mix(V(l),c,S->sat);
  c=c+V(-.004f,0,.007f)*(1-ss(0,.35f,l));F g=(h01(x,y,fr)+h01(x,y,fr+7777)-1)*.022f*(1-.5f*l);uint8_t*o=&out[((size_t)y*WW+x)*3];F q[3]={c.x,c.y,c.z};for(int k=0;k<3;k++)o[k]=cl(powf(cl(q[k]),1/2.2f)*fade+g*fade)*255+.5f;}}
