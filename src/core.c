/* Simple Tracker - Kern: Datenmodell, TFMX-Makroplayer, Export/Import.
   Laeuft auf dem Amiga (AMIGA definiert) und im Testprogramm auf dem PC. */
typedef unsigned char u8; typedef signed char s8;
typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32;

#define TRACKS 7              /* hoechstens; aktiv sind NT (4 oder 7) */
#define NTP    256             /* unabhaengige Spur-Patterns */
#define ROWS   64
#define NINS   128             /* 1..127 */
#define NPOS   128
#define NOTEOFF 255
#define BLANK (NTP-1)             /* bleibt immer leer */
#define MSTEPS 96
#define NOTEMAX 64

typedef struct { u8 note,ins,vol,fx,par,pad; } Cell;   /* vol 0=leer, 1..16 */
typedef struct {
  char name[22];
  u32 len,ls,ll;               /* Bytes, gerade; ll=0: kein Loop */
  u8 vol; s8 trans; s8 fine;
  u8 decS,decT,rel,vDel,vSpd,vDep;
  u8 own;                      /* 1 = eigenes Makro (mrel), 0 = automatisch */
  u8 pool;                     /* 1 = Adressen beziehen sich auf den gemeinsamen Samplepool */
  s8 *data;
} Ins;

typedef struct {
  char name[24];
  u8 speed; u8 v7; u16 len;                  /* Songlaenge in Positionen */
  u8 ord[NPOS][TRACKS]; s8 trn[NPOS][TRACKS];
  u8 plen[NPOS];                             /* Zeilen je Position */
} Song;

static Song song;
static Cell cells[NTP][ROWS];
static Ins ins[NINS];
static u8 macros[NINS][MSTEPS*4];            /* spielfertig, absolute Adressen */
static u8 mrel[NINS][MSTEPS*4];              /* eigene Makros, Adressen relativ zum Sample */
static s8*pool; static u32 poolLen;
#define NT (song.v7?7:4)
/* TFMX-Kanalnummer <-> Stimme: bei 7 Stimmen liegen 4..7 auf dem gemischten Kanal */
static int chOf(int t){return song.v7&&t>2?t+1:t;}
static int voOf(int c){c&=7;if(!song.v7)return c&3;return c<3?c:c==3?-1:c-1;}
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
static int genMacro(int num,u32 base,u32 pbase,u8*o){
  const Ins*i=&ins[num]; int n=0,av=i->vol>45?i->vol-45:0;
  if(i->own){const u8*q=mrel[num];u32 b=i->pool?pbase:base;int last=MSTEPS;
    while(last>1&&!g32(q+(last-1)*4))last--;
    for(n=0;n<last;n++){u32 c=g32(q+n*4),a=c&0xffffff;c>>=24;if(c==2||c==0x22)a+=b;p32(o+n*4,(c<<24)|(a&0xffffff));}
    if(n<MSTEPS&&o[(n-1)*4]!=7)n=mk(o,n,7,0);
    return n;}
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
  int v=c->vol?c->vol-1:15,iv=c->ins<NINS&&!ins[c->ins].own?ins[c->ins].vol:64;
  if(iv<45){v=(v*iv+22)/45;}
  return v;
}
static int rowCmds(const Cell*c,int trk,u8*o,int post){
  int ch=chOf(trk),n=0,hasN=c->note&&c->note!=NOTEOFF&&c->fx!=3;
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
  const u8*mac; u16 step,wait; s8 state; u8 loop,keyUp,eff,xw,same;
  const u8*smac; u16 sstep;
  u8 note,prev,nvol; s8 det; u8 vol;
  u16 per,out;
  u32 st; u16 ln;                       /* Sample laut Makro */
  u8 abC,abA; s16 abO;
  u8 eFlag,eCnt,eSpd,eTgt;
  u8 vTime,vCnt; s16 vDelta; s8 vInt;
  u8 pCnt,pWait; u16 pSpd,pPer;
  s16 dmaW;                             /* Wait on DMA: Resttakte */
} Voice;
static Voice vo[TRACKS];
static u8 offLater,onNow;
static volatile u8 playing;          /* 0 aus, 1 Song, 2 Pattern */
static volatile u8 plPos,plRow; static u8 plTick; static volatile u8 rowFlag;
static volatile u8 mute;
static u8 vuPeak[TRACKS];
/* Hardware (Stimmennummern) */
static void hwOff(int mask); static void hwOn(int mask);
static void hwStart(int v,u32 a); static void hwLen(int v,u32 w);
static void hwPV(int v,int per,int vol);

