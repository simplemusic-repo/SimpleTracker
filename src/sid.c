/* ---------- SID-Klangbaukasten: rechnet einen C64-Klang in ein normales Sample (nur Ganzzahlen, laeuft auf jedem 68020) ---------- */
#define SID_STEP 166                        /* 1/50 s bei 8287 Hz (C-2) */
#define SID_MAX  30000
static const u16 semi[14]={4096,4340,4598,4871,5161,5468,5793,6137,6502,6889,7298,7732,8192,8679};
static const u8 arpT[15][4]={{0},{0,4,7},{0,3,7},{0,12},{0,7,12},{0,4,7,12},{0,3,7,12},{0,5,7},{0,4,7,10},{0,3,7,10},{0,4,7,11},{0,3,6},{0,4,8},{0,3,8},{0,4,9}};
static const u8 arpN[15]={1,3,3,2,3,4,4,3,4,4,4,3,3,3,3};
/* Filterfrequenz: 0..100 % = 60 bis 3840 Hz, Ergebnis als Koeffizient mit 14 Nachkommastellen */
static int sidCut(int c8){int s,o,f;if(c8<0)c8=0;if(c8>25600)c8=25600;s=c8*72/100;o=(s>>8)/12;f=s&255;s=(s>>8)%12;
  s=semi[s]+((semi[s+1]-semi[s])*f>>8);s=(s*186>>12)<<o;return s>12400?12400:s;}
static int sidTri(u32 p){int t=p>>18;return t<8192?t-4096:12287-t;}
#define SIDN(old,new) if((old^new)>>26){lf=lf<<1|((lf>>22^lf>>17)&1);rnd=(int)(lf>>8&8191)-4096;}
/* n Werte einer Stimme, vierfach abgetastet; mix = zur vorhandenen Stimme mischen */
static void sidOsc(s16*o,int n,int wv,u32*pp,u32 a,int pw,int mix,u32*plf,int*pr){u32 p=*pp;int dc=pw-4096;
#define LP(e) if(mix)do{int v;p+=a;v=e;*o=(*o+v)>>1;o++;}while(--n);else do{p+=a;*o++=e;}while(--n);break
  switch(wv){case 0:LP(sidTri(p));case 1:LP((int)(p>>19)-4096);case 2:{int hi=4095-dc,lo=-4096-dc;LP((int)(p>>19)<pw?hi:lo);}
   case 4:LP((int)(p>>19)<pw?sidTri(p)+2048:-2048);case 5:LP((int)(p>>19)<pw?(int)(p>>19)-2048:-2048);
   default:{u32 lf=*plf;int rnd=*pr;do{u32 q=p;p+=a;SIDN(q,p)*o++=rnd;}while(--n);*plf=lf;*pr=rnd;}}
  *pp=p;}
/* Ringmodulation und Sync */
static void sidRing(s16*o,int n,int wv,u32*p1,u32*p2,u32 a,u32 b,int pw,int sy,u32*plf,int*pr){u32 p=*p1,q=*p2,lf=*plf;int dc=pw-4096,rnd=*pr,v;
  do{u32 old=p;p+=a;q+=b;if(sy&&q<b)p=0;
    switch(wv){case 0:v=sidTri(sy?p:p^(q&0x80000000u));break;case 1:v=(int)(p>>19)-4096;break;case 2:v=((int)(p>>19)<pw?4095:-4096)-dc;break;
     case 4:v=(int)(p>>19)<pw?sidTri(p)+2048:-2048;break;case 5:v=(int)(p>>19)<pw?(int)(p>>19)-2048:-2048;break;default:SIDN(old,p)v=rnd;}
    if(!sy&&wv&&(s32)q<0)v=-v;*o++=v;}while(--n);
  *p1=p;*p2=q;*plf=lf;*pr=rnd;}
/* Filter mit 16-Bit-Zustaenden, damit der 68020 die schnelle Multiplikation nimmt */
static void sidFlt(s16*o,int n,int f_,int q_,int ty,int*pl,int*pb){s16 f=f_,q=q_>>1,l=*pl,b=*pb;
  do{int x,h;x=l+(f*b>>14);if(x>32767)x=32767;if(x<-32768)x=-32768;l=x;h=*o-x-(q*b>>13);if(h>32767)h=32767;if(h<-32768)h=-32768;x=b+(f*(s16)h>>14);if(x>32767)x=32767;if(x<-32768)x=-32768;b=x;*o++=ty==1?l:ty==2?b:h;}while(--n);
  *pl=l;*pb=b;}
