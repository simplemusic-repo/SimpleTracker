/* Simple Tracker - Kern: Datenmodell, TFMX-Makroplayer, Export/Import.
   Laeuft auf dem Amiga (AMIGA definiert) und im Testprogramm auf dem PC. */
typedef unsigned char u8; typedef signed char s8;
typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32;

#define TRACKS 8              /* hoechstens; aktiv sind NT (4, 7 oder 8) */
#define NTP    255             /* Part-Inhalte zu je hoechstens PROWS Zeilen */
#define NONE   255
#define NPART  400
#define MAXROWS (NPOS*ROWS)
#define ROWS   64
#define PROWS  256             /* laengster Part */
#define NINS   128             /* 1..127 */
#define NPOS   128
#define NOTEOFF 255
#define MSTEPS 96
#define NOTEMAX 64
#define NFX 8                   /* 7 = leicht verstimmt, fuer breites Stereo */
#define NCHD 10
#define NOWN 12                 /* eigene Akkorde je Song */
#define NREC 120

typedef struct { u8 note,ins,vol,fx,par,pad; } Cell;   /* vol 0=leer, 1..16 */
typedef struct {
  char name[22];
  u32 len,ls,ll;               /* Bytes, gerade; ll=0: kein Loop */
  u8 vol; s8 trans; s8 fine;
  u8 decS,decT,rel,vDel,vSpd,vDep;
  u8 env,atk,dcy,sus,rls;      /* env=1: ADSR (Zeiten in 1/50 s, sus 0-64) statt decS/decT/rel */
  u8 own;                      /* 1 = eigenes Makro (mrel), 0 = automatisch */
  u8 pool;                     /* 1 = Adressen beziehen sich auf den gemeinsamen Samplepool */
  s8 *data;
} Ins;

/* Part: st = Startzeile im Song, zeigt cells[tp][off .. off+len-1]. Spaeter im Feld = liegt oben. */
#define PNAME 12
typedef struct {u16 st,len,off;u8 trk,tp;s8 trn;u8 ins;char name[PNAME];u8 tp2,grp,mk;} Part;   /* grp: gleiche Zahl = verknuepfte Kopien (gemeinsamer Inhalt auch beim Bearbeiten), 0 = eigenstaendig; mk: ausgewaehlt */
                                          /* tp2: zweite Stimme einer Drumspur, NONE = keine */
#define KIT 16                  /* Zeilen im Drum-Editor */
typedef struct {u8 on,time,vol,rep;} Dly;                  /* Delay je Spur: Zeilen, Prozent je Echo, Wiederholungen */
typedef struct {u8 src,dep,len;} Pump;                   /* Pumpen: bei jeder Note von Instrument src wird die Spur um dep/64 leiser und kommt in len Zeilen zurueck */
        /* ins: eigenes Instrument, 0 = wie Spur */
typedef struct {
  char name[24];
  u8 pend;                                   /* 1 = Noten enden spaetestens mit ihrem Part; 0 bei umgesetzten MODs, dort klingen sie ueber die Patterngrenze */
  u8 bpm;                                    /* Takt des Players wie Fxx im MOD: 125 = 50 Hz */
  u8 speed; u8 mode;                         /* 0: 4 Spuren, 1: 7 Spuren TFMX, 2: 8 Spuren MOD */
  u16 rows,np;                               /* Songlaenge in Zeilen, Anzahl Parts */
  u8 tins[TRACKS];                           /* Instrument der Spur, 0 = je Note */
  u8 drum[TRACKS];                           /* 0 normal, 1 oder 2 = Drumspur mit so vielen Stimmen (die zweite belegt die naechste Spur) */
  struct {u8 ins,note;} kit[KIT];
  Dly dly[TRACKS];
  /* Mischpult: 64 = volle Lautstaerke; led 0 = wie vorgefunden, 1 = an, 2 = aus; ch = Amiga-Kanal der Spur (nur bei 4 Spuren) */
  u8 mast,led,ch[4],mix[TRACKS],tflt[TRACKS];
  Pump pump[TRACKS];
  s8 ttrn[TRACKS],toff[TRACKS];              /* Transponierung in Halbtoenen, Versatz in Takten des Players */
  u8 swing;                                  /* Takte, +16 = auf Achtel statt Sechzehntel */
  u8 tfx[TRACKS],chd[NOWN][3];               /* Effekt der Spur; eigene Akkorde: Bit i = Halbton i+1 ueber dem Grundton */
  Part part[NPART];
} Song;

static Song song;
static Cell cells[NTP][PROWS];
static Ins ins[NINS];
/* Einstellungen des SID-Baukastens, damit ein Klang spaeter noch verstellbar ist. fen 100 = kein Filterverlauf; ftm, dur in 1/50 s, dur 0 = endlos */
typedef struct {u8 on,wave,pw,pwd,pwr,osc2,arp,flt,cut,res,fen,ftm,drop,dur,sp,atk,okt;} Sid;
static Sid sid[NINS];
static u8 macros[NINS][MSTEPS*4];            /* spielfertig, absolute Adressen */
static u8 mrel[NINS][MSTEPS*4];              /* eigene Makros, Adressen relativ zum Sample */
static s8*pool; static u32 poolLen;
#define NT (song.mode==0?4:song.mode==1?7:8)
#define MIX (song.mode!=0)          /* Stimmen ab 3 werden gemischt */
/* TFMX-Kanalnummer <-> Stimme: bei 7 Stimmen liegen 4..7 auf dem gemischten Kanal */
static int chOf(int t){return song.mode==0&&t<4?song.ch[t]:song.mode==1&&t>2?t+1:t;}
static int voOf(int c){c&=7;if(song.mode==0){int v;c&=3;for(v=0;v<3&&song.ch[v]!=c;)v++;return v;}if(song.mode==2)return c;return c<3?c:c==3?-1:c-1;}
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

/* angezeigte BPM und zurueck. Andere Speed-Werte als 6 bleiben erhalten, solange der Takt reicht. */
static int bpmGet(void){if(!song.speed)return 120;return (song.bpm*12+song.speed)/(song.speed*2);}
static void bpmSet(int v){int s=song.speed,d,k;v=v<32?32:v>255?255:v;
  for(d=0;d<32;d++)for(k=0;k<2;k++){int x=k?s+d:s-d,b;if(x<1||x>31)continue;b=(v*x+3)/6;if(b<32||b>255||(x!=6&&(b*12+x)/(x*2)!=v))continue;song.speed=x;song.bpm=b;return;}
  song.speed=6;song.bpm=v;}

/* ---- Parts ---- */
static u16 pidx[NPART],pfrom[TRACKS+1];      /* Parts nach Spur sortiert, unten zuerst */
static void reindex(void){int t,i,n=0;for(t=0;t<TRACKS;t++){pfrom[t]=n;for(i=0;i<song.np;i++)if(song.part[i].trk==t)pidx[n++]=i;}pfrom[TRACKS]=n;}
static int cellFull(const Cell*c){return c->note||c->fx||c->par||c->ins||c->vol;}
static u8 vB[NINS],vT[NINS],insCh[NINS];           /* gefilterte Varianten: Vorlage und Filter (flt.c); insCh = Instrument geaendert */
/* Rezepte: f Filter, x Effekt, c Akkord. 1 bis 5 sind die reinen Filter wie in aelteren Songs */
typedef struct {u8 f,x,c;} Rec; static Rec rec[NREC]={{0},{1},{2},{3},{4},{5}}; static int nRec=6;
static int recGet(int f,int x,int c,int mk){int i;for(i=0;i<nRec;i++)if(rec[i].f==f&&rec[i].x==x&&rec[i].c==c)return i;if(!mk||nRec>=NREC)return -1;rec[nRec].f=f;rec[nRec].x=x;rec[nRec].c=c;return nRec++;}
static const u32 chM[NCHD]={1,0x91,0x89,0x491,0x489,0x891,0xa1,0x49,0x81,0x1001};
static int bI(int i){return i<NINS&&vB[i]?vB[i]:i;}
/* Variante von Instrument i mit Rezept f, 0 = (noch) keine */
static int vFind(int i,int f){int s;for(s=1;s<NINS;s++)if(vB[s]==i&&vT[s]==f)return ins[s].len?s:0;return 0;}
/* Instrument i, wie es auf Spur t mit deren Filter und Effekt klingt */
static int trkRec(int i,int t,int mk){const Rec*r=&rec[vB[i]?vT[i]:0];return recGet(r->f?r->f:song.tflt[t],r->x?r->x:song.tfx[t],r->c,mk);}
static int trkVar(int i,int t){int k,s;if(!song.tflt[t]&&!song.tfx[t])return i;k=trkRec(i,t,0);s=k>0?vFind(bI(i),k):0;return s?s:i;}
static int slave(int t){return t>0&&song.drum[t-1]==2;}             /* Spur gehoert als zweite Stimme zur Drumspur davor */
static int mst(int t){return slave(t)?t-1:t;}
static int dV(int t){return !song.drum[t]?0:song.drum[t]==2&&t+1<NT?2:1;}
static Cell*vCell(const Part*p,int t,int r){Cell*a=&cells[p->tp][p->off+r],*b=p->tp2!=NONE?&cells[p->tp2][p->off+r]:0;
  if(t!=p->trk)return b;
  return b&&dV(t)==1&&!a->note&&b->note?b:a;}
