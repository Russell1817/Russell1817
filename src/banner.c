#include "scene.h"
#define OW 1280
#define OH 384
#define NF 384
#define K 1.875f
#define TAU 6.2831853f
static float neb[OH+16][OW+16][3],bg[OH][OW][3],nz[OH][OW][3],fr[OH][OW][3];
typedef struct{float x,y,m,ph,d;V c;int k;}S; static S s[6000]; static int ns_;
static unsigned char out[OH][OW][3];
static float R01(){return rand()/(float)RAND_MAX;}
static void star(float X,float Y,float m,V c){float g0=.62f+.14f*cl(m);int R=m>1?30:4;int ix=floorf(X),iy=floorf(Y);
 for(int y=-R;y<=R+1;y++)for(int x=-R;x<=R+1;x++){int px=ix+x,py=iy+y;if(px<0||py<0||px>=OW||py>=OH)continue;float dx=px-X,dy=py-Y,r2=dx*dx+dy*dy;float g=m*expf(-r2/(2*g0*g0));if(m>.5)g+=m*.010f/(1+r2*.4f)*expf(-r2/100);if(m>1.6)g+=m*.028f*(expf(-fabsf(dx)/4.5f-dy*dy*2)+expf(-fabsf(dy)/4.5f-dx*dx*2));bg[py][px][0]+=g*c.x;bg[py][px][1]+=g*c.y;bg[py][px][2]+=g*c.z;}}
static void meteor(float t,float a,float b,float x0,float y0,float dx,float dy,float len,float w){ if(t<a||t>b)return; float p=(t-a)/(b-a),e=p*(1.35f-.35f*p),hx=x0+e*dx,hy=y0+e*dy,n=sqrtf(dx*dx+dy*dy),ux=dx/n,uy=dy/n,L=len*ss(0,.4,p),in=ss(0,.18,p)*(1-ss(.6,1,p))*w;
 for(int y=0;y<OH;y++)for(int x=0;x<OW;x++){float X=x-hx,Y=y-hy,q=-(X*ux+Y*uy),d=X*uy-Y*ux;if(d*d>25||q<-5||q>L)continue;float g=q>=0?powf(1-q/L,2.4f)*(expf(-d*d/.55f)+.10f*expf(-d*d/5)):expf(-(X*X+Y*Y)/.8f);g*=in;bg[y][x][0]+=g*.80f;bg[y][x][1]+=g*.94f;bg[y][x][2]+=g;}}
int main(){float a=.34,i=.235;N=v(sinf(a)*cosf(i),cosf(a)*cosf(i),sinf(i));U=nrm(crs(N,v(0,0,1)));Wv=crs(U,N);Ls=nrm(v(-.70,.50,.52));srand(11);
 for(int y=0;y<OH+16;y++)for(int x=0;x<OW+16;x++){V c=sky((x-8)*K,(y-8)*K);neb[y][x][0]=c.x;neb[y][x][1]=c.y;neb[y][x][2]=c.z;}
 for(int y=0;y<OH;y++)for(int x=0;x<OW;x++)for(int k=0;k<3;k++)nz[y][x][k]=(R01()-.5f)*1.5f;
 for(int k=0;k<4400;k++){float X=-12+R01()*(OW+24),Y=-12+R01()*(OH+24),u=R01(),w=Y/OH,uu=X/OH;float b=expf(-powf((w-.78f+.2f*(uu-1.2f))/.36f,2));float keep=R01(),m=.014f*powf(u+.0006f,-.82f);if(m>4)m=4;float T=R01();V c=T<.25?v(1,.80,.60):T<.6?v(1,.96,.90):v(.72,.84,1);float ph=R01()*TAU,d=R01();int kk=1+(int)(R01()*4);if(keep>.28f+.72f*b)continue;
  if(m>1&&X>50&&X<560&&Y>125&&Y<260)m=.3; s[ns_++]=(S){X,Y,m,ph,cl(.25f+.35f*d+.4f*cl(m)),c,kk};}
 for(int f=0;f<NF;f++){float t=f/(float)NF,w=TAU*t; float sx=cosf(w),sy=.45f*sinf(w);
  A1=-2.0943951f*t;RT=TAU*t; float o=w+2.5f; MC=add(mul(U,2.78f*cosf(o)),mul(Wv,2.78f*sinf(o))); MA=-w;
  float nx=8+1.6f*sx,ny=8+1.6f*sy;int ax=nx,ay=ny;float fx=nx-ax,fy=ny-ay;
  for(int y=0;y<OH;y++)for(int x=0;x<OW;x++)for(int c=0;c<3;c++)bg[y][x][c]=(neb[y+ay][x+ax][c]*(1-fx)+neb[y+ay][x+ax+1][c]*fx)*(1-fy)+(neb[y+ay+1][x+ax][c]*(1-fx)+neb[y+ay+1][x+ax+1][c]*fx)*fy;
  for(int k=0;k<ns_;k++){S*q=&s[k];float b=q->m>.12f?.72f+.28f*sinf(q->k*w+q->ph):1;star(q->x-6.5f*q->d*sx,q->y-6.5f*q->d*sy,q->m*b,q->c);}
  meteor(t,.18,.245,250,22,370,84,150,1.5); meteor(t,.66,.71,560,300,210,60,90,.7);
  memcpy(fr,bg,sizeof bg);
  for(int y=0;y<OH;y++)for(int x=600;x<OW;x++){V B=v(bg[y][x][0],bg[y][x][1],bg[y][x][2]);V c=v(0,0,0);for(int j=0;j<2;j++)for(int k=0;k<2;k++)c=add(c,shade((x+.25f+.5f*k)*K,(y+.25f+.5f*j)*K,B));c=mul(c,.25);fr[y][x][0]=c.x;fr[y][x][1]=c.y;fr[y][x][2]=c.z;}
  for(int y=0;y<OH;y++)for(int x=0;x<OW;x++)for(int c=0;c<3;c++){float e=fr[y][x][c]*1.25f;e=(e*(2.51f*e+.03f))/(e*(2.43f*e+.59f)+.14f);e=powf(cl(e),1/2.2f)*255+nz[y][x][c]+.5f;out[y][x][c]=e<0?0:e>255?255:(int)e;}
  fwrite(out,1,sizeof out,stdout);}
}