static int n2p(int n){ if(n>=0)n&=63; else if(n<-13)n=-13; return periods[n+13]; }

static void patCmd(const u8*c){
  int k=voOf(c[2]); Voice*v; u8 a=c[0];
  if(k<0)return; v=&vo[k];
  if(a==0xf7){v->eSpd=c[1];v->eFlag=v->eCnt=(c[2]>>4)+1;v->eTgt=c[3];}
  else if(a==0xf6){v->vTime=c[1]&0xfe;v->vCnt=v->vTime>>1;v->vInt=c[3];v->vDelta=0;}
  else if(a==0xf5)v->keyUp=1;
  else if(a<0xc0){
    const u8*m=macros[c[1]&127];
    v->det=c[3];v->nvol=c[2]>>4;v->prev=v->note;v->note=a&63;v->keyUp=0;
    if(m!=v->mac)v->same=0;
    v->mac=m;v->state=1;vuPeak[k]=64;
  } else if(a<0xf0){
    v->pCnt=c[1];v->pWait=1; if(!v->pSpd)v->pPer=v->per;
    v->pSpd=c[3];v->note=a&63;v->per=n2p(v->note);
  }
}
static void setNote(Voice*v,int n,int det,const u8*c){
  int p=n2p((s8)(n+(s8)c[1])),f=det+(s16)g16(c+2);
  if(f)p=((f+256)*p)>>8; v->per=p; if(!v->pSpd)v->out=p;
}
static void macroRun(int vn){
  Voice*v=&vo[vn]; int guard=32;
  if(v->dmaW>=0&&v->state==0){ if(v->dmaW--==0)v->state=-1; else return; }
  if(!v->state)return;
  if(v->state==1){v->step=0;v->wait=0;v->loop=0xff;v->state=-1;v->eff=0;v->xw=1;v->dmaW=-1;}
  else if(v->wait){v->wait--;return;}
  while(guard--){
    const u8*c; u32 a; u16 w; int stop=0;
    if(v->step>=MSTEPS){v->state=0;return;}
    c=v->mac+v->step*4; a=g32(c)&0xffffff; w=a&0xffff;
    switch(c[0]&0x3f){
    case 0x00: v->eFlag=0;v->vTime=0;v->pSpd=0; /* DMAoff+Reset */
    /* fallthrough */
    case 0x13: v->step++;
      if(c[1]){v->xw=0;offLater|=1<<vn;stop=1;} else {hwOff(1<<vn);v->xw=1;}
      if(c[2])v->vol=c[3]; else if(c[3])v->vol=v->nvol*3+c[3];
      break;
    case 0x01: onNow|=1<<vn;if(c[1])v->eff=1;v->step++;break;
    case 0x02: v->abC=0;v->st=a;hwStart(vn,a);v->step++;break;
    case 0x03: v->ln=w;hwLen(vn,w);v->step++;break;
    case 0x04: v->step++; if(c[1]&1)break; v->wait=w; stop=v->xw;v->xw=1;break;
    case 0x10: if(v->keyUp){v->step++;break;}
    /* fallthrough */
    case 0x05: if(v->loop==0){v->loop=0xff;v->step++;}
      else{v->loop=v->loop==0xff?c[1]-1:v->loop-1;v->step=w;} break;
    case 0x15: v->smac=v->mac;v->sstep=v->step;
    /* fallthrough */
    case 0x06: v->mac=macros[c[1]&127];v->step=w;v->loop=0xff;v->same=0;break;
    case 0x16: if(v->smac){v->mac=v->smac;v->step=v->sstep+1;}else v->step++;break;
    case 0x07: v->state=0;return;
    case 0x08: setNote(v,v->note,v->det,c);v->step++;stop=v->xw;v->xw=1;break;
    case 0x09: setNote(v,0,v->det,c);v->step++;stop=v->xw;v->xw=1;break;
    case 0x1f: setNote(v,v->prev,v->det,c);v->step++;stop=v->xw;v->xw=1;break;
    case 0x0a: v->abC=0;v->eFlag=0;v->vTime=0;v->pSpd=0;v->step++;break;
    case 0x0b: v->pCnt=c[1];v->pWait=1;if(!v->pSpd)v->pPer=v->per;v->pSpd=w;v->step++;break;
    case 0x0c: v->vTime=c[1];v->vCnt=c[1]>>1;v->vInt=c[3];
      if(!v->pSpd){v->out=v->per;v->vDelta=0;} v->step++;break;
    case 0x0d: case 0x0e:
      if(c[2]==0xfe){static const u8 z[4]={0,0,0,0};u8 q[4];mcpy(q,z,4);q[1]=c[1];setNote(v,v->note,v->det,q);}
      v->vol=(c[0]&0x3f)==0x0d?v->nvol*3+c[3]:c[3];v->step++;break;
    case 0x0f: v->eSpd=c[1];v->eFlag=v->eCnt=c[2];v->eTgt=c[3];v->step++;break;
    case 0x11: v->abC=v->abA=c[1];v->abO=(s16)w;v->st+=(s16)w;hwStart(vn,v->st);v->step++;break;
    case 0x12: v->ln+=(s16)w;hwLen(vn,v->ln);v->step++;break;
    case 0x14: if(v->keyUp){v->step++;break;}
      if(v->loop==0){v->loop=0xff;v->step++;break;}
      v->loop=v->loop==0xff?c[3]-1:v->loop-1;return;
    case 0x17: v->per=w;if(!v->pSpd)v->out=w;v->step++;break;
    case 0x18: v->st+=a;v->ln-=a>>1;hwStart(vn,v->st);hwLen(vn,v->ln);v->step++;break;
    case 0x19: v->abC=0;v->st=emptySample;v->ln=1;hwStart(vn,emptySample);hwLen(vn,1);v->step++;break;
    case 0x1a: {u32 t=(u32)(v->ln?v->ln:1)*2; t=(t*((v->out?v->out:428)>>2))/(70938>>2);t*=(w+1);
      v->dmaW=t>3000?3000:t;v->state=0;v->step++;return;}
    case 0x1c: v->step=c[1]>=v->note?v->step+1:w;break;
    case 0x1d: v->step=c[1]>=v->vol?v->step+1:w;break;
    case 0x21: {u8 q[4];q[0]=v->note;q[1]=c[1];q[2]=(v->nvol<<4)|(c[2]&15);q[3]=c[3];v->step++;
      if(voOf(q[2])==vn){patCmd(q);return;} patCmd(q);break;}
    case 0x30: if(v->same)v->step=w;else{v->same=1;v->step++;}break;
    case 0x31: {int k=voOf(c[2]);if(k>=0)vo[k].keyUp=1;v->step++;break;}
    default: v->step++;                 /* Zufall und SID-Befehle: ohne Wirkung */
    }
    if(stop)return;
  }
}
static void modulate(int vn){
  Voice*v=&vo[vn];
  if(!v->eff){v->eff=1;return;}
  if(v->abC){v->st+=v->abO;hwStart(vn,v->st);if(--v->abC==0){v->abC=v->abA;v->abO=-v->abO;}}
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
  for(t=0;t<NT;t++){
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
  for(v=0;v<NT;v++){macroRun(v);modulate(v);hwPV(v,vo[v].out,vo[v].vol>64?64:vo[v].vol);
    if(vuPeak[v])vuPeak[v]-=vuPeak[v]>2?2:vuPeak[v];}
  seqTick();
  if(onNow)hwOn(onNow);
}
static void playerReset(void){
  int v; mset(vo,0,sizeof vo); offLater=onNow=0; hwOff(127);
  for(v=0;v<TRACKS;v++){vo[v].keyUp=1;vo[v].dmaW=-1;vo[v].mac=macros[0];vuPeak[v]=0;}
}

/* ---- Song ---- */
static void songClear(void){
  int p,t; mset(&song,0,sizeof song); mset(cells,0,sizeof cells);
  mcpy(song.name,"neu",4); song.speed=6;song.len=1;
  for(p=0;p<NPOS;p++)for(t=0;t<TRACKS;t++)song.ord[p][t]=t<4?t:BLANK;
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
static u32 pmap[130];
static int lastIns(void){int i,p,r,m=0;for(i=1;i<NINS;i++)if(ins[i].len||ins[i].own||ins[i].name[0])m=i;
  for(p=0;p<NTP;p++)for(r=0;r<ROWS;r++)if(cells[p][r].ins>m&&cells[p][r].ins<NINS)m=cells[p][r].ins;return m;} static u8 mpt[NPOS][TRACKS];
/* liefert Groesse, 0 = mehr als 127 verschiedene Spur-Patterns */
static u32 exportMdat(u8*o){
  Out w; int p,t,i,np=0,nt=NT,li=lastIns(); u32 patTab=0x400,macTab=0x600,sm,ck,np4;
  w.o=o;w.n=0;
  for(p=0;p<song.len;p++)for(t=0;t<nt;t++){
    int tp=song.ord[p][t],L=song.plen[p]; u32 key;
    key=(L<<16)|(tpEmpty(tp)?0x8000:(tp<<3)|t); /* leere Spuren teilen sich ein Pattern */
    for(i=0;i<np;i++)if(pmap[i]==key)break;
    if(i==np){if(np>=127)return 0;pmap[np++]=key;}
    mpt[p][t]=i;
  }
  if(o){
    mset(o,0,0x800); mcpy(o,"TFMX-SONG ",10);
    mset(o+16,' ',240); for(i=0;song.name[i];i++)o[16+i]=song.name[i];
    mcpy(o+56,"made with Simple Tracker",24);
    for(i=1;i<32;i++){p16(o+0x100+i*2,0x1ff);p16(o+0x140+i*2,0x1ff);p16(o+0x180+i*2,5);}
    p16(o+0x100,0);p16(o+0x140,song.len-1+(song.v7?1:0));p16(o+0x180,0);  /* 1 Schritt = 1 VBL */
  }
  w.n=0x800;
  if(song.v7){e32(&w,0xeffe0003);e32(&w,0);e32(&w,0);e32(&w,0);}   /* 7-Stimmen-Modus */
  for(p=0;p<song.len;p++){
    for(t=0;t<nt;t++)if(o){o[w.n+t*2]=mpt[p][t];o[w.n+t*2+1]=song.trn[p][t];}
    for(t=nt;t<8;t++)if(o){o[w.n+t*2]=0xff;o[w.n+t*2+1]=0;}
    w.n+=16;
  }
  for(i=0;i<np;i++){
    if(o)p32(o+patTab+i*4,w.n);
    if(pmap[i]&0x8000){eWait(&w,(pmap[i]>>16)*song.speed);e32(&w,0xf0000000);}
    else ePattern(&w,(pmap[i]>>3)&0xff,pmap[i]&7,pmap[i]>>16);
  }
  np4=w.n; e32(&w,0xf4000000);
  if(o)for(i=np;i<128;i++)p32(o+patTab+i*4,np4);
  sm=4+poolLen;                           /* smpl: 4 Nullbytes, Pool, Samples */
  for(i=0;i<=li;i++){
    static u8 m[MSTEPS*4]; int n=genMacro(i,sm,4,m);
    if(o)p32(o+macTab+i*4,w.n);
    eb(&w,m,n*4); sm+=ins[i].len;
  }
  np4=w.n; e32(&w,0x04000000);e32(&w,0x07000000);
  if(o)for(i=li+1;i<128;i++)p32(o+macTab+i*4,np4);
  /* Anhang mit dem Raster, damit der Song bearbeitbar bleibt (Player ignorieren ihn) */
  ck=w.n; e32(&w,0x5354524b); eb(&w,"\0\2",2);
  { u8 h[8]; int mx=0;
    for(i=0;i<BLANK;i++)if(!tpEmpty(i))mx=i;
    for(p=0;p<song.len;p++)for(t=0;t<TRACKS;t++)if(song.ord[p][t]>mx&&song.ord[p][t]!=BLANK)mx=song.ord[p][t];
    h[0]=song.speed;h[1]=song.len;h[2]=mx;h[3]=song.v7; eb(&w,h,4); eb(&w,song.name,24);
    e32(&w,poolLen); h[0]=li;eb(&w,h,1);
    for(p=0;p<song.len;p++){eb(&w,song.ord[p],TRACKS);eb(&w,song.trn[p],TRACKS);eb(&w,&song.plen[p],1);}
    for(i=0;i<=mx;i++){int r;for(r=0;r<ROWS;r++)eb(&w,&cells[i][r],5);}
    for(i=1;i<=li;i++){u8 b[44];Ins*q=&ins[i];int n=0;mset(b,0,44);mcpy(b,q->name,22);
      p32(b+22,q->len);p32(b+26,q->ls);p32(b+30,q->ll);b[34]=q->vol;b[35]=q->trans;b[36]=q->fine;
      b[37]=q->decS;b[38]=q->decT;b[39]=q->rel;b[40]=q->vDel;b[41]=q->vSpd;b[42]=q->vDep;
      if(q->own){for(n=MSTEPS;n>1&&!g32(mrel[i]+(n-1)*4);)n--;b[43]=n|(q->pool?128:0);}
      eb(&w,b,44);eb(&w,mrel[i],n*4);}
  }
  if(w.n&1)eb(&w,"",1);
  e32(&w,0x5354524b);e32(&w,ck);
  return w.n;
}
static void insClear(void){int i;mset(ins,0,sizeof ins);mset(mrel,0,sizeof mrel);for(i=0;i<NINS;i++)ins[i].vol=64;}
static void fixCell(Cell*c){if(c->ins>=NINS)c->ins=0;if(c->vol>16)c->vol=0;if(c->note>NOTEMAX&&c->note!=NOTEOFF)c->note=0;c->fx&=15;}
static void getIns(Ins*x,const u8*b){mcpy(x->name,b,21);x->name[21]=0;
  x->len=g32(b+22)&0x1fffe;x->ls=g32(b+26)&0x1fffe;x->ll=g32(b+30)&0x1fffe;
  if(x->ls+x->ll>x->len)x->ls=x->ll=0;
  x->vol=b[34]>64?64:b[34];x->trans=b[35];x->fine=b[36];x->decS=b[37];x->decT=b[38];x->rel=b[39];x->vDel=b[40];x->vSpd=b[41];x->vDep=b[42];}
/* 1 = ok (bearbeitbar), 0 = kein TFMX, -1 = fremdes TFMX (dann convert). Samples laedt der
   Aufrufer: 4 Nullbytes, poolLen Bytes, dann ins[].len Bytes je Instrument.
   Schreibt erst, wenn die Pruefung bestanden ist. */
static int importMdat(const u8*f,u32 n){
  u32 q,e,pl=0; int i,r,mx,L,ver,li=31,v7;
  if(n<0x810||f[0]!='T'||f[1]!='F'||f[2]!='M'||f[3]!='X')return 0;
  if(g32(f+n-8)!=0x5354524b)return -1;
  e=n-8; q=g32(f+n-4); if(q<0x800||q>e||e-q<40||g32(f+q)!=0x5354524b)return -1;
  ver=g16(f+q+4); if(ver!=1&&ver!=2)return -1;
  q+=6; L=f[q+1];mx=f[q+2];v7=ver==2&&f[q+3]; if(!L||L>NPOS||mx==BLANK)return -1;
  if(ver==1){if(q+28+L*9+(u32)(mx+1)*ROWS*5+31*44>e)return -1;}
  else{u32 z; pl=g32(f+q+28);li=f[q+32];if(li>=NINS||pl>0x200000||(pl&1))return -1;
    z=q+33+L*15+(u32)(mx+1)*ROWS*5; if(z>e)return -1;
    for(i=1;i<=li;i++){if(z+44>e)return -1;r=f[z+43]&127;if(r>MSTEPS)return -1;z+=44+r*4;if(z>e)return -1;}}
  songClear();insClear();
  song.speed=f[q]?(f[q]>31?31:f[q]):6;song.len=L;song.v7=v7;poolLen=pl;mset(song.name,0,24);mcpy(song.name,f+q+4,20);q+=28;
  if(ver==1){
    for(i=0;i<L;i++){mcpy(song.ord[i],f+q+i*4,4);mcpy(song.trn[i],f+q+L*4+i*4,4);song.plen[i]=f[q+L*8+i];}
    q+=L*9;
  }else{
    q+=5; for(i=0;i<L;i++,q+=15){mcpy(song.ord[i],f+q,7);mcpy(song.trn[i],f+q+7,7);song.plen[i]=f[q+14];}
  }
  for(i=0;i<L;i++)if(song.plen[i]<1||song.plen[i]>ROWS)song.plen[i]=ROWS;
  for(i=0;i<=mx;i++)for(r=0;r<ROWS;r++){mcpy(&cells[i][r],f+q,5);q+=5;fixCell(&cells[i][r]);}
  for(i=1;i<=li;i++,q+=44){getIns(&ins[i],f+q);
    if(ver==2&&f[q+43]){r=f[q+43]&127;ins[i].own=1;ins[i].pool=f[q+43]>>7;mcpy(mrel[i],f+q+44,r*4);q+=r*4;}}
  return 1;
}

/* ---- Fremde TFMX-Songs in das Raster umsetzen ---- */
typedef struct {u8 pt;s8 tr;u32 off,soff;u16 step,wait,sstep;s16 loops;u8 inf;} CT;
static struct {const u8*f;u32 n;u32 tt,pt,mt;CT t[8];int first,last,cur,loops,speed,v7,end,lost;} cv;
static u32 cv32(u32 o){return o+4<=cv.n?g32(cv.f+o):0;}
static u8 cvSeen[512];
static void cvStep(void){
  int guard=32,t;
  while(guard--){u32 o=cv.tt+cv.cur*16,a=cv32(o);
    if(cv.cur>cv.last||cv.cur>511){cv.end=1;return;}
    if((a>>16)==0xeffe){u32 b=cv32(o+4);int c=a&0xffff;
      if(c==1){ if(cv.loops==0){cv.loops=-1;cv.cur++;}
        else if(cv.loops<0){int to=b>>16;cv.loops=(s16)(b&0xffff)-1;if(to>cv.last||(cv.loops<0&&cvSeen[to&511])){cv.end=1;return;}if(cv.loops>255)cv.loops=0;cv.cur=to;}
        else{cv.loops--;cv.cur=b>>16;} }
      else if(c==2){cv.speed=b>>16;if(cv.speed>15)cv.speed=0;cv.cur++;}
      else if(c==3){cv.v7=1;cv.cur++;}
      else if(c==4)cv.cur++;
      else{cv.end=1;return;}
      continue;}
    cvSeen[cv.cur]=1;
    for(t=0;t<8;t++){CT*q=&cv.t[t];u32 w=cv32(o+(t&~1)*2);if(!(t&1))w>>=16;
      q->pt=w>>8;q->tr=w;
      if(q->pt<0x80){q->off=cv32(cv.pt+q->pt*4);q->step=q->wait=0;q->loops=-1;q->inf=0;}}
    return;
  }
  cv.end=1;
}
/* ein Sequencerschritt; ruft ev(ctx-frei) fuer jeden Befehl auf */
static void (*cvEv)(const u8*c);
static void cvRun(void){
  int t,again=16,act;
  do{ int nx=0; act=0;
    for(t=0;t<8&&!nx;t++){CT*q=&cv.t[t];int guard=64;
      if(q->pt==0xfe){u8 c[4]={0xfe,0,(u8)(q->tr&7),0};q->pt=0xff;cvEv(c);continue;}
      if(q->pt>=0x90)continue;
      if(!q->inf)act++;
      if(q->wait){q->wait--;continue;}
      while(guard--){u32 a=cv32(q->off+q->step*4);u8 c[4];int op;p32(c,a);op=c[0];
        if(op<0xf0){int w=-1;
          if(op>=0x7f&&op<0xc0){w=c[3];c[3]=0;}
          op=op>=0xc0?0xc0|((op+q->tr)&63):(op+q->tr)&63; c[0]=op;cvEv(c);q->step++;
          if(w>=0){q->wait=w;break;} continue;}
        op&=15;
        if(op==0){q->pt=0xff; if(cv.cur==cv.last){cv.end=1;return;} cv.cur++;cvStep();if(cv.end)return;nx=1;break;}
        else if(op==1){if(q->loops==0){q->loops=-1;q->step++;}
          else{if(q->loops<0){q->loops=c[1]-1;if(q->loops<0)q->inf=1;}else q->loops--;q->step=g16(c+2);}}
        else if(op==2||op==8){if(op==8){q->soff=q->off;q->sstep=q->step;}q->off=cv32(cv.pt+(c[1]&127)*4);q->step=g16(c+2);}
        else if(op==9){q->off=q->soff;q->step=q->sstep+1;}
        else if(op==3){q->wait=c[1];q->step++;break;}
        else if(op==4||op==14){q->pt=0xff;break;}
        else{if(op>=5&&op<=7)cvEv(c);q->step++;}
      }
      if(guard<0){q->wait=0;if(!q->inf)q->pt=0xff;}
    }
    if(!nx)break;
  }while(--again);
  if(!act)cv.end=1;
}
static u32 cvTick,cvG,cvTot,cvLastEv; static int cvPass,cvRowT;
static Cell cvB[TRACKS][ROWS]; static int cvPos,cvUsed[2];
static int gcd(u32 a,u32 b){while(b){u32 t=a%b;a=b;b=t;}return a;}
static void cvEvent(const u8*c){
  int op=c[0],v=voOf(c[2]),r; Cell*x;
  if(cvPass==0){cvG=gcd(cvTick,cvG);cvLastEv=cvTick;return;}
  if(v<0){cv.lost++;return;}
  r=(cvTick/cvRowT)%ROWS; x=&cvB[v][r];
  if(op<0xc0){x->note=op+1;x->ins=(c[1]&127)+1;if(x->ins>=NINS)x->ins=NINS-1;x->vol=(c[2]>>4)+1;
    if(c[3]){x->fx=0xe;x->par=c[3];}else x->fx=x->par=0;}
  else if(op<0xf0){int s=c[3]/(c[1]?c[1]:1);x->note=(op&63)+1;x->vol=0;x->ins=0;x->fx=3;x->par=s<1?1:s;}
  else if(op==0xf5||op==0xfe){if(!x->note)x->note=NOTEOFF;}
  else{ int fx,par;
    if(op==0xf6){int s=c[1]>>1,d=(s8)c[3];if(d<0)d=-d;fx=4;par=(s>15?15:s)<<4|(d>15?15:d);}
    else{int s=c[1]*2/((c[2]>>4)+2);if(s<1)s=1;if(s>15)s=15;
      if(c[3]==0){fx=0xa;par=s;}else if(c[3]>=64){fx=0xa;par=s<<4;}else{fx=0xc;par=c[3];}}
    if(x->note&&x->note!=NOTEOFF&&cvRowT<3&&r<ROWS-1)x++;
    if(x->fx)cv.lost++;else{x->fx=fx;x->par=par;}
  }
}
static int sameCol(const Cell*a,const Cell*b){const u8*x=(const u8*)a,*y=(const u8*)b;int i;for(i=0;i<(int)sizeof(Cell)*ROWS;i++)if(x[i]!=y[i])return 0;return 1;}
static int cvFlush(void){               /* fertige Position ablegen */
  int t,i,k; if(cvPos>=NPOS)return 0;
  for(t=0;t<NT;t++){k=-1;
    for(i=0;i<ROWS;i++)if(cvB[t][i].note||cvB[t][i].fx)break;
    if(i==ROWS)k=BLANK;
    else{for(i=0;i<cvUsed[0];i++)if(sameCol(cells[i],cvB[t])){k=i;break;}
      if(k<0){if(cvUsed[0]>=BLANK)return 0;k=cvUsed[0]++;mcpy(cells[k],cvB[t],sizeof cvB[t]);}}
    song.ord[cvPos][t]=k;song.trn[cvPos][t]=0;}
  cvPos++;mset(cvB,0,sizeof cvB);return 1;
}
static void cvInit(int song_){
  cv.first=g16(cv.f+0x100+song_*2);cv.last=g16(cv.f+0x140+song_*2);cv.speed=g16(cv.f+0x180+song_*2);if(cv.speed>15)cv.speed=0;
  cv.cur=cv.first;cv.loops=-1;cv.end=cv.lost=0;mset(cv.t,0,sizeof cv.t);{int i;for(i=0;i<8;i++)cv.t[i].pt=0xff;}mset(cvSeen,0,sizeof cvSeen);cvTick=0;cvStep();
}
/* smplLen: Groesse der smpl-Datei. 1 = ok, 2 = gekuerzt, 0 = nicht lesbar */
static int convert(const u8*f,u32 n,u32 smplLen){
  int i,k,res=1; u32 o1,o2,o3,max;
  cv.f=f;cv.n=n;o1=g32(f+0x1d0);o2=g32(f+0x1d4);o3=g32(f+0x1d8);
  if(!(o1|o2|o3)){o1=0x800;o2=0x400;o3=0x600;}
  if(o1+16>n||o2+4>n||o3+4>n)return 0;
  cv.tt=o1;cv.pt=o2;cv.mt=o3;cv.v7=0;
  cvEv=cvEvent;cvPass=0;cvG=0;cvLastEv=0;cvInit(0);
  if(cv.first>cv.last||cv.first>511)return 0;
  max=3000UL*50; while(!cv.end&&cvTick<max){cvRun();if(cv.end)break;cvTick+=cv.speed+1;}
  cvTot=cvTick; if(!cvTot)return 0;
  cvG=gcd(cvTot,cvG);if(!cvG)cvG=1;
  for(k=cvG;k>31;){int d=2;while(k%d)d++;k/=d;}
  while((cvTot+k-1)/k>(u32)NPOS*ROWS){k++;} if(k>31)k=31;
  i=cv.v7; songClear();insClear();song.v7=i;
  mset(song.name,0,24);{int a=0;for(i=0;i<20;i++){int c=f[16+i];if(c<32||c>126)break;song.name[i]=c;if(c!=' ')a=i+1;}song.name[a]=0;if(!a)mcpy(song.name,"import",7);}
  i=g16(f+0x180);song.speed=k;if(i>15){i=(k*125+i/2)/i;song.speed=i<1?1:i>31?31:i;}   /* BPM-Songs auf 50 Hz umrechnen */
  cvRowT=k;cvPass=1;cvPos=0;cvUsed[0]=0;mset(cvB,0,sizeof cvB);cvInit(0);
  while(!cv.end&&cvTick<cvTot){
    while(cvTick/k/ROWS>(u32)cvPos)if(!cvFlush()){res=2;goto full;}
    cvRun();if(cv.end)break;cvTick+=cv.speed+1;}
  while((u32)cvPos*ROWS*k<cvTot)if(!cvFlush()){res=2;goto full;}
  {u32 rest=((cvTot+k-1)/k)%ROWS;if(rest)song.plen[cvPos-1]=rest;}
full:
  song.len=cvPos?cvPos:1;
  poolLen=smplLen&~1;
  for(i=0;i<NINS-1;i++){u32 a=cv32(cv.mt+i*4),e=n;int c,s;
    if(a<0x200||a+4>n||(a&1))continue;
    for(s=0;s<128;s++){u32 z=cv32(cv.mt+s*4);if(z>a&&z<e)e=z;z=cv32(cv.pt+s*4);if(z>a&&z<e)e=z;}
    if(cv.tt>a&&cv.tt<e)e=cv.tt; if(cv.pt>a&&cv.pt<e)e=cv.pt; if(cv.mt>a&&cv.mt<e)e=cv.mt;
    c=(e-a)/4; if(c>MSTEPS){c=MSTEPS;}
    if(c<1)continue;
    for(s=0;s<c;s++){u32 w=cv32(a+s*4);int op=(w>>24)&0x3f;
      if(op==6||op==0x15||op==0x21)w=(w&0xff00ffff)|((((w>>16)+1)&127)<<16);
      p32(mrel[i+1]+s*4,(w&0xffffff)|((u32)op<<24));}
    if(!g32(mrel[i+1]+(c-1)*4))p32(mrel[i+1]+(c-1)*4,0x07000000);
    {static const char t[]="Makro 00";Ins*q=&ins[i+1];mcpy(q->name,t,9);q->name[6]="0123456789ABCDEF"[i>>4];q->name[7]="0123456789ABCDEF"[i&15];q->own=q->pool=1;}
  }
  return res;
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
