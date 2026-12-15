/* Simple Tracker - Kern: Datenmodell, TFMX-Makroplayer, Export/Import.
   Laeuft auf dem Amiga (AMIGA definiert) und im Testprogramm auf dem PC. */
typedef unsigned char u8; typedef signed char s8;
typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32;

#define TRACKS 4
#define NPAT   64              /* 4er-Gruppen wie ProTracker-Patterns */
#define NTP    (NPAT*TRACKS)   /* unabhaengige Spur-Patterns */
#define ROWS   64
#define NINS   32              /* 1..31 */
#define NPOS   128
#define NOTEOFF 255
#define BLANK (NTP-1)             /* bleibt immer leer */
#define MSTEPS 20

typedef struct { u8 note,ins,vol,fx,par,pad; } Cell;   /* vol 0=leer, 1..16 */
typedef struct {
  char name[22];
  u32 len,ls,ll;               /* Bytes, gerade; ll=0: kein Loop */
  u8 vol; s8 trans; s8 fine;
  u8 decS,decT,rel,vDel,vSpd,vDep;
  s8 *data;
} Ins;

typedef struct {
  char name[24];
  u8 speed; u8 nin; u16 len;                 /* Songlaenge in Positionen */
  u8 ord[NPOS][TRACKS]; s8 trn[NPOS][TRACKS];
  u8 plen[NPOS];                             /* Zeilen je Position */
} Song;

static Song song;
static Cell cells[NTP][ROWS];
static Ins ins[NINS];
static u8 macros[NINS][MSTEPS*4];
static u32 emptySample;                      /* 4 Nullbytes */

static const u16 periods[13+64]={
 0xd5c,0xc9c,0xbe8,0xb3c,0xa9a,0xa02,0xa02,0x972,0x8ea,0x86a,0x7f2,0x780,0x718,
 0x6ae,0x64e,0x5f4,0x59e,0x54d,0x501,0x4b9,0x475,0x435,0x3f9,0x3c0,0x38c,
 0x358,0x32a,0x2fc,0x2d0,0x2a8,0x282,0x25e,0x23b,0x21b,0x1fd,0x1e0,0x1c6,
 0x1ac,0x194,0x17d,0x168,0x154,0x140,0x12f,0x11e,0x10e,0x0fe,0x0f0,0x0e3,
 0x0d6,0x0ca,0x0bf,0x0b4,0x0aa,0x0a0,0x097,0x08f,0x087,0x07f,0x078,0x071,
 0x0d6,0x0ca,0x0bf,0x0b4,0x0aa,0x0a0,0x097,0x08f,0x087,0x07f,0x078,0x071,
 0x0d6,0x0ca,0x0bf,0x0b4 };

static void p16(u8*p,u32 v){p[0]=v>>8;p[1]=v;}
static void p32(u8*p,u32 v){p[0]=v>>24;p[1]=v>>16;p[2]=v>>8;p[3]=v;}
static u32 g16(const u8*p){return ((u32)p[0]<<8)|p[1];}
static u32 g32(const u8*p){return ((u32)p[0]<<24)|((u32)p[1]<<16)|((u32)p[2]<<8)|p[3];}
static void mset(void*d,int c,u32 n){u8*p=d;while(n--)*p++=c;}
static void mcpy(void*d,const void*s,u32 n){u8*a=d;const u8*b=s;while(n--)*a++=*b++;}

/* ---- Instrument -> TFMX-Makro ---- */
static int mk(u8*o,int n,u32 c,u32 arg){p32(o+n*4,(c<<24)|(arg&0xffffff));return n+1;}
static int genMacro(const Ins*i,u32 base,u32 empty,u8*o){
  int n=0,av=i->vol>45?i->vol-45:0;
  if(!i->len){n=mk(o,n,4,0);return mk(o,n,7,0);}
  n=mk(o,n,0,0x010000);                              /* DMAoff+Reset */
  n=mk(o,n,2,base);                                  /* SetBegin */
  n=mk(o,n,3,(i->len>>1)&0xffff);                    /* SetLen */
  n=mk(o,n,0x0d,av);                                 /* AddVolume */
  n=mk(o,n,8,((u32)(u8)i->trans<<16)|(u16)(s16)i->fine); /* AddNote */
  n=mk(o,n,1,0);                                     /* DMAon */
  n=mk(o,n,4,0);
  if(i->ll){n=mk(o,n,2,base+i->ls);n=mk(o,n,3,i->ll>>1);}
  else n=mk(o,n,0x19,0);                             /* OneShot */
  (void)empty;
  if(i->decS)n=mk(o,n,0x0f,((u32)i->decS<<16)|(1<<8)|i->decT);
  if(i->vSpd&&i->vDep){
    if(i->vDel)n=mk(o,n,4,i->vDel);
    n=mk(o,n,0x0c,((u32)(u8)(i->vSpd*2)<<16)|i->vDep);
  }
  n=mk(o,n,0x14,0);                                  /* WaitKeyUp */
  n=mk(o,n,0x0f,((u32)(i->rel?i->rel:64)<<16)|(1<<8));
  if(i->rel)n=mk(o,n,4,130/i->rel+2);
  return mk(o,n,7,0);
}