/* sichtbare Zelle an einer Songzeile: oberster Part mit Inhalt; *pp = dieser Part, sonst der oberste ueberdeckende */
static Cell*findCell(int abs,int t,int*pp){
  int i,top=-1,m=mst(t);
  for(i=pfrom[m+1]-1;i>=(int)pfrom[m];i--){Part*p=&song.part[pidx[i]];int r=abs-p->st;
    if(r<0||r>=p->len)continue;
    {Cell*c=vCell(p,t,r);if(c&&cellFull(c)){if(pp)*pp=pidx[i];return c;}}
    if(top<0)top=pidx[i];}
  if(pp)*pp=top; return 0;
}
static void cellRaw(int abs,int t,Cell*o){
  int k;Cell*c=findCell(abs,t,&k);
  if(!c){mset(o,0,sizeof*o);return;}
  *o=*c; if(o->note&&o->note!=NOTEOFF){int i=song.drum[mst(t)]?0:song.part[k].ins?song.part[k].ins:song.tins[t],b=o->ins<NINS?vB[o->ins]:0;if(i){if(b!=i||!ins[o->ins].len)o->ins=i;}else if(b&&!ins[o->ins].len)o->ins=b;}
  if(o->note&&o->note!=NOTEOFF&&o->ins<NINS)o->ins=trkVar(o->ins,mst(t));
  if(o->note&&o->note!=NOTEOFF&&(song.part[k].trn||song.ttrn[mst(t)])){int n=o->note+song.part[k].trn+(song.drum[mst(t)]?0:song.ttrn[mst(t)]);while(n<1)n+=12;while(n>NOTEMAX)n-=12;o->note=n;}
}
/* ---- Delay: Echos entstehen beim Lesen der Zeile, im Part stehen sie nicht ---- */
#define DNEAR 12
#define DBACK 64
typedef struct {int n,t;Part*p[DNEAR];} Near;                     /* Parts in der Naehe, oben zuerst */
static void nearBy(Near*q,int t,int lo,int hi){int i,m=mst(t);q->n=0;q->t=t;for(i=pfrom[m+1]-1;i>=(int)pfrom[m]&&q->n<DNEAR;i--){Part*p=&song.part[pidx[i]];if(p->st<=hi&&p->st+p->len>lo)q->p[q->n++]=p;}}
static Cell*nearCell(const Near*q,int a){int i;for(i=0;i<q->n;i++){Part*p=q->p[i];int r=a-p->st;if(r>=0&&r<p->len){Cell*c=vCell(p,q->t,r);if(c&&cellFull(c))return c;}}return 0;}
/* klingt bei a eine gesetzte Note? Startzeile oder -1; *one = ohne sichtbares Ende (Schlagzeug, Sample ohne Schleife) */
static int noteIn(const Near*q,int a,int*one){int s,e;Cell*c,x;
  for(s=a;s>=0&&s>a-DBACK;s--)if((c=nearCell(q,s))&&c->note)break;
  if(s<0||s<=a-DBACK||c->note==NOTEOFF)return -1;
  *one=1;if(song.drum[mst(q->t)])return s==a?s:-1;
  for(e=a+1;e<a+DBACK;e++)if((c=nearCell(q,e))&&c->note){if(c->note==NOTEOFF)*one=0;break;}
  if(*one){cellRaw(s,q->t,&x);if(x.ins<NINS&&ins[x.ins].ll){int i,pe=0,cov=0;*one=0;for(i=0;i<q->n&&!pe;i++){Part*p=q->p[i];int r=s-p->st;if(r>=0&&r<p->len&&vCell(p,q->t,r)==c)pe=p->st+p->len;}
      if(a>=pe){for(i=0;i<q->n;i++)if(q->p[i]->st<=pe&&q->p[i]->st+q->p[i]->len>pe)cov=1;if(song.pend||!cov)return -1;}}}
  return *one&&s!=a?-1:s;}
static int echoVol(int v,int fb,int k){v=(v?v:16)*256;while(k--)v=v*fb/100;return (v+128)>>8;}
/* was bei a klingt: k-tes Echo (0 = gesetzte Note) der Note ab *s, -1 = nichts */
static int echoAt(const Near*q,const Dly*d,int a,int*s,int*one){int k,r;
  for(k=0;k<=d->rep;k++){r=a-k*d->time;if(r<0)break;if((r=noteIn(q,r,one))<0)continue;*s=r;if(k){Cell*c=nearCell(q,r);if(echoVol(c->vol,d->vol,k)<1)continue;}return k;}
  return -1;}
/* Endet bei abs der Part, dessen letzte Note noch klingt? Nur bei Samples mit Schleife, die anderen hoeren von selbst auf */
static int endAt(int abs,int t){int a=abs?abs:song.rows,i,m=mst(t),r,bs=-1,be=0,hit=0;Cell x;
  for(i=pfrom[m];i<(int)pfrom[m+1];i++){const Part*p=&song.part[pidx[i]];if(p->st+p->len==a)hit=1;if(!song.pend&&p->st<=abs&&p->st+p->len>abs)return 0;}
  if(!hit)return 0;
  for(i=pfrom[m];i<(int)pfrom[m+1];i++){Part*p=&song.part[pidx[i]];if(p->st>=a)continue;r=p->st+p->len;r=(r<a?r:a)-1-p->st;for(;r>=0&&p->st+r>=bs;r--){const Cell*c=vCell(p,t,r);if(c&&c->note){bs=p->st+r;be=c->note==NOTEOFF?-1:p->st+p->len;break;}}}
  if(bs<0||be!=a)return 0;cellRaw(bs,t,&x);return x.note&&x.note!=NOTEOFF&&x.ins<NINS&&ins[x.ins].ll!=0;}
static void cellAt(int abs,int t,Cell*o){const Dly*d=&song.dly[mst(t)];Near q;int k,s,one,k1,s1,one1;Cell x;
  cellRaw(abs,t,o);if(!o->note&&endAt(abs,t))o->note=NOTEOFF;if(!d->on||(o->note&&o->note!=NOTEOFF))return;
  nearBy(&q,t,abs-1-d->rep*d->time-DBACK,abs+DBACK);if(!q.n)return;
  k=echoAt(&q,d,abs,&s,&one);if(!k)return;
  if(k>0&&abs-k*d->time==s){cellRaw(s,t,&x);o->note=x.note;o->ins=x.ins;o->vol=echoVol(x.vol,d->vol,k);if(o->vol>16)o->vol=16;if(x.fx==14&&!o->fx){o->fx=14;o->par=x.par;}return;}
  if(o->note||!abs)return;
  k1=echoAt(&q,d,abs-1,&s1,&one1);if(k1>0&&!one1&&(k<0||k!=k1||s!=s1)){int r;for(r=s1+k1*d->time;r<abs;r++){Cell*c=nearCell(&q,r);if(c&&c->note&&c->note!=NOTEOFF)return;}o->note=NOTEOFF;}}
static int tpEmpty(int tp){int r;for(r=0;r<PROWS;r++)if(cellFull(&cells[tp][r]))return 0;return 1;}
static int tpLen(int tp){int r=PROWS;while(r>0&&!cellFull(&cells[tp][r-1]))r--;return r;}        /* benutzte Zeilen */
static int tpHold=-1;              /* gerade in Arbeit, gilt als belegt */
static int tpUsed(int tp){int i;if(tp==tpHold)return 1;for(i=0;i<song.np;i++)if(song.part[i].tp==tp||song.part[i].tp2==tp)return 1;return 0;}
static int freeTp(void){int i;for(i=0;i<NTP;i++)if(!tpUsed(i)&&tpEmpty(i))return i;return NONE;}
static int addPart(int st,int len,int off,int trk,int tp,int trn){
  Part*p;if(song.np>=NPART)return -1;p=&song.part[song.np];p->st=st;p->len=len;p->off=off;p->trk=trk;p->tp=tp;p->trn=trn;p->ins=0;p->tp2=NONE;p->grp=p->mk=0;mset(p->name,0,PNAME);return song.np++;}
/* Kopie eines Parts an anderer Stelle: Instrument und Name mitnehmen */
static void likePart(int i,const Part*q){song.part[i].ins=q->ins;song.part[i].tp2=q->tp2;mcpy(song.part[i].name,q->name,PNAME);}
/* Verknuepfte Kopien haben immer denselben Inhalt; passt das nicht mehr, loest sich die Verknuepfung */
static void grpFix(void){int i,k;for(i=1;i<song.np;i++)if(song.part[i].grp)for(k=0;k<i;k++)if(song.part[k].grp==song.part[i].grp){if(song.part[k].tp!=song.part[i].tp)song.part[i].grp=0;break;}}
static void delPart(int i){for(;i<song.np-1;i++)song.part[i]=song.part[i+1];song.np--;}
static int topPart(int i){Part p=song.part[i];delPart(i);song.part[song.np++]=p;return song.np-1;}

