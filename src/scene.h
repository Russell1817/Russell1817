#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define W 2400
#define H 720
typedef struct{float x,y,z;}V;
static V v(float x,float y,float z){V a={x,y,z};return a;}
static V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);} static V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);}
static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} static V nrm(V a){return mul(a,1/sqrtf(dot(a,a)));}
static V crs(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static float cl(float x){return x<0?0:x>1?1:x;} static float ss(float a,float b,float x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
static V mix(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}
static float hs(int x,int y,int z){unsigned h=x*374761393u+y*668265263u+z*2147483647u*3u+z*1274126177u;h=(h^(h>>13))*1274126177u;h^=h>>16;return (h&0xffffff)/16777215.f;}
static float ns(V p){int X=floorf(p.x),Y=floorf(p.y),Z=floorf(p.z);float f=p.x-X,g=p.y-Y,h=p.z-Z;f=f*f*f*(f*(f*6-15)+10);g=g*g*g*(g*(g*6-15)+10);h=h*h*h*(h*(h*6-15)+10);
#define L(a,b,t) ((a)+((b)-(a))*(t))
return L(L(L(hs(X,Y,Z),hs(X+1,Y,Z),f),L(hs(X,Y+1,Z),hs(X+1,Y+1,Z),f),g),L(L(hs(X,Y,Z+1),hs(X+1,Y,Z+1),f),L(hs(X,Y+1,Z+1),hs(X+1,Y+1,Z+1),f),g),h);}
static float fbm(V p,int o){float s=0,a=.5;for(int i=0;i<o;i++){s+=a*ns(p);p=add(mul(p,2.03),v(17.1,9.2,5.3));a*=.5;}return s;}
static V N,U,Wv,Ls;
static float ringd(float r,V*c){ if(r<1.24||r>2.2)return 0;
float n=.55*ns(v(r*26,3,1))+.3*ns(v(r*75,8,2))+.25*ns(v(r*190,4,7));
float d=ss(1.24,1.5,r)*.55+ss(1.5,1.56,r)*.42; d*=.45+.75*n; d*=1-.93*ss(1.925,1.94,r)*(1-ss(1.985,2.0,r)); if(r>1.99)d*=.72; d*=1-ss(2.17,2.2,r); d*=1-.7*expf(-powf((r-2.105)/.006,2));
*c=mix(v(.50,.43,.36),v(.93,.85,.72),cl(.25+n*.8)); return cl(d);}
static V sky(float x,float y){ float u=x/720,w=y/720;
V q=v(u*1.5,w*1.5,3.7); V wp=v(fbm(add(q,v(5,1,0)),5),fbm(add(q,v(1,7,0)),5),0); V p=add(q,mul(wp,1.5));
float f=fbm(p,8), g=fbm(add(mul(p,1.7),v(9,3,2)),8), dk=fbm(add(mul(p,2.6),v(3,8,6)),8);
float b=expf(-powf((w-.78+.2*(u-1.2))/.36,2)); float den=ss(.42,.78,f)*b; float dust=ss(.46,.66,dk)*.85;
V c=v(.0016,.0026,.0055); c=add(c,mul(v(.030,.052,.075),den)); c=add(c,mul(v(.085,.045,.040),den*ss(.48,.72,g))); c=add(c,mul(v(.012,.040,.040),b*ss(.4,.8,g)*.6));
return mul(c,1-dust*b);}
static float A1,RT,MA; static V MC; /* moon centre in planet radii */
#define MR .105f
static V moon(float x,float y,V bg){float mx=(x-MC.x)/MR,my=(y-MC.y)/MR,m2=mx*mx+my*my;if(m2>1.12f)return bg;float m=sqrtf(m2),z=sqrtf(cl(1-m2));V n=v(mx,my,z);V t=v(n.x*cosf(MA)+n.z*sinf(MA),n.y,-n.x*sinf(MA)+n.z*cosf(MA));float k=fbm(add(mul(t,2.6),v(4,4,9)),6),k2=fbm(add(mul(t,9),v(1,2,3)),5);V nb=nrm(add(n,mul(v(k2-.5,k-.5,0),.5)));float li=ss(-.04,.3,dot(nb,Ls));float pl=dot(MC,Ls);V o=add(MC,mul(Ls,-pl));if(pl<0)li*=ss(.92,1.12,sqrtf(dot(o,o)));V c=mul(v(.60,.59,.57),(.35+.9*ss(.3,.65,k))*li*.8+.0025);return mix(bg,c,ss(1.035,.965,m));}
static float msh(V p){V q=add(MC,mul(p,-1));float t=dot(q,Ls);if(t<0)return 1;V o=add(q,mul(Ls,-t));return .12f+.88f*ss(MR*.8f,MR*1.25f,sqrtf(dot(o,o)));}
static V rot(V p,float a){float f=3*(atan2f(p.z,p.x)+a),r=sqrtf(p.x*p.x+p.z*p.z)*.62f;return v(r*cosf(f),p.y,r*sinf(f));}
static V alb(V p){V tw=v(p.x*2.4,p.y*5,p.z*2.4); float w1=fbm(tw,6)-.5, w2=fbm(add(mul(v(p.x*5,p.y*13,p.z*5),1),v(w1*3,w1*2,0)),6)-.5; float la=p.y+.055*w1+.028*w2;
float b1=ns(v(la*7+20,1,1)),b2=ns(v(la*17+50,2,5)),b3=ns(v(la*44+9,6,3)); float st=fbm(v(p.x*4+w2*2,la*60,p.z*4),5);
float t=cl(.5*b1+.28*b2+.14*b3+.3*st-.12);
V c=mix(v(.020,.115,.085),v(.085,.33,.215),ss(.15,.5,t)); c=mix(c,v(.36,.62,.43),ss(.45,.72,t)); c=mix(c,v(.78,.86,.68),ss(.7,.95,t)); c=mix(c,v(.05,.17,.16),ss(.62,.98,fabsf(p.y))*.75);
return c;}
static V shade(float px,float py,V bg){ const float R=232,cx=1790,cy=372; float x=(px-cx)/R,y=-(py-cy)/R; float d2=x*x+y*y,d=sqrtf(d2); if(MC.z<=0)bg=moon(x,y,bg); V col=bg; float zs=-9;
float dd=d>1e-4?d:1e-4; V dir=v(x/dd,y/dd,0); float lit=cl(dot(dir,Ls)*1.05+.22); float h=d>1?d-1:0; V air=add(bg,mul(v(.17,.46,.42),lit*(.50*expf(-h/.009)+.09*expf(-h/.035)+.018*expf(-h/.16)))); if(d>1) col=air;
else { float z=sqrtf(1-d2); zs=z; V n=v(x,y,z); V p=v(dot(n,U),dot(n,N),dot(n,Wv));
V c=alb(rot(p,A1));
float ndl=dot(n,Ls); float li=ss(-.10,.22,ndl)*powf(cl(ndl*.92+.08),.85); li*=(.35+.65*powf(z,.45))*msh(n);
float den=dot(Ls,N); float tt=-dot(n,N)/den; if(tt>0){V q=add(n,mul(Ls,tt));V rc;float a=ringd(sqrtf(dot(q,q)),&rc);li*=1-.82*a;}
col=mul(c,li*1.12+.0012); float fr=powf(1-z,3.2); col=add(col,mul(v(.16,.44,.40),fr*cl(ndl*1.1+.2)*.5)); 
float e=ss(1,.993,d); col=mix(air,col,e);} 
float zr=-(N.x*x+N.y*y)/N.z; V P=v(x,y,zr); float r=sqrtf(dot(P,P)); V rc; float a=ringd(r,&rc); if(a>0&&zr>zs){ float pl=dot(P,Ls); V o=add(P,mul(Ls,-pl)); float sh=1; if(pl<0)sh=ss(.965,1.03,sqrtf(dot(o,o)));sh*=msh(P); V U2=U,W2=Wv;float th=atan2f(dot(P,W2),dot(P,U2)),f5=5*th-RT;float cl5=ns(v(r*34,1.5f*cosf(f5)+9,1.5f*sinf(f5)+9))*.6f+ns(v(r*90,3*cosf(f5)+20,3*sinf(f5)+3))*.4f;V c=mul(rc,(.62*sh+.010)*(.75+.25*a)*(.78f+.44f*cl5)); col=mix(col,c,a*.95);} 
if(MC.z>0)col=moon(x,y,col);
return col;}