/* ---- Zelle -> TFMX-Patternbefehle; first: auf der Zeile, post: 2 Ticks spaeter ---- */
static int volNib(const Cell*c){
  int v=c->vol?c->vol-1:15,iv=c->ins<NINS?ins[c->ins].vol:64;
  if(iv<45){v=(v*iv+22)/45;}
  return v;
}
static int rowCmds(const Cell*c,int ch,u8*o,int post){
  int n=0,hasN=c->note&&c->note!=NOTEOFF&&c->fx!=3;
  if(!post){
    if(c->note==NOTEOFF)n=mk(o,n,0xf5,ch<<8);
    else if(c->note&&c->fx==3)
      n=mk(o,n,0xc0+c->note-1,0x010000|((u32)(volNib(c)<<4|ch)<<8)|c->par);
    else if(c->note)
      n=mk(o,n,c->note-1,((u32)c->ins<<16)|((u32)(volNib(c)<<4|ch)<<8)|(c->fx==0xe?c->par:0));
  }
  if(post==hasN){
    if(c->fx==4)n=mk(o,n,0xf6,((u32)(u8)((c->par>>4)*2)<<16)|(ch<<8)|(c->par&15));
    if(c->fx==0xa&&c->par)n=(c->par>>4)?mk(o,n,0xf7,((u32)(c->par>>4)<<16)|(ch<<8)|64)
                                :mk(o,n,0xf7,((u32)(c->par&15)<<16)|(ch<<8));
    if(c->fx==0xc)n=mk(o,n,0xf7,(64<<16)|(ch<<8)|(c->par>64?64:c->par));
  }
  return n;
}

/* ---- Stimmen / Makroplayer (Ablauf wie TFMX Pro) ---- */
typedef struct {
  const u8*mac; u16 step,wait; s8 state; u8 loop,keyUp,eff;
  u8 note,nvol; s8 det; u8 vol;
  u16 per,out;
  u8 eFlag,eCnt,eSpd,eTgt;
  u8 vTime,vCnt; s16 vDelta; s8 vInt;
  u8 pCnt,pWait; u16 pSpd,pPer;
} Voice;
static Voice vo[TRACKS];
static u8 offLater,onNow;
static volatile u8 playing;          /* 0 aus, 1 Song, 2 Pattern */
static volatile u8 plPos,plRow; static u8 plTick; static volatile u8 rowFlag;
static volatile u8 mute;
static u8 vuPeak[TRACKS];
/* Hardware */
static void hwOff(int mask); static void hwOn(int mask);
static void hwStart(int v,u32 a); static void hwLen(int v,u32 w);
static void hwPV(int v,int per,int vol);

static int n2p(int n){ if(n>=0)n&=63; else if(n<-13)n=-13; return periods[n+13]; }