/* ---- Instrument -> TFMX-Makro ---- */
static int mk(u8*o,int n,u32 c,u32 arg){p32(o+n*4,(c<<24)|(arg&0xffffff));return n+1;}
/* Huellkurve um d Schritte in t Takten nach z. Das Envelope-Kommando wirkt alle cnt+1 Takte, cnt mindestens 1. */
static u32 envArg(int d,int t,int z){int p,k;if(d<1)d=1;p=t/d;if(p<2)p=2;if(p>255)p=255;k=t/p;if(k<1)k=1;k=(d+k-1)/k;return ((u32)(k>64?64:k)<<16)|((u32)(p-1)<<8)|z;}
/* je Anschlagstaerke-Stufe (8) ein Zweig: SplitVol verteilt, Cont fuehrt wieder zusammen. atk: Lautstaerke erst auf 0 */
static int genLev(u8*o,int n,int num,int av,int atk,int t,int sus){
  int k,s=n,b=n+7,w=atk?3:2,e=b+8*w;
  for(k=7;k>0;k--)n=mk(o,n,0x1d,((u32)(av+3*(2*k-1)+1)<<16)|(b+(7-k)*w));     /* lauter als die Stufe darunter -> Zweig */
  (void)s;
  for(k=7;k>=0;k--){int p=av+3*(2*k+1),q=p*sus/64;
    if(atk){n=mk(o,n,0x0e,0);n=mk(o,n,0x0f,envArg(p,t,p));}else n=mk(o,n,0x0f,envArg(p-q,t,q));
    n=mk(o,n,6,((u32)num<<16)|e);}
  return n;}
