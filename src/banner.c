#include "scene.h"
#define OW 1600
#define OH 480
#define NF 120
static float st[OH][OW][3],bgm[OH][OW][3],nz[OH][OW][3]; typedef struct{float x,y,m,ph;V c;int k;}S; static S tws[400]; static int nt;
static float R01(){return rand()/(float)RAND_MAX;}
static void star(float b[OH][OW][3],float X,float Y,float m,V c){float s=.60+.14*cl(m);int R=m>1?34:6;for(int y=-R;y<=R;y++)for(int x=-R;x<=R;x++){int px=X+x,py=Y+y;if(px<0||py<0||px>=OW||py>=OH)continue;float dx=px-X,dy=py-Y,r2=dx*dx+dy*dy;float g=m*expf(-r2/(2*s*s));if(m>.5)g+=m*.010/(1+r2*.4)*expf(-r2/130);if(m>1.6)g+=m*.03*(expf(-fabsf(dx)/5-dy*dy*2)+expf(-fabsf(dy)/5-dx*dx*2));b[py][px][0]+=g*c.x;b[py][px][1]+=g*c.y;b[py][px][2]+=g*c.z;}}
static V smp(int x,int y,int q,V bg){V s=v(0,0,0);for(int j=0;j<q;j++)for(int k=0;k<q;k++)s=add(s,shade((x+(k+.5f)/q)*1.5f,(y+(j+.5f)/q)*1.5f,bg));return mul(s,1.f/(q*q));}
static unsigned char out[OH][OW][3]; static float fr[OH][OW][3];
int main(){float a=.34,i=.235;N=v(sinf(a)*cosf(i),cosf(a)*cosf(i),sinf(i));U=nrm(crs(N,v(0,0,1)));Wv=crs(U,N);Ls=nrm(v(-.70,.50,.52));srand(11);
for(int y=0;y<OH;y++)for(int x=0;x<OW;x++){V c=sky(x*1.5f,y*1.5f);bgm[y][x][0]=c.x;bgm[y][x][1]=c.y;bgm[y][x][2]=c.z;for(int k=0;k<3;k++)nz[y][x][k]=(R01()-.5f)*1.6f;}
for(int k=0;k<4200;k++){float X=R01()*OW,Y=R01()*OH,u=R01(),w=Y/480,uu=X/480;float b=expf(-powf((w-.78+.2*(uu-1.2))/.36,2));float keep=R01();float m=.016*powf(u+.0006,-.82);if(m>4.5)m=4.5;float T=R01();V c=T<.25?v(1,.80,.60):T<.6?v(1,.96,.90):v(.72,.84,1);if(keep>.28+.72*b)continue;
int clear=!(X>860&&X<1530&&Y>80&&Y<410);int txt=(X>75&&X<680&&Y>165&&Y<320); if(m>.16&&clear&&!txt&&nt<70){tws[nt++]=(S){X,Y,m,R01()*6.283f,c,1+(int)(R01()*3)};}else star(bgm,X,Y,m,c);}
fprintf(stderr,"twinkle %d\n",nt);
A1=A2=0;WT=0;for(int y=0;y<OH;y++)for(int x=0;x<OW;x++){V bg=v(bgm[y][x][0],bgm[y][x][1],bgm[y][x][2]);V s=x<790?bg:smp(x,y,3,bg);st[y][x][0]=s.x;st[y][x][1]=s.y;st[y][x][2]=s.z;}
int x0=1030,x1=1355,y0=88,y1=408;
for(int f=0;f<NF;f++){float t=f/(float)NF;float t2=fmodf(t+.5f,1);float D=.62;A1=(t-.5f)*D;A2=(t2-.5f)*D; WT=.5f+.5f*cosf(6.2831853f*t);
memcpy(fr,st,sizeof st);
for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){V s=smp(x,y,2,v(bgm[y][x][0],bgm[y][x][1],bgm[y][x][2]));fr[y][x][0]=s.x;fr[y][x][1]=s.y;fr[y][x][2]=s.z;}
for(int k=0;k<nt;k++){S*q=&tws[k];float b=.58f+.42f*sinf(6.2831853f*q->k*t+q->ph);star(fr,q->x,q->y,q->m*b*1.25f,q->c);}
float a0=.60,a1=.70; if(t>a0&&t<a1+.03){float p=(t-a0)/(a1-a0);float hx=330+p*440,hy=34+p*112,L=170*ss(0,.35,p);float ux=.969,uy=.2467;float in=ss(0,.2,p)*(1-ss(.75,1.25,p))*1.5;for(int y=0;y<200;y++)for(int x=100;x<860;x++){float dx=x-hx,dy=y-hy;float s=-(dx*ux+dy*uy),d=dx*uy-dy*ux;float g=0;if(s>=0&&s<L)g=powf(1-s/L,2.2)*expf(-d*d/(.9f));else if(s<0)g=expf(-(dx*dx+dy*dy)/1.2);g*=in;fr[y][x][0]+=g*.85;fr[y][x][1]+=g*.95;fr[y][x][2]+=g;}}
for(int y=0;y<OH;y++)for(int x=0;x<OW;x++)for(int c=0;c<3;c++){float e=fr[y][x][c]*1.25;e=(e*(2.51f*e+.03f))/(e*(2.43f*e+.59f)+.14f);e=powf(cl(e),1/2.2f)*255+nz[y][x][c]+.5f;out[y][x][c]=e<0?0:e>255?255:(int)e;}
fwrite(out,1,sizeof out,stdout);}
}