static void patCmd(const u8*c){
  Voice*v=&vo[c[2]&3]; u8 a=c[0];
  if(a==0xf7){v->eSpd=c[1];v->eFlag=v->eCnt=(c[2]>>4)+1;v->eTgt=c[3];}
  else if(a==0xf6){v->vTime=c[1]&0xfe;v->vCnt=v->vTime>>1;v->vInt=c[3];v->vDelta=0;}
  else if(a==0xf5)v->keyUp=1;
  else if(a<0xc0){
    v->det=c[3];v->nvol=c[2]>>4;v->note=a;v->keyUp=0;
    v->mac=macros[c[1]&31];v->state=1;vuPeak[c[2]&3]=64;
  } else if(a<0xf0){
    v->pCnt=c[1];v->pWait=1; if(!v->pSpd)v->pPer=v->per;
    v->pSpd=c[3];v->note=a&63;v->per=n2p(v->note);
  }
}
static void macroRun(int vn){
  Voice*v=&vo[vn]; int guard=32;
  if(!v->state)return;
  if(v->state==1){v->step=0;v->wait=0;v->loop=0xff;v->state=-1;v->eff=0;}
  else if(v->wait){v->wait--;return;}
  while(guard--){
    const u8*c=v->mac+v->step*4; u32 a=g32(c)&0xffffff; u8 op=c[0];
    switch(op){
    case 0x00: v->eFlag=0;v->vTime=0;v->pSpd=0;v->step++;
      if(c[1]){offLater|=1<<vn;return;} hwOff(1<<vn);break;
    case 0x01: onNow|=1<<vn;v->step++;break;
    case 0x02: hwStart(vn,a);v->step++;break;
    case 0x03: hwLen(vn,a&0xffff);v->step++;break;
    case 0x04: v->wait=a;v->step++;return;
    case 0x07: v->state=0;return;
    case 0x08: {int p=n2p((s8)(v->note+(s8)c[1])),f=v->det+(s16)(a&0xffff);
      if(f)p=((f+256)*p)>>8; v->per=p; if(!v->pSpd)v->out=p; v->step++;
      /* wie im Original: nach gesetztem DMAoff-Argument kein Extra-Wait */ break;}
    case 0x0c: v->vTime=c[1];v->vCnt=c[1]>>1;v->vInt=c[3];
      if(!v->pSpd){v->out=v->per;v->vDelta=0;} v->step++;break;
    case 0x0d: v->vol=v->nvol*3+c[3];v->step++;break;
    case 0x0f: v->eSpd=c[1];v->eFlag=v->eCnt=c[2];v->eTgt=c[3];v->step++;break;
    case 0x14: if(!v->keyUp)return; v->step++;break;
    case 0x19: hwStart(vn,emptySample);hwLen(vn,1);v->step++;break;
    default: v->step++;
    }
  }
}
static void modulate(Voice*v){
  if(!v->eff){v->eff=1;return;}
  if(v->vTime){
    v->vDelta+=v->vInt;
    if(!v->pSpd)v->out=((0x800+v->vDelta)*v->per)>>11;
    if(--v->vCnt==0){v->vCnt=v->vTime;v->vInt=-v->vInt;}
  }
  if(v->pSpd&&--v->pWait==0){
    int cur=v->pPer,t=v->per; v->pWait=v->pCnt;
    if(cur<t){cur=((256+v->pSpd)*cur)>>8; if(cur>=t)cur=t;}
    else if(cur>t){cur=((256-v->pSpd)*cur)>>8; if(cur<=t)cur=t;}
    if(cur==t)v->pSpd=0;
    v->pPer=cur&0x7ff;v->out=v->pPer;
  }
  if(v->eFlag){
    if(v->eCnt){v->eCnt--;return;}
    v->eCnt=v->eFlag;
    if(v->vol<v->eTgt){int x=v->vol+v->eSpd;if(x>=v->eTgt){x=v->eTgt;v->eFlag=0;}v->vol=x;}
    else{int x=v->vol-v->eSpd;if(x<=v->eTgt){x=v->eTgt;v->eFlag=0;}v->vol=x;}
  }
}
static void seqRow(int post){
  int t,k,n; u8 b[16];
  for(t=0;t<TRACKS;t++){
    if(mute&(1<<t))continue;
    Cell c=cells[song.ord[plPos][t]][plRow];
    n=rowCmds(&c,t,b,post);
    for(k=0;k<n;k++){ if(b[k*4]<0xf0){int x=b[k*4];b[k*4]=(x&0xc0)|((x+song.trn[plPos][t])&63);} patCmd(b+k*4);}
  }
}
static void seqTick(void){
  if(!playing)return;
  if(plTick==0){seqRow(0);rowFlag=1;}
  if(plTick==2||(plTick==0&&song.speed<3))seqRow(1);
  if(++plTick>=song.speed){
    plTick=0;
    if(++plRow>=song.plen[plPos]){
      plRow=0;
      if(playing==1&&++plPos>=song.len)plPos=0;
    }
  }
}
static void playerTick(void){
  int v;
  onNow=0;
  if(offLater){hwOff(offLater);offLater=0;}
  for(v=0;v<TRACKS;v++){macroRun(v);modulate(&vo[v]);hwPV(v,vo[v].out,vo[v].vol>64?64:vo[v].vol);
    if(vuPeak[v])vuPeak[v]-=vuPeak[v]>2?2:vuPeak[v];}
  seqTick();
  if(onNow)hwOn(onNow);
}
static void playerReset(void){
  int v; mset(vo,0,sizeof vo); offLater=onNow=0; hwOff(15);
  for(v=0;v<TRACKS;v++){vo[v].keyUp=1;vuPeak[v]=0;}
}

