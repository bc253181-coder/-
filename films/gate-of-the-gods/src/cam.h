struct Cam{V p,f,r,u;F tf;void look(V a,V b,F fov,F roll=0){p=a;f=norm(b-a);r=norm(cross(f,V(0,0,1)));u=cross(r,f);V R=r*cosf(roll)+u*sinf(roll);u=u*cosf(roll)-r*sinf(roll);r=R;tf=tanf(fov*PI/360);}
 V ray(F x,F y)const{F a=(2*x/WW-1)*tf,b=(1-2*y/HH)*tf*HH/WW;return norm(f+r*a+u*b);}
 bool proj(V q,F&x,F&y,F&z)const{V d=q-p;z=dot(d,f);if(z<.05f)return false;x=(dot(d,r)/z/tf+1)*.5f*WW;y=(1-dot(d,u)/z/tf*WW/HH)*.5f*HH;return true;}
 F ppm()const{return WW*.5f/tf;}};