/* o: SID_MAX Werte. Liefert die Laenge, Schleife in ls/ll (ll 0 = ohne) */
static u32 sidRender(const Sid*p,s16*o,u32*ls,u32*ll){
  u32 pos_,A=0,F=1,L,N,W=0,t,i1[4],i2[4],ph1=0,ph2=0,lp=0,li,x;int T=SID_STEP*p->sp,n=arpN[p->arp],k,s,low=0,band=0,q=23000-p->res*215,cf=0,last=-1,rnd=0;u32 lf=0x7ffff8;
  if(p->fen!=100&&p->flt)A=F=p->ftm*SID_STEP;if(p->drop&&A<830)A=830;if(p->atk&&A<2*SID_STEP)A=2*SID_STEP;
  x=p->pwd&&p->wave!=1&&p->wave!=3&&p->wave?8287*2/p->pwr:0;                         /* Laenge einer Pulswanderung */
  if((p->osc2==1||p->osc2==2)&&x<8192)x=8192;if(p->wave==3)x=8192;
  if(p->arp){L=n*T;while(L<x||L<3000)L+=n*T;}else{L=x<512?512:x;L&=~1;if(p->osc2>4&&L<2048)L=2048;}
  for(k=0;k<n;k++){i1[k]=(u32)semi[arpT[p->arp][k]]<<11<<p->okt;i2[k]=i1[k];
    if(p->osc2==3)i2[k]=i1[k]>>1;else if(p->osc2==4)i2[k]=i1[k]+(i1[k]>>1);else if(p->osc2==5)i2[k]=i1[k]+(i1[k]>>2)+(i1[k]>>3);}
  /* Tonhoehen um Bruchteile eines Cents ruecken, damit in die Schleife genau ganze Schwingungen passen */
  x=0;for(k=0;k<n;k++)x+=i1[k]*(L*4/n);s=(s32)x/(s32)(L*4);for(k=0;k<n;k++)i1[k]-=s;
  if(p->osc2==1||p->osc2==2||p->osc2==6)for(k=0;k<n;k++)i2[k]=i1[k]+(p->osc2==6?0:p->osc2*(0x40000000u/L));
  x=0;for(k=0;k<n;k++)x+=i2[k]*(L*4/n);s=(s32)x/(s32)(L*4);for(k=0;k<n;k++)i2[k]-=s;
  if(p->osc2==6)for(k=0;k<n;k++){x=i2[k];i1[k]=x*2+(x>>1);}
  li=p->pwr?0x80000000u/8287*p->pwr:0;x=(li*L);li-=(s32)x/(s32)L;
  N=p->dur?p->dur*SID_STEP:A+L;if(N>SID_MAX)N=SID_MAX;
#ifdef SIDTEST
  if(!p->dur)N+=SIDTEST;
#endif
  if(p->flt&&!p->dur&&!A)W=512;                      /* Filter einschwingen lassen: die letzten 512 Werte der Schleife vorweg */
  for(t=0;t<W;t++){k=n>1?(L-W+t)/T%n:0;ph1-=i1[k]*4;ph2-=i2[k]*4;}if(p->pwd)lp-=li*W;
  pos_=0-W;
  while(t=pos_,t!=N){u32 a,b;int pw,dc,m=8,r,wv;static s16 bf[32];
    r=n>1?(s32)t<0?t+L:t:0;k=r/T%n;if(n>1&&T-r%T<m)m=T-r%T;if(N-t<(u32)m)m=N-t;if((s32)t<0&&(s32)(0-t)<m)m=0-t;
    a=i1[k];b=i2[k];wv=p->atk&&(s32)t>=0&&((p->atk==1&&t<SID_STEP)||(p->atk==2&&t>=SID_STEP))?3:p->wave;
    if((s32)t>=0&&p->drop&&t<830){int d=830-t;d=d*d/673*p->drop/100;a+=(a>>8)*d>>2;b+=(b>>8)*d>>2;}     /* Tonfall: startet bis fuenfmal so hoch */
    pw=p->pw*82;if(p->pwd){pw+=sidTri(lp)*p->pwd/50;lp+=li*m;}if(pw<250)pw=250;if(pw>7940)pw=7940;dc=pw-4096;
    if(p->flt){int c=p->cut*256;if(p->fen!=100&&A&&t<F)c+=(p->fen-100)*(int)((F-t)*256/F);if(c!=last){last=c;cf=sidCut(c);}}
    if(p->osc2>4)sidRing(bf,m*4,wv,&ph1,&ph2,a,b,pw,p->osc2==6,&lf,&rnd);
    else{sidOsc(bf,m*4,wv,&ph1,a,pw,0,&lf,&rnd);if(p->osc2&&wv!=3)sidOsc(bf,m*4,wv,&ph2,b,pw,1,&lf,&rnd);else ph2+=b*(m*4);}
    if(p->flt)sidFlt(bf,m*4,cf,q,p->flt,&low,&band);
    for(s=0;s<m;s++){int out=(bf[s*4]+bf[s*4+1]+bf[s*4+2]+bf[s*4+3])>>2;
      if(p->dur){int d=(N-t-s)*256/N;out=(out*d>>8)*d>>8;}
      if((s32)t>=0)o[t+s]=out;}
    pos_+=m;}
  *ls=A&~1;*ll=p->dur?0:(N-A)&~1;if(p->dur)*ls=0;return N&~1;}
#include "sidpre.h"