/* ---- Song ---- */
static void songClear(void){
  int p,t; mset(&song,0,sizeof song); mset(cells,0,sizeof cells);
  mcpy(song.name,"neu",4); song.speed=6;song.len=1;
  for(p=0;p<NPOS;p++)for(t=0;t<TRACKS;t++)song.ord[p][t]=t;
  for(p=0;p<NPOS;p++)song.plen[p]=ROWS;
}

/* ---- TFMX-Export ---- */
typedef struct {u8*o;u32 n;} Out;         /* o==0: nur zaehlen */
static void e32(Out*w,u32 v){if(w->o)p32(w->o+w->n,v);w->n+=4;}
static void eb(Out*w,const void*s,u32 n){if(w->o)mcpy(w->o+w->n,s,n);w->n+=n;}
static void eWait(Out*w,int ticks){ while(ticks>0){int k=ticks>256?256:ticks; e32(w,0xf3000000|((u32)(k-1)<<16)); ticks-=k;} }
static int tpEmpty(int tp){int r;for(r=0;r<ROWS;r++){Cell*c=&cells[tp][r];if(c->note||c->fx)return 0;}return 1;}
static void ePattern(Out*w,int tp,int ch,int len){
  int r,k,n,gap=0; u8 b[16];
  for(r=0;r<len;r++){
    int np; Cell*c=&cells[tp][r];
    n=rowCmds(c,ch,b,0); np=0;
    if(n){eWait(w,gap);gap=0;eb(w,b,n*4);}
    { u8 q[16]; np=rowCmds(c,ch,q,1);
      if(np){ int d=song.speed<3?0:2; eWait(w,gap+d);gap=-d; eb(w,q,np*4);} }
    (void)k; gap+=song.speed;
  }
  eWait(w,gap); e32(w,0xf0000000);
}
static u32 pmap[130]; static u8 mpt[NPOS][TRACKS];
/* liefert Groesse, 0 = mehr als 127 verschiedene Spur-Patterns */
static u32 exportMdat(u8*o){
  Out w; int p,t,i,np=0; u32 patTab=0x400,macTab=0x600,sm,ck,np4;
  w.o=o;w.n=0;
  for(p=0;p<song.len;p++)for(t=0;t<TRACKS;t++){
    int tp=song.ord[p][t],L=song.plen[p]; u32 key;
    key=(L<<16)|(tpEmpty(tp)?0x8000:(tp<<2)|t); /* leere Spuren teilen sich ein Pattern */
    for(i=0;i<np;i++)if(pmap[i]==key)break;
    if(i==np){if(np>=127)return 0;pmap[np++]=key;}
    mpt[p][t]=i;
  }
  if(o){
    mset(o,0,0x800); mcpy(o,"TFMX-SONG ",10);
    mset(o+16,' ',240); for(i=0;song.name[i];i++)o[16+i]=song.name[i];
    mcpy(o+56,"made with Simple Tracker",24);
    for(i=1;i<32;i++){p16(o+0x100+i*2,0x1ff);p16(o+0x140+i*2,0x1ff);p16(o+0x180+i*2,5);}
    p16(o+0x100,0);p16(o+0x140,song.len-1);p16(o+0x180,0);  /* 1 Schritt = 1 VBL */
  }
  w.n=0x800;
  for(p=0;p<song.len;p++){
    for(t=0;t<TRACKS;t++)if(o){o[w.n+t*2]=mpt[p][t];o[w.n+t*2+1]=song.trn[p][t];}
    for(t=TRACKS;t<8;t++)if(o){o[w.n+t*2]=0xff;o[w.n+t*2+1]=0;}
    w.n+=16;
  }
  for(i=0;i<np;i++){
    if(o)p32(o+patTab+i*4,w.n);
    if(pmap[i]&0x8000){eWait(&w,(pmap[i]>>16)*song.speed);e32(&w,0xf0000000);}
    else ePattern(&w,(pmap[i]>>2)&0xff,pmap[i]&3,pmap[i]>>16);
  }
  np4=w.n; e32(&w,0xf4000000);
  if(o)for(i=np;i<128;i++)p32(o+patTab+i*4,np4);
  sm=4;                                   /* smpl beginnt mit 4 Nullbytes */
  for(i=0;i<NINS;i++){
    u8 m[MSTEPS*4]; int n=genMacro(&ins[i],sm,0,m);
    if(o)p32(o+macTab+i*4,w.n);
    eb(&w,m,n*4); sm+=ins[i].len;
  }
  np4=w.n; e32(&w,0x04000000);e32(&w,0x07000000);
  if(o)for(i=NINS;i<128;i++)p32(o+macTab+i*4,np4);
  /* Anhang mit dem Raster, damit der Song bearbeitbar bleibt (Player ignorieren ihn) */
  ck=w.n; e32(&w,0x5354524b); eb(&w,"\0\1",2);
  { u8 h[8]; int mx=0;
    for(p=0;p<song.len;p++)for(t=0;t<TRACKS;t++)if(song.ord[p][t]>mx&&song.ord[p][t]!=BLANK)mx=song.ord[p][t];
    for(i=0;i<NTP;i++)if(!tpEmpty(i)&&i>mx)mx=i;
    h[0]=song.speed;h[1]=song.len;h[2]=mx;h[3]=0; eb(&w,h,4); eb(&w,song.name,24);
    eb(&w,song.ord,song.len*4); eb(&w,song.trn,song.len*4); eb(&w,song.plen,song.len);
    for(i=0;i<=mx;i++){int r;for(r=0;r<ROWS;r++)eb(&w,&cells[i][r],5);}
    for(i=1;i<NINS;i++){u8 b[44];Ins*q=&ins[i];mset(b,0,44);mcpy(b,q->name,22);
      p32(b+22,q->len);p32(b+26,q->ls);p32(b+30,q->ll);b[34]=q->vol;b[35]=q->trans;b[36]=q->fine;
      b[37]=q->decS;b[38]=q->decT;b[39]=q->rel;b[40]=q->vDel;b[41]=q->vSpd;b[42]=q->vDep;eb(&w,b,44);}
  }
  if(w.n&1)eb(&w,"",1);
  e32(&w,0x5354524b);e32(&w,ck);
  return w.n;
}
/* 1 = ok, 0 = kein TFMX, -1 = TFMX ohne Simple-Tracker-Raster. Samples laedt der Aufrufer. */
static int importMdat(const u8*f,u32 n){
  u32 q,e; int i,r,mx,L;
  if(n<0x810||f[0]!='T'||f[1]!='F'||f[2]!='M'||f[3]!='X')return 0;
  if(g32(f+n-8)!=0x5354524b)return -1;
  q=g32(f+n-4); if(q<0x800||q+34>n||g32(f+q)!=0x5354524b)return -1;
  q+=6; L=f[q+1];mx=f[q+2]; if(!L||L>NPOS)return -1;
  e=q+28+L*9+(u32)(mx+1)*ROWS*5+31*44; if(e>n)return -1;
  songClear();
  song.speed=f[q]?f[q]:6;song.len=L;q+=4;mcpy(song.name,f+q,23);q+=24;
  mcpy(song.ord,f+q,L*4);q+=L*4;mcpy(song.trn,f+q,L*4);q+=L*4;
  for(i=0;i<L;i++){r=f[q++];song.plen[i]=r<1||r>ROWS?ROWS:r;}
  for(i=0;i<=mx;i++)for(r=0;r<ROWS;r++){Cell*c=&cells[i][r];mcpy(c,f+q,5);q+=5;
    if(c->ins>=NINS)c->ins=0; if(c->vol>16)c->vol=0; if(c->note>48&&c->note!=NOTEOFF)c->note=0; c->fx&=15;}
  for(i=1;i<NINS;i++,q+=44){Ins*x=&ins[i];const u8*b=f+q;mcpy(x->name,b,21);x->name[21]=0;
    x->len=g32(b+22)&0x1fffe;x->ls=g32(b+26)&~1;x->ll=g32(b+30)&~1;
    if(x->ls+x->ll>x->len||x->ll>x->len)x->ls=x->ll=0;
    x->vol=b[34]>64?64:b[34];x->trans=b[35];x->fine=b[36];x->decS=b[37];x->decT=b[38];x->rel=b[39];x->vDel=b[40];x->vSpd=b[41];x->vDep=b[42];}
  return 1;
}
/* Sample-Datei (8SVX oder RAW) auswerten: Anfang der Daten, Laenge, Loop */
static u32 parseSample(const u8*d,u32 n,Ins*i){
  u32 p=12,one=0,rep=0,st=0,len=n;
  if(n>12&&g32(d)==0x464f524d&&g32(d+8)==0x38535658){
    len=0;
    while(p+8<=n){u32 k=g32(d+p),s=g32(d+p+4);
      if(k==0x56484452&&p+16<=n){one=g32(d+p+8);rep=g32(d+p+12);}
      if(k==0x424f4459){st=p+8;len=s>n-st?n-st:s;break;}
      if(s>n)break;
      p+=8+s+(s&1);}
  }
  if(len>0x1fffe)len=0x1fffe;
  i->len=len&~1;i->ls=i->ll=0;
  if(rep>=4&&one<=i->len&&rep<=i->len-one){i->ls=one&~1;i->ll=rep&~1;}
  return st;
}