static int genAdsr(int num,const Ins*i,u32 base,int av,u8*o){
  int n=0,top=av+45;
  n=mk(o,n,0,0x010000);n=mk(o,n,2,base);n=mk(o,n,3,(i->len>>1)&0xffff);
  n=mk(o,n,8,((u32)(u8)i->trans<<16)|(u16)(s16)i->fine);
  n=mk(o,n,0x0d,av);
  if(i->atk)n=genLev(o,n,num,av,1,i->atk,64);
  n=mk(o,n,1,0);n=mk(o,n,4,0);
  if(i->ll){n=mk(o,n,2,base+i->ls);n=mk(o,n,3,i->ll>>1);}else n=mk(o,n,0x19,0);
  if(i->sus<64){if(i->atk)n=mk(o,n,4,i->atk+2);n=genLev(o,n,num,av,0,i->dcy,i->sus);}
  if(i->vSpd&&i->vDep){if(i->vDel)n=mk(o,n,4,i->vDel);n=mk(o,n,0x0c,((u32)(u8)(i->vSpd*2)<<16)|i->vDep);}
  n=mk(o,n,0x14,0);                                  /* Sustain 0: losgelassen wird mitten im Abklingen, also von voller Lautstaerke aus rechnen */
  n=mk(o,n,0x0f,envArg(i->sus&&i->sus<64?top*i->sus/64:top,i->rls,0));
  if(i->rls)n=mk(o,n,4,i->rls+3);
  return mk(o,n,7,0);
}
static int genMacro(int num,u32 base,u32 pbase,u8*o){
  const Ins*i=&ins[num]; int n=0,av=i->vol>45?i->vol-45:0;
  if(i->own){const u8*q=mrel[num];u32 b=i->pool?pbase:base;int last=MSTEPS;
    while(last>1&&!g32(q+(last-1)*4))last--;
    for(n=0;n<last;n++){u32 c=g32(q+n*4),a=c&0xffffff;c>>=24;if(c==2||c==0x22)a+=b;p32(o+n*4,(c<<24)|(a&0xffffff));}
    if(n<MSTEPS&&o[(n-1)*4]!=7)n=mk(o,n,7,0);
    return n;}
  if(!i->len){n=mk(o,n,4,0);return mk(o,n,7,0);}
  if(i->env)return genAdsr(num,i,base,av,o);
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
static volatile u16 plAbs; static u16 plLo,plHi; static u8 plTick; static u8 sim; /* sim: rechnen ohne Ton */ static volatile u8 rowFlag;
static volatile u8 mute;
static u8 vuPeak[TRACKS];
/* Mischpult: Verstaerkung je Spur, 64 = unveraendert */
static u8 pmp[TRACKS];              /* Takte seit dem letzten Ausloeser des Pumpens + 1, 0 = ruht */
static int tGain(int t){return (song.mix[mst(t)]*song.mast+32)>>6;}
static int pGain(int t,int k){const Pump*p=&song.pump[mst(t)];int L=p->len*song.speed;if(!p->src||!k||k>=L)return 64;return 64-p->dep*(L-k)/L;}
static int gain(int t){int g=tGain(t),p=pmp[mst(t)];return p?(g*pGain(t,p)+32)>>6:g;}
static void pmpHit(int t,int i){int k;i=bI(i);if(i)for(k=0;k<NT;k++)if(song.pump[k].src==i&&k!=mst(t))pmp[k]=1;}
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
static int lpOn,lpA,lpB;          /* Loop-Bereich in Songzeilen */
static int skA=-1,skT;             /* gerade live eingespielt: diese Zeile klingt schon */
static u8 sqN[TRACKS];              /* zaehlt die Noten, die der Song auf einer Stimme spielt */
/* Versatz der Spur plus Swing fuer diese Zeile, in Takten */
static int rowOff(int t,int a){int o=song.toff[mst(t)],w=song.swing&15,S=song.speed-1;if(w){if(!(song.swing&16)){if(a&1)o+=w;}else if((a&3)==2)o+=w;else if((a&3)==3)o+=w/2;}return o<-S?-S:o>S?S:o;}
static int offAny(void){int t;if(song.swing&15)return 1;for(t=0;t<NT;t++)if(song.toff[t])return 1;return 0;}
static int plPrev=-1;              /* Zeile davor, -1 = gerade gestartet */
static int plNext(int a){a++;if(lpOn&&playing==1&&!sim&&a==(lpB<song.rows?lpB:song.rows))return lpA;return a>=plHi?plLo:a;}
static void seqCell(int a,int t,int post){
  int k,n; u8 b[16];
  {
    if(mute&(1<<t))return;
    if(a==skA&&t==skT){if(post||song.speed<3)skA=-1;return;}
    Cell c;cellAt(a,t,&c);
    n=rowCmds(&c,t,b,post);
    for(k=0;k<n;k++){patCmd(b+k*4);if(b[k*4]<0xc0){sqN[t]++;pmpHit(t,c.ins);}}
  }
}
static void seqRow(int post){int t;for(t=0;t<NT;t++)seqCell(plAbs,t,post);}
static void seqTick(void){
  if(!playing)return;
  if(plTick==0)rowFlag=1;
  if(!offAny()){if(plTick==0)seqRow(0);if(plTick==2||(plTick==0&&song.speed<3))seqRow(1);}
  else{int t,k,p,S=song.speed,r[3],pt=S<3?0:2;r[0]=plPrev;r[1]=plAbs;r[2]=plNext(plAbs);
    for(t=0;t<NT;t++)for(p=0;p<2;p++)for(k=0;k<3;k++)if(r[k]>=0){int o=rowOff(t,r[k]);if(k==1&&plPrev<0&&o<0)o=0;if((k-1)*S+o+(p?pt:0)==plTick)seqCell(r[k],t,p);}}
  if(++plTick>=song.speed){
    plTick=0; plPrev=plAbs; ++plAbs;if(lpOn&&playing==1&&!sim&&(int)plAbs==(lpB<song.rows?lpB:song.rows)){int v;plAbs=lpA;for(v=0;v<NT;v++)if(vo[v].ln>1)vo[v].keyUp=1;}else if(plAbs>=plHi)plAbs=plLo;      /* Loop greift erst an seinem Ende */
  }
}
static void playerTick(void){
  int v;
  onNow=0;
  if(offLater){hwOff(offLater);offLater=0;}
  for(v=0;v<NT;v++){macroRun(v);modulate(v);hwPV(v,vo[v].out,((vo[v].vol>64?64:vo[v].vol)*gain(v)+32)>>6);
    if(vuPeak[v])vuPeak[v]-=vuPeak[v]>2?2:vuPeak[v];}
  for(v=0;v<NT;v++)if(pmp[v]&&++pmp[v]>250)pmp[v]=0;
  seqTick();
  if(onNow)hwOn(onNow);
}
static void playerReset(void){
  int v; plPrev=-1;mset(pmp,0,sizeof pmp);mset(vo,0,sizeof vo); offLater=onNow=0; hwOff(255);
  for(v=0;v<TRACKS;v++){vo[v].keyUp=1;vo[v].dmaW=-1;vo[v].mac=macros[0];vuPeak[v]=0;}
}

/* ---- Song ---- */
static void songClear(void){mset(&song,0,sizeof song);mset(cells,0,sizeof cells);mcpy(song.name,"untitled",9);song.speed=6;song.bpm=125;song.rows=ROWS;song.mast=64;{int i;for(i=0;i<4;i++)song.ch[i]=i;for(i=0;i<TRACKS;i++){song.mix[i]=64;song.pump[i].dep=42;song.pump[i].len=3;}}reindex();}

/* ---- TFMX-Export ---- */
typedef struct {u8*o;u32 n;} Out;         /* o==0: nur zaehlen */
static void e32(Out*w,u32 v){if(w->o)p32(w->o+w->n,v);w->n+=4;}
static void eb(Out*w,const void*s,u32 n){if(w->o)mcpy(w->o+w->n,s,n);w->n+=n;}
static void eWait(Out*w,int ticks){ while(ticks>0){int k=ticks>256?256:ticks; e32(w,0xf3000000|((u32)(k-1)<<16)); ticks-=k;} }
static void ePattern(Out*w,const Cell*col,int ch,int len){
  int r,k,n,gap=0; u8 b[16];
  if(offAny()){int T=0,E=len*song.speed,p,z;for(r=0;r<len;r++){int o=rowOff(ch,r+(song.toff[mst(ch)]<0));if(o<0)o+=song.speed;else if(song.toff[mst(ch)]<0)o=song.speed-1;if(col[r].pad)o=0;
      for(p=0;p<2;p++){n=rowCmds(&col[r],ch,b,p);if(!n)continue;z=r*song.speed+o+(p&&song.speed>2?2:0);if(z>E)z=E;if(z>T){eWait(w,z-T);T=z;}eb(w,b,n*4);}}
    eWait(w,E-T);e32(w,0xf0000000);return;}
  for(r=0;r<len;r++){
    int np; const Cell*c=&col[r];
    n=rowCmds(c,ch,b,0); np=0;
    if(n){eWait(w,gap);gap=0;eb(w,b,n*4);}
    { u8 q[16]; np=rowCmds(c,ch,q,1);
      if(np){ int d=song.speed<3?0:2; eWait(w,gap+d);gap=-d; eb(w,q,np*4);} }
    (void)k; gap+=song.speed;
  }
  eWait(w,gap); e32(w,0xf0000000);
}
static Cell uc[128][ROWS]; static u16 ukey[128]; static u8 mpt[NPOS][TRACKS];  /* verschiedene Spalten */
static int colSame(const Cell*a,const Cell*b,int L){for(;L--;a++,b++)if(a->pad!=b->pad||a->note!=b->note||a->ins!=b->ins||a->vol!=b->vol||a->fx!=b->fx||a->par!=b->par)return 0;return 1;}
/* TFMX kennt kein Mischpult. Beim Speichern bekommt ein leiser gestelltes Instrument deshalb ein zweites, leiseres Makro,
   das Pumpen wird zu Lautstaerkebefehlen. Im Song selbst bleiben die Regler, wie sie sind (Anhang MIXR). */
static int mxOn,mxLi; static u8 mxI[NINS],mxG[NINS],mxBase[TRACKS],mxLow[TRACKS],mxTr[MAXROWS];
static int mxSlot(int i,int g){int s;if(i<1||i>mxLi||ins[i].own||!ins[i].len)return 0;for(s=mxLi+1;s<NINS&&mxI[s];s++)if(mxI[s]==i&&mxG[s]==g)return s;
  if(s>=NINS)return 0;mxI[s]=i;mxG[s]=g;ins[s]=ins[i];ins[s].vol=(ins[i].vol*g+32)>>6;return s;}
static void mxStart(int li){int a,t,k,p=0;mxOn=1;mxLi=li;mset(mxI,0,sizeof mxI);mset(mxBase,0,sizeof mxBase);mset(mxLow,0,sizeof mxLow);mset(mxTr,0,sizeof mxTr);for(t=0;t<NT;t++)if(song.pump[t].src)p=1;
  if(p)for(a=0;a<song.rows;a++)for(t=0;t<NT;t++){Cell c;cellAt(a,t,&c);if(c.note&&c.note!=NOTEOFF&&c.fx!=3)for(k=0;k<NT;k++)if(song.pump[k].src==bI(c.ins)&&k!=mst(t))mxTr[a]|=1<<k;}}
static void mxEnd(void){int s;for(s=mxLi+1;s<NINS&&mxI[s];s++){mset(&ins[s],0,sizeof(Ins));ins[s].vol=64;}mxOn=0;}
static int volNib(const Cell*c);
static void mxCell(int abs,int t,Cell*c){int g=tGain(t),m=mst(t),p=64,d,isN=c->note&&c->note!=NOTEOFF;const Pump*q=&song.pump[m];
  if(isN&&g<64){int s=mxSlot(c->ins,g);if(s)c->ins=s;else{int v=((c->vol?c->vol:16)*g+32)>>6;c->vol=v<1?1:v;}}
  if(c->fx==0xc&&g<64)c->par=(c->par*g+32)>>6;
  if(!q->src)return;
  for(d=0;d<q->len&&d<=abs;d++)if(mxTr[abs-d]>>m&1){p=pGain(m,d*song.speed+1);break;}
  if(c->note==NOTEOFF)mxBase[t]=0;else if(isN&&c->fx!=3&&c->ins<NINS){const Ins*i=&ins[c->ins];int v=volNib(c)*3+(i->vol>45?i->vol-45:0);mxBase[t]=v>64?64:v;}
  if(c->fx==0xc&&mxBase[t])mxBase[t]=c->par;
  if(p<64){int b=mxBase[t];if(isN&&c->fx!=3){int v=((c->vol?c->vol:16)*p+32)>>6;c->vol=v<1?1:v;if(c->ins<NINS&&ins[c->ins].env&&ins[c->ins].sus<64)b=0;}if(b&&!c->fx){c->fx=0xc;c->par=(b*p+32)>>6;}mxLow[t]=b!=0;}
  else{if(mxLow[t]&&!isN&&mxBase[t]&&!c->fx){c->fx=0xc;c->par=mxBase[t];}mxLow[t]=0;}}
static int npos(void){return (song.rows+ROWS-1)/ROWS;}
static int posLen(int p){int L=song.rows-p*ROWS;return L>ROWS?ROWS:L;}
/* fuellt mpt/uc; liefert Anzahl oder -1 bei mehr als max */
static int flatten(int max){
  int p,t,i,r,n=0;
  for(p=0;p<npos();p++)for(t=0;t<NT;t++){int L=posLen(p),e=1,key;Cell*c;
    if(n>max)return -1; c=uc[n];
    for(r=0;r<ROWS;r++){int a=p*ROWS+r+(song.toff[mst(t)]<0),f=0;if(!p&&!r&&a){Cell x;cellAt(0,t,&x);if(x.note){a=0;f=1;}}if(r<L&&a<song.rows){cellAt(a,t,&c[r]);if(mxOn)mxCell(a,t,&c[r]);}else mset(&c[r],0,sizeof(Cell));c[r].pad=f;if(c[r].note||c[r].fx)e=0;}
    key=e?(L<<4)|15:(L<<4)|t;                 /* leere Spalten gelten fuer alle Spuren */
    for(i=0;i<n;i++)if(ukey[i]==key&&(e||colSame(uc[i],c,L)))break;
    if(i==n){if(n>=max)return -1;ukey[n++]=key;}
    mpt[p][t]=i;}
  return n;
}
static int lastIns(void){int i,p,r,m=0;for(i=0;i<KIT;i++)if(song.kit[i].ins>m)m=song.kit[i].ins;for(i=0;i<song.np;i++)if(song.part[i].ins>m)m=song.part[i].ins;for(i=0;i<TRACKS;i++)if(song.tins[i]>m)m=song.tins[i];for(i=m+1;i<NINS;i++)if(ins[i].len||ins[i].own||ins[i].name[0])m=i;
  for(p=0;p<NTP;p++)for(r=0;r<PROWS;r++)if(cells[p][r].ins>m&&cells[p][r].ins<NINS)m=cells[p][r].ins;return m;}
#define MIXN (7+TRACKS*8+NOWN*3)       /* mast, led, ch, mix, tflt, pump liegen im Song hintereinander */
static int mixSet(void){int t;if(song.mast!=64||song.led||song.swing)return 1;for(t=0;t<NOWN;t++)if(song.chd[t][0]|song.chd[t][1]|song.chd[t][2])return 1;for(t=0;t<TRACKS;t++)if(song.tfx[t]||song.ttrn[t]||song.toff[t]||song.mix[t]!=64||song.tflt[t]||song.pump[t].src||(t<4&&song.ch[t]!=t))return 1;return 0;}
static void mixFix(void){int t,m=0;if(song.mast>64)song.mast=64;if(song.led>2)song.led=0;for(t=0;t<4;t++)m|=1<<(song.ch[t]&31);if(m!=15)for(t=0;t<4;t++)song.ch[t]=t;
  for(t=0;t<TRACKS;t++){Pump*p=&song.pump[t];if(song.mix[t]>64)song.mix[t]=64;if(song.tflt[t]>5)song.tflt[t]=0;if(song.tfx[t]>=NFX)song.tfx[t]=0;if(p->src>=NINS)p->src=0;if(p->dep>64)p->dep=42;if(p->len<1||p->len>8)p->len=3;if(song.ttrn[t]<-24||song.ttrn[t]>24)song.ttrn[t]=0;if(song.toff[t]<-15||song.toff[t]>15)song.toff[t]=0;}if(song.swing>31)song.swing=0;}
/* Anhang "STRK" Version 3: Parts, Inhalte, Instrumente */
static void eChunk(Out*w,int li){
  u8 h[10];int i,r,mx=0,lang=0;
  for(i=0;i<song.np;i++){if(song.part[i].tp>mx)mx=song.part[i].tp;if(song.part[i].tp2!=NONE&&song.part[i].tp2>mx)mx=song.part[i].tp2;if(song.part[i].len+song.part[i].off>ROWS)lang=1;}
  for(i=0;i<=mx;i++)if(tpLen(i)>ROWS)lang=1;                 /* nur mit langen Parts das neue Format 5, sonst bleibt der Song fuer 0.8 lesbar */
  e32(w,0x5354524b);eb(w,lang?"\0\5":"\0\4",2);
  h[0]=song.speed;h[1]=song.mode;h[2]=mx;h[3]=li;eb(w,h,4);eb(w,song.name,24);e32(w,poolLen);
  p16(h,song.rows);p16(h+2,song.np);eb(w,h,4);eb(w,song.tins,TRACKS);
  for(i=0;i<song.np;i++){Part*p=&song.part[i];u8*b=h;p16(b,p->st);b+=2;if(lang){p16(b,p->len);p16(b+2,p->off);b+=4;}else{*b++=p->len;*b++=p->off;}b[0]=p->trk;b[1]=p->tp;b[2]=p->trn;b[3]=p->ins;eb(w,h,lang?10:8);}
  for(i=0;i<=mx;i++){int n=ROWS;if(lang){n=tpLen(i);p16(h,n);eb(w,h,2);}for(r=0;r<n;r++)eb(w,&cells[i][r],5);}
  for(i=1;i<=li;i++){u8 b[44];Ins*q=&ins[i];int n=0;mset(b,0,44);mcpy(b,q->name,22);
    p32(b+22,q->len);p32(b+26,q->ls);p32(b+30,q->ll);b[34]=q->vol;b[35]=q->trans;b[36]=q->fine;
    b[37]=q->decS;b[38]=q->decT;b[39]=q->rel;b[40]=q->vDel;b[41]=q->vSpd;b[42]=q->vDep;
    if(q->own){for(n=MSTEPS;n>1&&!g32(mrel[i]+(n-1)*4);)n--;b[43]=n|(q->pool?128:0);}
    eb(w,b,44);eb(w,mrel[i],n*4);}
  /* Namen der Parts haengen hinten dran, aeltere Versionen lesen darueber hinweg */
  for(i=0;i<song.np&&!song.part[i].name[0];)i++;
  if(i<song.np){e32(w,0x504e414d);for(i=0;i<song.np;i++)eb(w,song.part[i].name,PNAME);}
  for(i=1;i<=li&&!ins[i].env;)i++;                     /* ebenso die ADSR-Werte */
  if(i<=li){e32(w,0x41445352);for(i=1;i<=li;i++)eb(w,&ins[i].env,5);}
  for(i=0;i<TRACKS&&!song.drum[i]&&!song.dly[i].on;)i++;                  /* Drumspuren und Delay */
  if(i<TRACKS){e32(w,0x4452554d);eb(w,song.drum,TRACKS);eb(w,song.kit,KIT*2);eb(w,song.dly,TRACKS*4);for(i=0;i<song.np;i++)eb(w,&song.part[i].tp2,1);}
  if(song.bpm!=125||song.pend){h[0]=song.bpm;h[1]=song.pend;e32(w,0x54414b54);eb(w,h,2);}
  for(i=1,r=0;i<=li;i++)if(sid[i].on&&ins[i].len)r++;
  if(r){e32(w,0x53494453);h[0]=r;h[1]=sizeof(Sid);eb(w,h,2);for(i=1;i<=li;i++)if(sid[i].on&&ins[i].len){h[0]=i;eb(w,h,1);eb(w,&sid[i],sizeof(Sid));}}
  for(i=1,r=0;i<=li;i++)if(vB[i]&&ins[i].len)r++;                  /* gefilterte Varianten */
  if(r){e32(w,0x46494c54);h[0]=r;h[1]=3;eb(w,h,2);for(i=1;i<=li;i++)if(vB[i]&&ins[i].len){h[0]=i;h[1]=vB[i];h[2]=vT[i];eb(w,h,3);}}
  if(mixSet()){e32(w,0x4d495852);h[0]=MIXN;eb(w,h,1);eb(w,&song.mast,MIXN);}
  if(nRec>6){e32(w,0x52435054);h[0]=nRec-6;eb(w,h,1);eb(w,&rec[6],(nRec-6)*3);}                     /* Mischpult */
  {int a=0;for(i=0;i<song.np;i++)a|=song.part[i].grp;if(a){e32(w,0x4c494e4b);for(i=0;i<song.np;i++){h[0]=song.part[i].grp;eb(w,h,1);}}}      /* verknuepfte Kopien */
}
 static u8 mpt[NPOS][TRACKS];
/* liefert Groesse, 0 = mehr als 127 verschiedene Spalten */
static u32 exportMdat(u8*o){
  Out w; int mxn,p,t,i,np,nt=NT,li=lastIns(),np_=npos(),v7=song.mode==1; u32 patTab=0x400,macTab=0x600,sm,ck,np4;
  w.o=o;w.n=0;mxStart(li);np=flatten(127);if(np<0){mxEnd();return 0;}
  if(o){
    mset(o,0,0x800); mcpy(o,"TFMX-SONG ",10);
    mset(o+16,' ',240); for(i=0;song.name[i];i++)o[16+i]=song.name[i];
    mcpy(o+56,"made with Simple Tracker",24);
    for(i=1;i<32;i++){p16(o+0x100+i*2,0x1ff);p16(o+0x140+i*2,0x1ff);p16(o+0x180+i*2,5);}
    p16(o+0x100,0);p16(o+0x140,np_-1+(v7?1:0));p16(o+0x180,song.bpm==125?0:song.bpm);  /* 1 Schritt = 1 Takt; ab 16 ist der Wert ein BPM-Tempo */
  }
  w.n=0x800;
  if(v7){int x=(12500+song.bpm/2)/song.bpm-100;if(x<-32)x=-32;if(x>127)x=127;                     /* dieser Schritt setzt auch das Tempo, in Prozent der Taktlaenge */
    e32(&w,0xeffe0003);e32(&w,x&255);e32(&w,0);e32(&w,0);}   /* 7-Stimmen-Modus */
  for(p=0;p<np_;p++){
    for(t=0;t<nt;t++)if(o){o[w.n+t*2]=mpt[p][t];o[w.n+t*2+1]=0;}
    for(t=nt;t<8;t++)if(o){o[w.n+t*2]=0xff;o[w.n+t*2+1]=0;}
    w.n+=16;
  }
  for(i=0;i<np;i++){
    if(o)p32(o+patTab+i*4,w.n);
    if((ukey[i]&15)==15){eWait(&w,(ukey[i]>>4)*song.speed);e32(&w,0xf0000000);}
    else ePattern(&w,uc[i],ukey[i]&15,ukey[i]>>4);
  }
  np4=w.n; e32(&w,0xf4000000);
  if(o)for(i=np;i<128;i++)p32(o+patTab+i*4,np4);
  sm=4+poolLen;                           /* smpl: 4 Nullbytes, Pool, Samples */
  for(i=0;i<=li;i++){
    static u8 m[MSTEPS*4]; int n=genMacro(i,sm,4,m);
    if(o)p32(o+macTab+i*4,w.n);
    eb(&w,m,n*4); sm+=ins[i].len;
  }
  for(;i<NINS&&mxI[i];i++){static u8 m[MSTEPS*4];int k,n;u32 b=4+poolLen;for(k=0;k<mxI[i];k++)b+=ins[k].len;n=genMacro(i,b,4,m);if(o)p32(o+macTab+i*4,w.n);eb(&w,m,n*4);}
  mxn=i;mxEnd();
  np4=w.n; e32(&w,0x04000000);e32(&w,0x07000000);
  if(o)for(i=mxn;i<128;i++)p32(o+macTab+i*4,np4);
  /* Anhang mit dem Raster, damit der Song bearbeitbar bleibt (Player ignorieren ihn) */
  ck=w.n; eChunk(&w,li);
  if(w.n&1)eb(&w,"",1);
  e32(&w,0x5354524b);e32(&w,ck);
  return w.n;
}
static void insClear(void){int i;nRec=6;mset(vB,0,sizeof vB);mset(vT,0,sizeof vT);mset(insCh,0,sizeof insCh);mset(sid,0,sizeof sid);mset(ins,0,sizeof ins);mset(mrel,0,sizeof mrel);for(i=0;i<NINS;i++)ins[i].vol=64;}
static void fixCell(Cell*c){if(c->ins>=NINS)c->ins=0;if(c->vol>16)c->vol=0;if(c->note>NOTEMAX&&c->note!=NOTEOFF)c->note=0;c->fx&=15;}
static void getIns(Ins*x,const u8*b){mcpy(x->name,b,21);x->name[21]=0;
  x->len=g32(b+22)&0x1fffe;x->ls=g32(b+26)&0x1fffe;x->ll=g32(b+30)&0x1fffe;
  if(x->ls+x->ll>x->len)x->ls=x->ll=0;
  x->vol=b[34]>64?64:b[34];x->trans=b[35];x->fine=b[36];x->decS=b[37];x->decT=b[38];x->rel=b[39];x->vDel=b[40];x->vSpd=b[41];x->vDep=b[42];}
static void sidFix(Sid*p){if(p->wave>5)p->wave=0;if(p->pw<5||p->pw>95)p->pw=50;if(p->pwd>45)p->pwd=0;if(p->pwr<1||p->pwr>20)p->pwr=2;if(p->osc2>6)p->osc2=0;if(p->arp>14)p->arp=0;if(p->flt>3)p->flt=0;
  if(p->cut>100)p->cut=100;if(p->res>100)p->res=0;if(p->fen>200)p->fen=100;if(p->ftm<1||p->ftm>60)p->ftm=10;if(p->drop>100)p->drop=0;if(p->dur>90)p->dur=0;if(p->sp<1||p->sp>6)p->sp=1;if(p->atk>2)p->atk=0;if(p->okt>2)p->okt=1;p->on&=1;}
/* Anhang lesen: 1 = ok, -1 = keiner/kaputt. Prueft alles, bevor etwas ueberschrieben wird. */
static int readChunk(const u8*f,u32 n){
  u32 q,e,z,pl=0; int i,r,mx,L,ver,li=31,mode=0,np=0,rows=0,ti=0,pb=7;
  if(n<64||g32(f+n-8)!=0x5354524b)return -1;
  e=n-8;q=g32(f+n-4);if(q>e||e-q<40||g32(f+q)!=0x5354524b)return -1;
  ver=g16(f+q+4);q+=6;L=f[q+1];mx=f[q+2];if(mx>=NTP)return -1;
  if(ver==1||ver==2){if(!L||L>NPOS)return -1;
    if(ver==1){if(q+28+L*9+(u32)(mx+1)*ROWS*5+31*44>e)return -1;z=0;}
    else{mode=f[q+3]?1:0;pl=g32(f+q+28);li=f[q+32];z=q+33+L*15+(u32)(mx+1)*ROWS*5;}
  }else if(ver>=3&&ver<=5){ti=ver>3?TRACKS:0;pb=ver==5?10:ver==4?8:7;mode=f[q+1];li=f[q+3];if(mode>2||e-q<44)return -1;pl=g32(f+q+28);rows=g16(f+q+32);np=g16(f+q+34);
    if(rows<1||rows>MAXROWS||np>NPART)return -1; z=q+36+ti+(u32)np*pb; if(z>e)return -1;
    for(i=0;i<np;i++){const u8*b=f+q+36+ti+i*pb;u32 l=ver==5?g16(b+2):b[2],o=ver==5?g16(b+4):b[3];if(ver==5)b+=2;if(l<1||l+o>(ver==5?PROWS:ROWS)||b[4]>=TRACKS||b[5]>mx||g16(f+q+36+ti+i*pb)+l>MAXROWS)return -1;}
    if(ver<5)z+=(u32)(mx+1)*ROWS*5;else for(i=0;i<=mx;i++){if(z+2>e||g16(f+z)>PROWS)return -1;z+=2+g16(f+z)*5;if(z>e)return -1;}
  }else return -1;
  if(ver>1){if(li>=NINS||pl>0x200000||(pl&1)||z>e)return -1;
    for(i=1;i<=li;i++){if(z+44>e)return -1;r=f[z+43]&127;if(r>MSTEPS)return -1;z+=44+r*4;if(z>e)return -1;}}
  songClear();insClear();
  song.speed=f[q]?(f[q]>31?31:f[q]):6;song.mode=mode;poolLen=pl;mset(song.name,0,24);mcpy(song.name,f+q+4,20);
  if(ver>2){song.rows=rows;for(i=0;i<ti;i++)song.tins[i]=f[q+36+i]<NINS?f[q+36+i]:0;for(i=0;i<np;i++){const u8*b=f+q+36+ti+i*pb;{int k,l=b[2],o=b[3],s=g16(b);if(ver==5){l=g16(b+2);o=g16(b+4);b+=2;}k=addPart(s,l,o,b[4],b[5],(s8)b[6]);if(ti&&k>=0&&b[7]<NINS)song.part[k].ins=b[7];}}q+=36+ti+np*pb;}
  else{int t,nt=ver==1?4:7,at=0;const u8*b=f+q+(ver==1?28:33);       /* alte Songs: jede Position wird zu Parts */
    for(i=0;i<L;i++){int pl_,k;const u8*o=ver==1?b+i*4:b+i*15,*tr=ver==1?b+L*4+i*4:b+i*15+7;
      pl_=ver==1?b[L*8+i]:b[i*15+14];if(pl_<1||pl_>ROWS)pl_=ROWS;
      for(t=0;t<nt&&t<NT;t++){k=o[t];if(k<=mx)addPart(at,pl_,0,t,k,(s8)tr[t]);}
      at+=pl_;}
    song.rows=at;q+=(ver==1?28:33)+L*(ver==1?9:15);}
  for(i=0;i<=mx;i++){int n=ROWS;if(ver==5){n=g16(f+q);q+=2;}for(r=0;r<n;r++){mcpy(&cells[i][r],f+q,5);q+=5;fixCell(&cells[i][r]);}}
  for(i=1;i<=li;i++,q+=44){getIns(&ins[i],f+q);
    if(ver>1&&f[q+43]){r=f[q+43]&127;ins[i].own=1;ins[i].pool=f[q+43]>>7;mcpy(mrel[i],f+q+44,r*4);q+=r*4;}}
  if(ver>=4&&song.np==np&&e-q>=4+(u32)np*PNAME&&g32(f+q)==0x504e414d)for(i=0,q+=4;i<np;i++,q+=PNAME){char*d=song.part[i].name;mcpy(d,f+q,PNAME-1);d[PNAME-1]=0;for(r=0;d[r];r++)if((d[r]&127)<32||d[r]==127)d[r]='.';}
  if(ver>=4&&e-q>=4+(u32)li*5&&g32(f+q)==0x41445352)for(i=1,q+=4;i<=li;i++,q+=5){Ins*x=&ins[i];mcpy(&x->env,f+q,5);x->env&=1;if(x->sus>64)x->sus=64;}
  if(ver>=4&&song.np==np&&e-q>=4+TRACKS*5+KIT*2+(u32)np&&g32(f+q)==0x4452554d){q+=4;
    for(i=0;i<TRACKS;i++){u8 d=f[q+i];song.drum[i]=d>2||(d&&i&&song.drum[i-1]==2)?0:d;}if(song.drum[TRACKS-1]==2)song.drum[TRACKS-1]=1;q+=TRACKS;
    for(i=0;i<KIT;i++,q+=2){song.kit[i].ins=f[q]<NINS?f[q]:0;song.kit[i].note=f[q+1]&&f[q+1]<=NOTEMAX?f[q+1]:25;}
    for(i=0;i<TRACKS;i++,q+=4){Dly*d=&song.dly[i];mcpy(d,f+q,4);d->on&=1;if(d->time<1||d->time>32)d->time=4;if(d->vol<10||d->vol>90)d->vol=50;if(d->rep<1||d->rep>8)d->rep=3;}
    for(i=0;i<np;i++){Part*p=&song.part[i];p->tp2=f[q+i]<=mx&&f[q+i]!=p->tp&&song.drum[p->trk]?f[q+i]:NONE;for(r=0;r<i;r++)if(song.part[r].tp==p->tp){p->tp2=song.part[r].tp2;break;}}q+=np;}
  if(ver>=4&&song.np==np&&e-q>=6&&g32(f+q)==0x54414b54){if(f[q+4]>=32)song.bpm=f[q+4];song.pend=f[q+5]&1;q+=6;}
  if(ver>=4&&song.np==np&&e-q>=6&&g32(f+q)==0x53494453&&f[q+5]==sizeof(Sid)&&e-q>=6+(u32)f[q+4]*(sizeof(Sid)+1)){i=f[q+4];q+=6;while(i--){r=f[q];if(r&&r<=li){mcpy(&sid[r],f+q+1,sizeof(Sid));sidFix(&sid[r]);if(!ins[r].len)sid[r].on=0;}q+=1+sizeof(Sid);}}
  if(ver>=4&&song.np==np&&e-q>=6&&g32(f+q)==0x46494c54&&f[q+5]==3&&e-q>=6+(u32)f[q+4]*3){i=f[q+4];q+=6;while(i--){int b=f[q+1],t=f[q+2];r=f[q];if(r&&r<=li&&b&&b<=li&&b!=r&&t&&t<NREC&&ins[r].len){vB[r]=b;vT[r]=t;}q+=3;}for(i=1;i<=li;i++)if(vB[i]&&vB[vB[i]])vB[i]=0;}
  if(ver>=4&&song.np==np&&e-q>=5&&g32(f+q)==0x4d495852&&e-q>=5+(u32)f[q+4]){i=f[q+4];mcpy(&song.mast,f+q+5,i<MIXN?i:MIXN);q+=5+i;mixFix();}
  if(ver>=4&&song.np==np&&e-q>=5&&g32(f+q)==0x52435054&&f[q+4]<=NREC-6&&e-q>=5+(u32)f[q+4]*3){nRec=6+f[q+4];mcpy(&rec[6],f+q+5,(nRec-6)*3);q+=5+(nRec-6)*3;for(i=6;i<nRec;i++)if(rec[i].f>5||rec[i].x>=NFX||(rec[i].c>=NCHD&&(rec[i].c<32||rec[i].c>=32+NOWN)))rec[i].f=rec[i].x=rec[i].c=255;}
  if(ver>=4&&song.np==np&&e-q>=4+(u32)np&&g32(f+q)==0x4c494e4b){q+=4;for(i=0;i<np;i++)song.part[i].grp=f[q+i];q+=np;grpFix();}
  for(i=1;i<NINS;i++)if(vB[i]&&(vT[i]>=nRec||rec[vT[i]].f>5))vB[i]=vT[i]=0;
  if(ver<3)for(i=song.np-1;i>=0;i--)if(tpEmpty(song.part[i].tp))delPart(i);
  /* Songs vor 0.17: wer Noten mit Laenge gezeichnet hat (es gibt Noten-Enden), bekommt auch das Ende am Part */
  if(!song.pend)for(i=0;i<=mx&&!song.pend;i++)for(r=0;r<PROWS;r++)if(cells[i][r].note==NOTEOFF){song.pend=1;break;}
  reindex();return 1;
}
/* 1 = ok (bearbeitbar), 0 = kein TFMX, -1 = fremdes TFMX (dann convert). Samples laedt der Aufrufer:
   4 Nullbytes, poolLen Bytes, dann ins[].len Bytes je Instrument. */
static int importMdat(const u8*f,u32 n){
  if(n<0x810||f[0]!='T'||f[1]!='F'||f[2]!='M'||f[3]!='X')return 0;
  return readChunk(f,n);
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
  for(t=0;t<NT;t++){
    for(i=0;i<ROWS;i++)if(cvB[t][i].note||cvB[t][i].fx)break;
    if(i==ROWS)continue;
    k=-1;for(i=0;i<cvUsed[0];i++)if(sameCol(cells[i],cvB[t])){k=i;break;}
    if(k<0){if(cvUsed[0]>=NTP)return 0;k=cvUsed[0]++;mcpy(cells[k],cvB[t],sizeof cvB[t]);}
    if(addPart(cvPos*ROWS,ROWS,0,t,k,0)<0)return 0;}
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
  i=cv.v7; songClear();insClear();song.mode=i?1:0;
  mset(song.name,0,24);{int a=0;for(i=0;i<20;i++){int c=f[16+i];if(c<32||c>126)break;song.name[i]=c;if(c!=' ')a=i+1;}song.name[a]=0;if(!a)mcpy(song.name,"import",7);}
  i=g16(f+0x180);song.speed=k;if(i>=32&&i<256)song.bpm=i;else if(i>15){i=(k*125+i/2)/i;song.speed=i<1?1:i>31?31:i;}   /* BPM-Songs auf 50 Hz umrechnen */
  cvRowT=k;cvPass=1;cvPos=0;cvUsed[0]=0;mset(cvB,0,sizeof cvB);cvInit(0);
  while(!cv.end&&cvTick<cvTot){
    while(cvTick/k/ROWS>(u32)cvPos)if(!cvFlush()){res=2;goto full;}
    cvRun();if(cv.end)break;cvTick+=cv.speed+1;}
  while((u32)cvPos*ROWS*k<cvTot)if(!cvFlush()){res=2;goto full;}
  {u32 rest=((cvTot+k-1)/k)%ROWS;song.rows=cvPos*ROWS-(rest?ROWS-rest:0);}
full:
  if(res==2||!cvPos)song.rows=cvPos?cvPos*ROWS:ROWS;
  for(i=0;i<song.np;i++){Part*p=&song.part[i];if(p->st+p->len>song.rows)p->len=song.rows-p->st;}
  reindex();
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
    {static const char t[]="Macro 00";Ins*q=&ins[i+1];mcpy(q->name,t,9);q->name[6]="0123456789ABCDEF"[i>>4];q->name[7]="0123456789ABCDEF"[i&15];q->own=q->pool=1;}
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

/* ---- MOD ---- */
static const u16 ptPer[36]={856,808,762,720,678,640,604,570,538,508,480,453,428,404,381,360,339,320,302,285,269,254,240,226,214,202,190,180,170,160,151,143,135,127,120,113};
typedef struct {const s8*d;u32 len,ls,ll;int vol,ft,trans;} MSmp;
/* Sample eines Instruments; eigene Makros: erste Angaben aus SetBegin/SetLen/SampleLoop */
static void modSmp(int k,MSmp*m){
  const Ins*q=&ins[k];int fine=q->fine;mset(m,0,sizeof*m);m->d=q->data;m->len=q->len;m->ls=q->ls;m->ll=q->ll;m->vol=q->vol;m->trans=q->trans;
  if(q->own){const u8*c=mrel[k];u32 a=0,l=0,lim=q->pool?poolLen:q->len;int s,got=0,on=0;
    m->ls=m->ll=0;m->trans=0;fine=0;m->vol=64;
    for(s=0;s<MSTEPS;s++,c+=4){int op=c[0]&63;u32 v=g32(c)&0xffffff;
      if(op==7)break;
      if(op==1)on=1;
      if(op==2){if(!on)a=v;else if(v>=a&&l){m->ls=v-a;}}
      if(op==3){if(!on){l=(v&0xffff)*2;got=1;}else if(l)m->ll=(v&0xffff)*2;}
      if(op==0x18&&l&&v<l){m->ls=v;m->ll=l-v;}
      if(op==0x19)m->ls=m->ll=0;
      if(op==8&&!on){m->trans=(s8)c[1];fine=(s16)(v&0xffff);}
      if(op==0x0d&&!on)m->vol=45+c[3]>64?64:45+c[3]; if(op==0x0e&&!on)m->vol=c[3]>64?64:c[3];
      if(op==0x14)break;}
    if(on&&!m->ll){const u8*x=mrel[k];int one=0;for(s=0;s<MSTEPS;s++,x+=4)if((x[0]&63)==0x19)one=1;if(!one){m->ls=0;m->ll=l;}}
    if(!got||a>=lim){m->len=0;m->d=0;}else{if(a+l>lim)l=lim-a;m->len=l&~1;m->d=(q->pool?pool:q->data)+a;}
    if(q->pool&&!pool)m->d=0;
  }
  if(m->ls+m->ll>m->len)m->ls=m->ll=0;
  if(m->ll<4)m->ls=m->ll=0;
  fine=-(fine*138+(fine<0?-127:127))/256;m->ft=fine<-8?-8:fine>7?7:fine;
}
static int modLost,modFold;                       /* nicht darstellbar / oktaviert */
static struct {int vol,ins,n;u8 vib;u32 per;} ms[TRACKS];
static MSmp msI[32];
static int modNt(void){return song.mode==2?8:4;}
/* Vibrato umrechnen: gleiche Schwingungsdauer und Tiefe */
static int modVib(int par,int per){int x=par>>4,y=par&15,s,d;if(!x||!y)return 0;s=(16+x/2)/x;d=(per*x*y+2048)/4096;if(s>15)s=15;if(d<1)d=1;if(d>15)d=15;return s<<4|d;}
/* rechnet eine Songzeile mit dem Player durch und schreibt sie als MOD-Zeile (nt*4 Bytes) */
static void modRow(int abs,u8*o0){
  int t,nt=modNt(),k,spd=song.speed;
  static Cell c[TRACKS]; static u8 por[TRACKS],dl[TRACKS];
  for(t=0;t<nt;t++){int a=abs+(song.toff[mst(t)]<0),o;cellAt(abs,t,&c[t]);dl[t]=0;if(a!=abs&&!(abs==0&&c[t].note)){if(a<song.rows)cellAt(a,t,&c[t]);else mset(&c[t],0,sizeof(Cell));o=rowOff(t,a);dl[t]=o<0?o+spd:spd-1;}else if(a==abs)dl[t]=rowOff(t,a);}
  for(k=0;k<spd;k++){playerTick();for(t=0;t<nt;t++)if(k==(spd>3&&!dl[t]?3:spd-1)){ms[t].n=((vo[t].vol>64?64:vo[t].vol)*gain(t)+32)>>6;por[t]=vo[t].pSpd!=0;}}
  for(t=0;t<nt;t++){Cell*x=&c[t];u8*o=o0+(nt==4?song.ch[t]:t)*4;int per=0,in=0,fx=0,pa=0,want=ms[t].n;
    if(x->note==NOTEOFF){want=0;}
    else if(x->note){int i=x->ins?x->ins:ms[t].ins,n=x->note-13;
      if(i>31||i<1){modLost++;i=0;}
      if(i){n+=msI[i].trans;if(x->fx!=3){in=i;ms[t].ins=i;ms[t].vol=msI[i].vol;}}
      if(n<0||n>35){modFold++;while(n<0)n+=12;while(n>35)n-=12;}
      per=ptPer[n];ms[t].per=per;ms[t].vib=0;}
    if(x->fx==3&&per){int v=(x->par*per*spd/(spd>1?spd-1:1)+128)/256;fx=3;pa=v<1?1:v>255?255:v;}
    else if(por[t]&&!x->note)fx=3;
    if(x->fx==4)ms[t].vib=modVib(x->par,ms[t].per);
    if(dl[t]&&per&&x->note!=NOTEOFF){if(fx)modLost++;else{fx=0xe;pa=0xd0|dl[t];if(x->fx==0xe)modLost++;}}
    else if(x->fx==0xe&&per){int f=-((s8)x->par*138)/256+(in?msI[in].ft:0);fx=0xe;pa=0x50|((f<-8?-8:f>7?7:f)&15);}
    if(want!=ms[t].vol&&(want==0||want-ms[t].vol>1||ms[t].vol-want>1)){
      if(!fx){fx=0xc;pa=want;ms[t].vol=want;}else if(per)modLost++;}
    if(!fx&&ms[t].vib){fx=4;pa=ms[t].vib;}
    o[0]=(in&0xf0)|(per>>8);o[1]=per;o[2]=(in&15)<<4|fx;o[3]=pa;}
}
/* Kopf + Patterns nach o (o=0: nur Groesse). 0 = zu viele Patterns. Der Player muss ruhen (sim=1). */
static u8 mpat[8*4*ROWS]; static u8 mord[NPOS];
static void putFx(u8*row,int nt,int fx,int pa){int t;for(t=nt-1;t>0&&((row[t*4+2]&15)||row[t*4+3]);)t--;if((row[t*4+2]&15)||row[t*4+3])modLost++;row[t*4+2]=(row[t*4+2]&0xf0)|fx;row[t*4+3]=pa;}
static u32 exportMod(u8*o,u32 cap,void(*prog)(int,int)){
  int p,r,i,np=0,nt=modNt(),L,n=npos();u32 sz=ROWS*4*nt;
  if(1084+sz>cap)return 0;
  modLost=modFold=0;mset(ms,0,sizeof ms);mset(o,0,1084);
  mcpy(o,song.name,20);
  for(i=1;i<32;i++){u8*h=o+20+(i-1)*30;modSmp(i,&msI[i]);mcpy(h,ins[i].name,21);
    p16(h+22,msI[i].len>>1);h[24]=msI[i].ft&15;h[25]=msI[i].vol;p16(h+26,msI[i].ls>>1);p16(h+28,msI[i].ll?msI[i].ll>>1:1);}
  /* Regler: Spielen alle Spuren ein Sample gleich leise, reicht die Lautstaerke des Samples, das spart die Effektspalte */
  {u8 gm[32];mset(gm,0,sizeof gm);for(i=0;i<song.np;i++){const Part*q=&song.part[i];int v;if(q->trk<NT)for(v=0;v<(q->tp2==NONE?1:2);v++)for(r=0;r<q->len&&q->st+r<song.rows;r++){const Cell*c=&cells[v?q->tp2:q->tp][q->off+r];Cell x;int g=tGain(q->trk);
      if(!c->note||c->note==NOTEOFF)continue;cellRaw(q->st+r,q->trk+(v&&dV(q->trk)==2),&x);if(x.ins>0&&x.ins<32&&g>gm[x.ins])gm[x.ins]=g;}}
    for(i=1;i<32;i++)if(gm[i]&&gm[i]<64){msI[i].vol=(msI[i].vol*gm[i]+32)>>6;o[20+(i-1)*30+25]=msI[i].vol;}}
  sim=1;playerReset();plLo=0;plHi=song.rows;plAbs=0;plTick=0;playing=1;
  for(p=0;p<n;p++){
    if(prog)prog(p,n);
    L=posLen(p);mset(mpat,0,sz);
    for(r=0;r<L;r++)modRow(p*ROWS+r,mpat+r*4*nt);
    if(p==0&&song.led)putFx(mpat,nt,0xe,song.led-1);
    if(p==0&&song.speed!=6)putFx(mpat,nt,0xf,song.speed);
    if(p==0&&song.bpm!=125)putFx(mpat,nt,0xf,song.bpm);
    if(L<ROWS)putFx(mpat+(L-1)*4*nt,nt,0xb,0);
    for(i=0;i<np;i++){u8*q=o+1084+(u32)i*sz;u32 k;for(k=0;k<sz&&q[k]==mpat[k];k++);if(k==sz)break;}
    if(i==np){if(np>=100||1084+(np+1)*sz>cap){playing=0;playerReset();sim=0;return 0;}mcpy(o+1084+(u32)np*sz,mpat,sz);np++;}
    mord[p]=i;}
  playing=0;playerReset();sim=0;
  o[950]=n;o[951]=127;mcpy(o+952,mord,n);
  mcpy(o+1080,nt==8?"8CHN":np>64?"M!K!":"M.K.",4);
  return 1084+(u32)np*sz;
}
/* MOD lesen: 1 = ok, 2 = gekuerzt, 0 = kein MOD. *so = Anfang der Sampledaten */
static int importMod(const u8*f,u32 n,u32*so){
  int nt,np=0,i,r,t,p,res=1,at=0,br=0;u32 sz,q;static u8 map[100][8];
  if(n<1084)return 0;{u32 m=g32(f+1080);nt=m==0x4d2e4b2e||m==0x4d214b21||m==0x464c5434||m==0x3443484e?4:m==0x3843484e||m==0x4f435441||m==0x43443831?8:0;}
  if(!nt||!f[950]||f[950]>NPOS)return 0;
  for(i=0;i<128;i++)if(f[952+i]>=np)np=f[952+i]+1;
  if(np>100)return 0; sz=ROWS*4*nt;*so=1084+np*sz;if(*so>n)return 0;
  if(readChunk(f,n)==1&&!poolLen)return 1;
  songClear();insClear();song.mode=nt==8?2:0;mset(song.name,0,24);mcpy(song.name,f,20);if(!song.name[0])mcpy(song.name,"import",7);
  for(i=1;i<32;i++){const u8*h=f+20+(i-1)*30;Ins*x=&ins[i];int ft=h[24]&15;if(ft>7)ft-=16;mcpy(x->name,h,21);
    x->len=g16(h+22)*2;if(x->len>0x1fffe)x->len=0x1fffe;x->ls=g16(h+26)*2;x->ll=g16(h+28)*2;x->vol=h[25]>64?64:h[25];x->fine=-ft*2;
    if(x->ll<4||x->ls>=x->len)x->ls=x->ll=0;else if(x->ls+x->ll>x->len)x->ll=x->len-x->ls;}
  modLost=0;mset(map,NONE,sizeof map);p=0;
  for(i=0;i<f[950];i++){int pt=f[952+i],L=ROWS;u8 speed=0;
    if(pt>=np)continue;
    for(r=0;r<ROWS&&L==ROWS;r++)for(t=0;t<nt;t++){const u8*c=f+1084+pt*sz+(r*nt+t)*4;int fx=c[2]&15;
      if(fx==13||fx==11){L=r+1;if(fx==11&&c[3]<=i)br=1;}
      if(fx==15&&c[3]&&c[3]<32&&!at&&!r)speed=c[3];
      if(fx==15&&c[3]>=32&&!at&&!r)song.bpm=c[3];}
    if(speed)song.speed=speed;
    if(!at)for(t=0;t<nt&&!song.led;t++){const u8*c=f+1084+pt*sz+t*4;if((c[2]&15)==14&&c[3]<2)song.led=c[3]+1;}
    if(at+L>MAXROWS){res=2;break;}
    for(t=0;t<nt;t++){
      if(map[pt][t]==NONE){int last=0;
        if(p>=254){res=2;continue;}
        for(r=0;r<ROWS;r++){const u8*c=f+1084+pt*sz+(r*nt+t)*4;Cell*x=&cells[p][r];int per=(c[0]&15)<<8|c[1],in=(c[0]&0xf0)|c[2]>>4,fx=c[2]&15,pa=c[3],k,bd=9999,bn=0;
          if(in>31)in=0;if(in)last=in;
          if(per){for(k=0;k<36;k++){int d=per-ptPer[k];if(d<0)d=-d;if(d<bd){bd=d;bn=k;}}x->note=bn+13;x->ins=last;}
          if(fx==3){if(per){k=(pa*256+per/2)/per;x->fx=3;x->par=k<1?1:k>255?255:k;}}
          else if(fx==4){int s=pa>>4,d=pa&15;if(s&&d){s=16/s;if(s<1)s=1;if(s>15)s=15;d=d*4096/(s*300);x->fx=4;x->par=s<<4|(d<1?1:d>15?15:d);}}
          else if(fx==10){x->fx=10;x->par=pa>>4?(pa&0xf0):pa;if(!pa)x->fx=0;}
          else if(fx==12){if(pa>64)pa=64;if(x->note){int iv=last?ins[last].vol:64;k=iv?(pa*15+iv/2)/iv:0;if(pa==iv)x->vol=0;else x->vol=(k>15?15:k)+1;if(iv>=45&&pa!=iv){k=(pa-(iv-45)+1)/3;x->vol=(k<0?0:k>15?15:k)+1;}}else{x->fx=12;x->par=pa;}}
          else if((fx||pa)&&fx!=11&&fx!=13&&fx!=15)modLost++;}
        if(tpEmpty(p)){map[pt][t]=254;}else map[pt][t]=p++;}
      if(map[pt][t]<254)if(addPart(at,L,0,t,map[pt][t],0)<0)res=2;}
    at+=L;if(br)break;}
  song.rows=at?at:ROWS;reindex();return res;
}
