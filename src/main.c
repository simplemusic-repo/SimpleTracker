/* Simple Tracker fuer Amiga (Kickstart 2.0+, 68000+) */
#define AMIGA 1
#include "core.c"
#include "amiga.h"
#define VERSION "0.6"
#define CUSTOM ((volatile u16*)0xdff000)
#define CHIP 0x10002
#define ANY  0x10000

/* ---------- Paula ---------- */
static void rasterWait(int lines){ while(lines--){u8 l=((volatile u8*)0xdff006)[0];int g=2000;while(((volatile u8*)0xdff006)[0]==l&&g--);} }
/* Mischer: Stimmen 4-7 teilen sich Paula-Kanal 3 */
#define MN 128
typedef struct {u32 st,ln;const s8*cs;u32 cl,pos,inc;u16 fr,per;u8 on,vol;} MV;
static MV mv[5]; static s8 vt[65][256]; static s8 clip[1024]; static s16 acc[MN]; static s8*mbuf; static u8 mwh; static u16 mper=202;
static void mixInit(void){int v,i;for(v=0;v<65;v++)for(i=0;i<256;i++)vt[v][i]=(s8)i*v/64;
  for(i=0;i<1024;i++){int x=i-512;clip[i]=x<-128?-128:x>127?127:x;}}
static void mixFill(s8*o){
  int k,i; u32*q=(u32*)acc; for(i=0;i<MN/2;i++)*q++=0;
  for(k=0;k<5;k++){MV*m=&mv[k]; const s8*t; const s8*c; s16*a=acc; u32 p,ih;u32 f,il; int left=MN;
    if(!m->on)continue; t=vt[m->vol]; c=m->cs;p=m->pos;f=m->fr;ih=m->inc>>16;il=m->inc&0xffff;
    while(left){
      u32 span=(m->inc>>8)*left+256; span=(span>>8)+1;
      if(p+span<m->cl){ while(left--){*a++ +=t[(u8)c[p]];f+=il;p+=ih+(f>>16);f&=0xffff;} break; }
      *a++ +=t[(u8)c[p]];f+=il;p+=ih+(f>>16);f&=0xffff;left--;
      while(p>=m->cl){p-=m->cl;c=m->cs=(const s8*)m->st;m->cl=m->ln*2;if(m->cl<=p)p=0;}
    }
    m->pos=p;m->fr=f;
  }
  {const s8*cl=clip+512;const s16*a=acc;for(i=0;i<MN;i++)*o++=cl[*a++];}
}
static int mixIrq(void){CUSTOM[0x9c/2]=0x400;CUSTOM[0x9c/2]=0x400;mwh^=1;*(volatile u32*)0xdff0d0=(u32)(mbuf+mwh*MN);mixFill(mbuf+mwh*MN);return 0;}
static int mixIrq(void) __attribute__((used));
asm("	.text\n	.even\nmixStub:	movem.l %d2-%d7/%a2-%a6,-(%sp)\n	jsr mixIrq\n	movem.l (%sp)+,%d2-%d7/%a2-%a6\n	moveq #0,%d0\n	rts\n");
extern void mixStub(void);
static void mixMode(void){                 /* nach jeder Aenderung von song.mode */
  int i;CUSTOM[0x9a/2]=0x400;CUSTOM[0x96/2]=8;rasterWait(9);CUSTOM[0x9c/2]=0x400;
  for(i=0;i<5;i++)mv[i].on=0;
  if(MIX){for(i=0;i<MN*2;i++)mbuf[i]=0;mwh=0;*(volatile u32*)0xdff0d0=(u32)mbuf;CUSTOM[0xd4/2]=MN/2;CUSTOM[0xd6/2]=mper;CUSTOM[0xd8/2]=64;
    CUSTOM[0x9a/2]=0x8400;CUSTOM[0x96/2]=0x8208;}
  else CUSTOM[0xd8/2]=0;
}
static void hwOff(int m){
  if(sim)return;
  if(MIX){int k;CUSTOM[0x96/2]=m&7;for(k=0;k<5;k++)if(m&(8<<k))mv[k].on=0;}
  else CUSTOM[0x96/2]=m&15;}
static void hwOn(int m){
  if(sim)return;
  if(MIX){int k;for(k=0;k<5;k++)if(m&(8<<k)){MV*q=&mv[k];q->on=0;q->cs=(const s8*)q->st;q->cl=q->ln?q->ln*2:2;q->pos=0;q->fr=0;q->on=1;}m&=7;}
  else m&=15;
  if(m){rasterWait(9);CUSTOM[0x96/2]=0x8200|m;rasterWait(1);}}
static void hwStart(int v,u32 a){if(sim)return;if(MIX&&v>2){mv[v-3].st=a;return;}if(v<4)*(volatile u32*)(0xdff0a0+v*16)=a;}
static void hwLen(int v,u32 w){if(sim)return;if(MIX&&v>2){mv[v-3].ln=w?w:1;return;}if(v<4)CUSTOM[(0xa4+v*16)/2]=w;}
static void hwPV(int v,int per,int vol){
  if(sim)return;
  if(per<113)per=113;
  if(MIX&&v>2){MV*q=&mv[v-3];if(q->per!=per){q->per=per;q->inc=((u32)mper<<16)/(u32)per;}q->vol=vol;return;}
  if(v<4){CUSTOM[(0xa6+v*16)/2]=per;CUSTOM[(0xa8+v*16)/2]=vol;}}

static P me; static u32 vblSig,winSig;
static int vblank(void){if(!sim)playerTick();Signal(me,vblSig);return 0;}
asm("	.text\n	.even\nvblStub:	movem.l %d2-%d7/%a2-%a6,-(%sp)\n	jsr vblank\n	movem.l (%sp)+,%d2-%d7/%a2-%a6\n	moveq #0,%d0\n	rts\n");
extern void vblStub(void);
static int vblank(void) __attribute__((used));
static struct {P s,p;u8 type,pri;const char*name;P data;void(*code)(void);} irq,irq3; static P oldVec;

/* ---------- Bildschirm ---------- */
typedef struct {u16 bpr,rows;u8 fl,depth;u16 pad;u8*pl[8];} BM;
static P scr,win,rp; static u8*pl[3]; static int bpr; static BM dst,off;
static const u8*fdata; static int fmod,flo; static const u8*floc; static u8 font[96][8];
static u8 tmpl[2][640];
/* 0 Hintergrund 1 Noten 2 Instr. 3 matt 4 Panel 5 schwarz 6 weiss 7 Schatten */
#define NTH 6
static const struct {const char*n;u8 dark;u16 c[8];} theme[NTH]={
 {"KLASSIK",  0,{0x111,0xfd7,0x8d8,0x776,0xaa9,0x000,0xfff,0x554}},
 {"GRAPHIT",  1,{0x111,0xfb4,0x7cf,0x778,0x445,0x000,0xeee,0x223}},
 {"WALD",     1,{0x010,0xaf7,0xfd6,0x586,0x243,0x000,0xdfd,0x132}},
 {"BERNSTEIN",1,{0x100,0xfa2,0xfda,0x865,0x432,0x000,0xfec,0x321}},
 {"SILBER",   0,{0x334,0xfe8,0x9ef,0x88a,0xccd,0x000,0xfff,0x556}},
 {"SAND",     0,{0x432,0xfe9,0xbe9,0x997,0xdcb,0x000,0xfff,0x654}}};
static const u16 mixP[4]={322,202,161,124}; static u8 cfg[4]={'S','T',0,1};   /* Farbschema, Mischrate */
/* Stifte, die bei dunklem Panel anders sind: Schrift, matte Schrift, Balken */
static u16 pal[8]; static u8 pTxt=5,pDim=7,pBar=4;
#define PY 120
#define CR 8

static void pc(int x,int y,int ch,int fg,int bg){
  int p,i; const u8*g; if(bg==4){if(fg==5)fg=pTxt;else if(fg==7)fg=pDim;} if(ch<32||ch>127)ch=32; g=font[ch-32];
  for(p=0;p<3;p++){u8*d=pl[p]+y*bpr+x; u8 a=(fg>>p)&1?0xff:0,b=(bg>>p)&1?0xff:0;
    for(i=0;i<8;i++){*d=(g[i]&a)|(~g[i]&b);d+=bpr;}}
}
static void tx(int x,int y,const char*s,int fg,int bg,int w){ while(w-->0){pc(x++,y,*s?*s:32,fg,bg);if(*s)s++;} }
static int slen(const char*s){int n=0;while(s[n])n++;return n;}
static void rect(int x,int y,int w,int h,int c){SetAPen(rp,c);RectFill(rp,x,y,x+w-1,y+h-1);}
static void bevel(int x,int y,int w,int h,int fill,int in){
  if(fill>=0)rect(x,y,w,h,fill);
  rect(x,y,w,1,in?7:6);rect(x,y,1,h,in?7:6);rect(x,y+h-1,w,1,in?6:7);rect(x+w-1,y,1,h,in?6:7);WaitBlit();
}
static char nb[12];
static const char*dec(int v,int w){int i;u32 n=v<0?-v:v;nb[w]=0;for(i=w-1;i>=0;i--){nb[i]='0'+n%10;n/=10;}if(v<0)nb[0]='-';return nb;}
static const char hexd[]="0123456789ABCDEF";
static const char*hex2(int v){nb[0]=hexd[(v>>4)&15];nb[1]=hexd[v&15];nb[2]=0;return nb;}
static void status(const char*s){tx(48,2,s,5,4,31);}

/* ---------- Zustand ---------- */
static int pos,row,trk,fld,oct=1,curIns=1,edit,page,view,dirty,quit,step=1;
static int sel=-1,insTop=1,confirmId,textMode,curAbs,rr,raster=1;    /* sel: gewaehlter Part, curAbs: Einfuegemarke, rr: Zeile im Noten-Editor */
static u8 uMute,uSolo; static int nUndo; static void pushUndo(void); static void pushCol(int tp);
static int mn64(int a,int b){return a<b?a:b;}
static int winLen(void){return posLen(pos);}
static void partsChanged(void){if(song.np>NPART)song.np=NPART;reindex();}
/* freier Inhalt; raeumt zur Not Inhalte geloeschter Parts weg */
static int newTp(void){int i=freeTp();if(i!=NONE)return i;nUndo=0;for(i=0;i<NTP;i++)if(!tpUsed(i))mset(cells[i],0,sizeof cells[i]);i=freeTp();if(i==NONE)status("Keine freien Parts mehr");return i;}
static void grow(int end){if(end>song.rows){end=(end+ROWS-1)/ROWS*ROWS;song.rows=end>MAXROWS?MAXROWS:end;}}
/* neuer Part, der die Luecke um abs im 64er-Fenster fuellt */
static int newPartAt(int abs,int t){
  int lo=abs/ROWS*ROWS,hi=lo+ROWS,i,k,n;
  for(i=0;i<song.np;i++){Part*p=&song.part[i];if(p->trk!=t)continue;if(p->st+p->len<=abs){if(p->st+p->len>lo)lo=p->st+p->len;}else if(p->st>abs&&p->st<hi)hi=p->st;}
  k=newTp();if(k==NONE)return -1;
  Disable();n=addPart(lo,hi-lo,0,t,k,0);partsChanged();Enable();if(n<0)status("Zu viele Parts");return n;}
static s8 edTrn; static int edPart; static int popKind; static void insPopup(int t);
static int insAt(int k,int t){if(k>=0&&song.part[k].ins)return song.part[k].ins;return song.tins[t];}        /* festes Instrument oder 0 */
static int insNow(void){int k=sel;if(view!=2)findCell(pos*ROWS+row,trk,&k);k=insAt(k,trk);return k?k:curIns;}
/* beschreibbare Zelle an einer Songzeile; legt bei Bedarf einen Part an */
static Cell*editCell(int abs,int t){int k;Cell*c=findCell(abs,t,&k);if(!c&&k<0){pushUndo();k=newPartAt(abs,t);}if(k<0)return 0;
  {Part*p=&song.part[k];edPart=k;edTrn=p->trn;return &cells[p->tp][p->off+abs-p->st];}}
static int unTrn(int n,int tr){n-=tr;while(n<1)n+=12;while(n>NOTEMAX)n-=12;return n;}
static void setNote1(Cell*c,int n,int tr){c->note=unTrn(n,tr);}
/* ---------- Pattern ---------- */
static const char nn[]="C-C#D-D#E-F-F#G-G#A-A#B-";
static int trX=5,trW=18,LH=18;
static void opc(int x,int r,int ch,int c){
  const u8*g=font[ch-32];int p,i;for(p=0;p<2;p++){u8*d=off.pl[p]+r*640+x;u8 a=(c>>p)&1?0xff:0;for(i=0;i<8;i++){*d=g[i]&a;d+=80;}}
}
static void note3(int n,char*o){ if(!n){o[0]=o[1]=o[2]='-';} else if(n==NOTEOFF){o[0]='=';o[1]='=';o[2]='=';}
  else{n--;o[0]=nn[n%12*2];o[1]=nn[n%12*2+1];o[2]='0'+n/12;} o[3]=0;}
static const u8*fo;
static void renderRow(int r){
  int t,i,nt=NT,rx=MIX?0:1,abs=pos*ROWS+r; char n[4]; Cell cc,*c=&cc;
  for(i=0;i<2;i++){u32*d=(u32*)(off.pl[i]+r*640);const u32*s=(const u32*)tmpl[i];int k=160;while(k--)*d++=*s++;}
  opc(rx,r,'0'+r/10,r&3?3:1);opc(rx+1,r,'0'+r%10,r&3?3:1);
  for(t=0;t<nt;t++){
    int x=trX+t*trW;cellAt(abs,t,c);
    if(c->note){note3(c->note,n);opc(x,r,n[0],1);if(song.mode==2)for(i=0;i<8;i++)off.pl[0][r*640+x+i*80]|=0x80;opc(x+1,r,n[1],1);opc(x+2,r,n[2],1);}
    if(c->ins){opc(x+fo[1],r,hexd[c->ins>>4],2);opc(x+fo[2],r,hexd[c->ins&15],2);}
    if(c->vol)opc(x+fo[3],r,hexd[c->vol-1],1);
    if(c->fx||c->par){opc(x+fo[4],r,hexd[c->fx],2);opc(x+fo[5],r,hexd[c->par>>4],2);opc(x+fo[6],r,hexd[c->par&15],2);}
  }
}
static const u8 fo4[7]={0,5,6,9,12,13,14},fo7[7]={0,4,5,6,7,8,9},fo8[7]={0,3,4,5,6,7,8}; static const u8*fo=fo4;
static void makeTmpl(void){
  int t,i,p,k,cw; const char*e=song.mode==2?"---......":song.mode?"--- ......":"---  --  -  ---"; mset(tmpl,0,sizeof tmpl);
  if(song.mode==2){trX=3;trW=9;LH=9;fo=fo8;cw=9;}else if(song.mode){trX=3;trW=11;LH=10;fo=fo7;cw=10;}else{trX=5;trW=18;LH=18;fo=fo4;cw=15;}
  for(p=0;p<2;p++)for(t=0;t<NT;t++){int x=trX+t*trW;
    for(i=0;i<cw;i++)for(k=0;k<8;k++)tmpl[p][k*80+x+i]=e[i]==' '?0:(i<3?font['-'-32][k]:font['.'-32][k]);
    for(k=0;k<8;k++)if(song.mode==2)tmpl[p][k*80+x]|=0x80;else tmpl[p][k*80+x-(MIX?1:2)]=0x10;}
}
static void renderAll(void){int r;for(r=0;r<ROWS;r++)renderRow(r);}
static void barPlane(void){u32*d=(u32*)(pl[2]+(PY+CR*8)*bpr);int i,k;
  for(i=0;i<8;i++){u32*e=d;for(k=0;k<20;k++)*e++=~0UL;d=(u32*)((u8*)d+bpr);}}
/* wartet, bis der Strahl unter dem Patternfeld ist: dann ist die Kopie fertig, bevor er wiederkommt */
static void belowPattern(void){int g=20000;while(g--){u32 v=(*(volatile u32*)0xdff004>>8)&0x1ff;if(v>=298||v<16)break;}}
/* kopiert h Zeilen (ab src-1) beider Ebenen zeilenweise verschraenkt; src 0 = loeschen */
static void cpLines(int src,int y,int h){
  int p;u32 so=(src-1)*80,o=y*bpr;
  while(h-->0){for(p=0;p<2;p++){u32*d=(u32*)(pl[p]+o);int k=5;
      if(src){const u32*q=(const u32*)(off.pl[p]+so);do{*d++=*q++;*d++=*q++;*d++=*q++;*d++=*q++;}while(--k);}
      else do{*d++=0;*d++=0;*d++=0;*d++=0;}while(--k);}
    so+=80;o+=bpr;}
}
static void rollAll(void);
static void showPattern(void){
  int L=winLen(),r0=row-CR,a=0,n=17,i; if(view==2){rollAll();return;} if(view)return;
  if(r0<0){a=-r0;n-=a;r0=0;} if(r0+n>L)n=L-r0;
  WaitBlit();cpLines(0,PY,a*8);if(n>0)cpLines(r0*8+1,PY+a*8,n*8);if(a+n<17)cpLines(0,PY+(a+n)*8,(17-a-n)*8);
  barPlane();
  { Cell cc,*c=&cc;char t[16];cellAt(pos*ROWS+row,trk,c);int w=fld?1:3,x=trX+trk*trW+fo[fld];
    note3(c->note,t); if(!c->note)t[0]=t[1]=t[2]='-';
    i=fld==1?(c->ins?hexd[c->ins>>4]:'.'):fld==2?(c->ins?hexd[c->ins&15]:'.'):fld==3?(c->vol?hexd[c->vol-1]:'.'):
      !(c->fx||c->par)?'.':fld==4?hexd[c->fx]:fld==5?hexd[c->par>>4]:hexd[c->par&15];
    if(!fld)tx(x,PY+CR*8,t,6,5,w); else pc(x,PY+CR*8,i,6,5); }
}
static void header(void){
  int t;char b[20];(void)t; rect(0,111,640,9,7);WaitBlit();
  if(!view)for(t=0;t<NT;t++){int k,q;if(MIX){mcpy(b,"1 P..",6);b[0]='1'+t;k=3;}else{mcpy(b,"SPUR 1  PART ..",16);b[5]='1'+t;k=13;}
    findCell(pos*ROWS,t,&q);if(q>=0){hex2(song.part[q].tp);b[k]=nb[0];b[k+1]=nb[1];}
    tx(trX+t*trW,111,b,mute&(1<<t)?3:trk==t?1:6,7,k+2);}
  if(view==2&&sel>=0){Part*p=&song.part[sel];mcpy(b,"SPUR . AB ...:..",17);b[5]='1'+p->trk;mcpy(b+10,dec(p->st/ROWS,3),3);mcpy(b+14,dec(p->st%ROWS,2),2);tx(0,111,b,6,7,16);
    tx(17,111,p->name,1,7,11);tx(29,111,"Ende ziehen: Laenge  rechts: weg  Tab: naechster",6,7,51);}
}

/* ---------- Werte-Leiste (Dropdown links unten) ---------- */
#define AX 8            /* Spalte der ersten Position */
#define AN 18
#define RN 13           /* sichtbare Halbtoene in der Klavierrolle */
#define RH 7            /* Hoehe eines Halbtons */
static int arX,zoom=1,rollLo=13,lane,menuOpen;    /* arX: erste sichtbare Zeile, zoom: Pixel je Zeile */
typedef struct {const char*l;u8 fx;s8 lo,hi;u8 note;} Lane;      /* note: nur auf Zeilen mit Note */
#define NL 9
static const Lane lanes[NL]={{"LAUT",0,1,16,1},{"TON",0,1,NOTEMAX,1},{"INSTR.",0,1,31,1},{"FEIN",14,-64,63,1},{"GLEIT.",3,1,64,1},
 {"VIB.SP",4,1,15,0},{"VIB.TF",4,1,15,0},{"EIN/AB",10,-15,15,0},{"LAUTFX",12,0,64,0}};
static const char*const laneL[NL]={"Lautstaerke","Tonhoehe","Instrument","Feinstimmung E","Gleiten 3","Vibrato-Tempo 4","Vibrato-Tiefe 4","Ein/Ausblenden A","Lautst.-Effekt C"};
static Cell*pCell(int r){Part*p=&song.part[sel];return &cells[p->tp][p->off+r];}
static int pLen(void){return sel<0?0:song.part[sel].len;}
static int pTrn(void){return sel<0?0:song.part[sel].trn;}
static int trNote(int n){if(!n||n==NOTEOFF)return n;n+=pTrn();while(n<1)n+=12;while(n>NOTEMAX)n-=12;return n;}
#define VY (view==2?214:202)
#define VH (view==2?41:51)
/* 0 = nichts, 1 = Wert in *v, 2 = Zeile traegt einen anderen Effekt */
static int laneGet(const Cell*c,int*v){
  const Lane*l=&lanes[lane];int isN=c->note&&c->note!=NOTEOFF;
  if(l->note&&!isN)return 0;
  if(lane==0){*v=c->vol?c->vol:16;return 1;}
  if(lane==1){*v=trNote(c->note);return 1;}
  if(lane==2){*v=c->ins>31?31:c->ins;return c->ins?1:0;}
  if(!c->fx&&!c->par)return 0; if(c->fx!=l->fx)return 2;
  *v=lane==3?(s8)c->par:lane==4?(c->par>64?64:c->par):lane==5?c->par>>4:lane==6?c->par&15:lane==7?(c->par>>4?c->par>>4:-(c->par&15)):(c->par>64?64:c->par);
  return 1;
}
static void laneSet(Cell*c,int v){
  const Lane*l=&lanes[lane];
  if(lane==0){c->vol=v;return;} if(lane==1){setNote1(c,v,pTrn());return;} if(lane==2){c->ins=v;return;}
  if(lane==3)c->par=v;else if(lane==4||lane==8)c->par=v;
  else if(lane==5)c->par=(c->fx==4&&(c->par&15)?c->par&15:4)|v<<4;else if(lane==6)c->par=(c->fx==4&&c->par>>4?c->par&0xf0:0x40)|v;
  else c->par=v>0?v<<4:-v;
  c->fx=l->fx;if(!c->par&&lane!=8)c->fx=0;
}
static void laneDel(Cell*c){if(lane==0)c->vol=0;else if(lane>2&&c->fx==lanes[lane].fx)c->fx=c->par=0;}
static void volBar(int r){
  Cell*c;const Lane*l=&lanes[lane];int x=64+r*8,v=0,k,y=VY,H=VH;
  if(r>=pLen()){rect(x,y,7,H,7);WaitBlit();return;}
  c=pCell(r);rect(x,y,7,H,0);if(!(r&3))rect(x,y+H-1,7,1,3);
  k=laneGet(c,&v);
  if(k==2)rect(x+2,y+H-4,3,3,7);
  else if(k){
    if(l->lo<0){int m=y+H/2,h=v<0?-v*(H/2)/-l->lo:v*(H/2)/l->hi;if(v<0)rect(x,m,6,h+1,2);else rect(x,m-h,6,h+1,1);}
    else{int h=(v-l->lo+1)*(H-1)/(l->hi-l->lo+1);if(h<1)h=1;rect(x,y+H-1-h,6,h,1);}
  }
  WaitBlit();
}
static void laneBtn(void){bevel(0,VY,62,13,4,0);tx(0,VY+3,lanes[lane].l,5,4,6);{int i;for(i=0;i<4;i++)rect(50+i,VY+5+i,8-2*i,1,pTxt);WaitBlit();}}
/* zweites Feld: Instrument dieses Parts */
static void partInsBtn(void){char b[8];int k=sel<0?0:song.part[sel].ins,n;const char*q=k?(ins[k].name[0]?ins[k].name:"Instr."):"=SPUR";if(sel<0)return;
  n=slen(q);if(n>6)n=6;mset(b,0,8);mcpy(b,q,n);bevel(0,VY+15,62,13,k?3:4,0);tx(0,VY+18,b,k?6:5,k?3:4,6);{int i;for(i=0;i<4;i++)rect(50+i,VY+20+i,8-2*i,1,k?6:pTxt);WaitBlit();}}
static void laneInfo(int r){Cell*c=pCell(r);int v=0,k=laneGet(c,&v);char b[32];int n=slen(laneL[lane]);
  mset(b,' ',31);b[31]=0;mcpy(b,"Z",1);mcpy(b+1,dec(r,2),2);mcpy(b+4,laneL[lane],n);if(k==1){if(lane==1){char t[4];note3(v,t);mcpy(b+5+n,t,3);}else mcpy(b+5+n,dec(v,3),3);}status(b);}
#define TX0 144          /* linker Rand der Zeitleiste */
static int lastRow(void){int i,e=song.rows;for(i=0;i<song.np;i++)if(song.part[i].st+song.part[i].len>e)e=song.part[i].st+song.part[i].len;return e;}
#define SBX 440
#define SBW 196
static int arVis(void){return (640-TX0)/zoom;}
static void arBar(void){int tot=lastRow()+64,v=arVis(),w,x;if(tot<v)tot=v;w=SBW*v/tot;if(w<8)w=8;x=tot>v?(SBW-w)*arX/(tot-v):0;if(x>SBW-w)x=SBW-w;
  rect(SBX,PY+73,SBW,8,0);rect(SBX+x,PY+74,w,6,4);WaitBlit();}
static void arLane(void){int r;
  if(view==1){char b[24];rect(0,PY+72,640,10,7);WaitBlit();
    if(sel>=0){Part*p=&song.part[sel];mcpy(b,"SPUR . AB ...:..  .. Z",23);b[5]='1'+p->trk;mcpy(b+10,dec(p->st/ROWS,3),3);mcpy(b+14,dec(p->st%ROWS,2),2);mcpy(b+18,dec(p->len,2),2);tx(1,PY+73,b,6,7,23);tx(25,PY+73,laneL[lane],1,7,18);}
    else tx(1,PY+73,"Kein Part gewaehlt. Doppelklick ins Leere = neuer Part",6,7,53);arBar();}
  rect(0,VY+14,62,VH-14,0);laneBtn();partInsBtn();for(r=0;r<ROWS;r++)volBar(r);}
static void laneMenu(void){int i;bevel(0,256-NL*10-4,150,NL*10+4,4,0);for(i=0;i<NL;i++)tx(1,256-NL*10-1+i*10,laneL[i],i==lane?6:5,i==lane?3:4,17);menuOpen=1;}

/* ---------- Spuransicht: freie Parts auf einer Zeitleiste ---------- */
static int ghOn,ghS,ghL,ghT;
static int rowX(int r){return TX0+(r-arX)*zoom;}
static void drawPart(int i){
  Part*p=&song.part[i];int x0=rowX(p->st),x1=rowX(p->st+p->len),y=PY+p->trk*LH,c=i==sel?1:p->st>=song.rows?7:pBar,cx,n;
  if(x1<=TX0||x0>=640)return; if(x0<TX0)x0=TX0;if(x1>640)x1=640;if(x1-x0<2)x1=x0+2;
  if(LH>10)bevel(x0,y,x1-x0,LH-1,c,0);else{rect(x0,y,x1-x0,LH-1,c);rect(x0,y,1,LH-1,6);rect(x1-1,y,1,LH-1,5);WaitBlit();}
  if(p->ins&&x1-x0>10)rect(x1-6,y+1+(LH>10),4,3,2);
  if(!p->name[0])return;
  WaitBlit();cx=(x0+9)>>3;n=(x1-2)/8-cx;if(n>slen(p->name))n=slen(p->name);if(n<1)return;
  tx(cx,y+(LH>10?5:LH==10?1:0),p->name,c==1?5:c==4?pTxt:6,c,n);
}
static void drawLane(int t){
  int y=PY+t*LH,r,i,st=zoom>=4?4:zoom==2?8:16,x;
  rect(TX0,y,640-TX0,LH,0);
  for(r=(arX+st-1)/st*st;(x=rowX(r))<640;r+=st){if(r>song.rows)break;rect(x,y,1,LH-1,r%ROWS?7:3);}
  x=rowX(song.rows);if(x>=TX0&&x<640){rect(x,y,2,LH,2);if(x<638)rect(x+2,y+LH/2,638-x,1,7);}
  x=rowX(curAbs);if(x>=TX0&&x<640&&t==trk)rect(x,y,1,LH,1);
  WaitBlit();for(i=pfrom[t];i<pfrom[t+1];i++)drawPart(pidx[i]);
}
/* Umriss beim Ziehen */
static void ghost(int on,int st,int len,int t){
  if(on==ghOn&&(!on||(st==ghS&&len==ghL&&t==ghT)))return;
  if(ghOn)drawLane(ghT);
  ghOn=on;ghS=st;ghL=len;ghT=t;
  if(on){int x0=rowX(st),x1=rowX(st+len),y=PY+t*LH;if(x0<TX0)x0=TX0;if(x1>640)x1=640;if(x1-x0>=4){rect(x0,y,x1-x0,2,6);rect(x0,y+LH-3,x1-x0,2,6);rect(x0,y,2,LH-1,6);rect(x1-2,y,2,LH-1,6);WaitBlit();}}
}
static int phX=-1;
static void playHead(int abs){int x=rowX(abs);if(x<TX0||x>637)x=-1;if(x==phX)return;if(phX>=0)rect(phX,118,3,2,7);if(x>=0)rect(x,118,3,2,1);phX=x;}
static void arHead(void){int p;rect(0,111,640,9,7);WaitBlit();tx(0,111,"POSITION",6,7,8);
  for(p=(arX+ROWS-1)/ROWS;;p++){int x=rowX(p*ROWS);if(x>608)break;if(ROWS*zoom<32&&(p&3))continue;rect(x,113,1,7,6);WaitBlit();tx((x+9)/8,111,dec(p,3),p==pos?1:p*ROWS<song.rows?6:3,7,3);}phX=-1;}
/* Spurkopf: Nummer, Instrument (Klick = Auswahl), Mute, Solo */
static void laneHead(int t){int y=PY+t*LH,m=uMute>>t&1,o=uSolo>>t&1,h=LH>10?13:LH-1,d=LH>10?3:LH==10?1:0,k=song.tins[t],n;char b[10];const char*q="je Note";
  if(k)q=ins[k].name[0]?ins[k].name:"Instr.";
  n=slen(q);if(n>9)n=9;mset(b,0,10);mcpy(b,q,n);
  rect(0,y,142,LH,0);rect(14,y,84,h,k?7:0);WaitBlit();tx(0,y+d,dec(t+1,1),mute&(1<<t)?3:1,0,1);
  tx(2,y+(LH>10?d:0),b,k?6:3,k?7:0,9);{int i;for(i=0;i<3;i++)rect(89+i,y+d+3+i,6-2*i,1,k?6:3);}
  rect(102,y,18,h,m?1:4);rect(122,y,18,h,o?2:4);WaitBlit();tx(13,y+(LH>10?d:0),"M",5,m?1:4,1);tx(16,y+(LH>10?d:0),"S",5,o?2:4,1);}
static void arAll(void){
  int t; rect(0,PY,640,136,0);WaitBlit();arHead();ghOn=0;
  for(t=0;t<NT;t++){laneHead(t);drawLane(t);}
  arLane();
}
static void arScroll(int x){int m=lastRow()+64-arVis();if(m>MAXROWS-arVis())m=MAXROWS-arVis();if(x>m)x=m;if(x<0)x=0;if(x==arX)return;arX=x;arAll();}
static void arShow(int abs){if(abs<arX||abs>=arX+arVis())arX=abs/ROWS*ROWS;}

/* ---------- Noten-Editor (Klavierrolle) ---------- */
static int rollY(int n){return PY+(RN-1-(n-rollLo))*RH;}
static void rollCur(void){if(view!=2)return;rect(64,211,512,2,0);rect(64+rr*8,211,7,2,6);WaitBlit();}
/* Zeile nach dem Ende der Note in Zeile r: naechste Note, Note-aus oder Part-Ende */
static int noteEnd(int r){int L=pLen();for(r++;r<L;r++)if(pCell(r)->note)break;return r;}
static int rollSel=-1;                       /* angefasste Note: ganz gelb */
static void rollAll(void){
  static const u8 bk[12]={0,1,0,1,0,0,1,0,1,0,1,0}; int i,r,n,L=pLen();char t[4];
  if(sel<0)return;
  rect(0,PY,640,RN*RH,0);
  for(i=0;i<RN;i++){n=rollLo+i;r=rollY(n);if(bk[(n-1)%12]){rect(32,r,20,RH-1,7);rect(64,r,L*8,RH,7);}else rect(32,r,30,RH-1,6);
    if((n-1)%12==0)rect(64,r+RH-1,L*8,1,3);}
  for(r=4;r<L;r+=4)rect(64+r*8-1,PY,1,RN*RH,r&15?5:3);
  if(L<ROWS)rect(64+L*8,PY,(ROWS-L)*8,RN*RH,3);
  bevel(588,PY,20,44,4,0);bevel(588,PY+46,20,45,4,0);for(i=0;i<5;i++){rect(597-i,PY+18+i,2+2*i,1,pTxt);rect(593+i,PY+66+i,10-2*i,1,pTxt);}
  WaitBlit();for(i=0;i<RN;i++){n=rollLo+i;if((n-1)%12==0){note3(n,t);r=rollY(n);if(r>PY+RN*RH-8)r=PY+RN*RH-8;tx(0,r,t,1,0,3);}}
  for(r=0;r<L;r++){Cell*c=pCell(r);int x=64+r*8,e,w,y;
    if(!c->note||c->note==NOTEOFF)continue;
    n=trNote(c->note);e=noteEnd(r);w=(e-r)*8-1;
    if(n<rollLo||n>=rollLo+RN){rect(x,n<rollLo?PY+RN*RH-2:PY,7,2,2);continue;}
    y=rollY(n);                              /* Balken ueber die ganze Laenge, vorne der helle Anfang */
    rect(x,y,w,RH,5);rect(x,y,w-1,RH-1,r==rollSel?1:pBar);
    if(r!=rollSel){rect(x,y,w-1,1,6);rect(x,y,w>6?6:w-1,RH-1,1);}
    if(w>=15&&e<L)rect(x+w-3,y+1,1,RH-3,r==rollSel?5:7);}
  rollCur();
}
static void rollCenter(void){int r,lo=99,hi=0;Cell*c;if(sel<0)return;c=pCell(0);for(r=0;r<pLen();r++,c++)if(c->note&&c->note!=NOTEOFF){int n=trNote(c->note);if(n<lo)lo=n;if(n>hi)hi=n;}
  rollSel=-1;if(hi){rollLo=(lo+hi)/2-RN/2;if(rollLo<1)rollLo=1;if(rollLo>NOTEMAX-RN+1)rollLo=NOTEMAX-RN+1;}}
static void redrawLow(void){ menuOpen=0;if(view==2&&sel<0)view=0;if(view==1)arAll();else{rect(0,PY,640,136,0);WaitBlit();header();renderAll();showPattern();if(view==2)arLane();} }

/* ---------- Panel links ---------- */
static void param(int i,const char*l,const char*v){int y=15+i*12;tx(1,y,l,5,4,11);tx(13,y,v,1,0,4);}
static int partHere(void){int k;if(view&&sel>=0)return sel;findCell(pos*ROWS+row,trk,&k);return k;}
static void leftVals(void){
  int k=partHere();
  param(0,"POSITION",dec(pos,3)); if(!view)param(1,"PART-NR",k<0?"--":hex2(song.part[k].tp));   /* nur in der Patternansicht */
  else{char b[4];int o=k<0?0:song.part[k].trn;b[0]=o<0?'-':o?'+':' ';if(o<0)o=-o;b[1]='0'+o/10;b[2]='0'+o%10;b[3]=0;param(1,"PART-TON",k<0?"--":b);} param(2,"SONGLAENGE",dec(npos(),3));
  param(3,"RASTER",dec(raster,2)); param(4,"TEMPO",dec(song.speed,2)); param(5,"OKTAVE",dec(oct,1));
  param(6,"SCHRITT",dec(step,1)); param(7,"INSTRUMENT",hex2(curIns));
}
typedef struct {s16 x,y,w,h;const char*l;} Btn;
#define BX(i) (212+((i)&1)*94),(13+((i)>>1)*14),92,13
#define NB 16
static void setView(int v);
static const Btn btn[NB]={{BX(0),"SONG >"},{BX(1),"PATTERN >"},{BX(2),"STOP"},{BX(3),"EDIT"},{BX(4),"INSTRUM."},{BX(5),"KLANG"},
 {BX(6),"SAMPLES"},{BX(8),"SONG LADEN"},{BX(9),"SPEICHERN"},{212,83,62,13,"SPUREN"},{212,97,62,13,"NEU"},{336,97,62,13,"ENDE"},{BX(7),"MAKRO"},{336,83,62,13,"MODUS"},{276,83,58,13,"NOTEN"},{276,97,58,13,"SETUP"}};
static void button(int i,int on){const Btn*b=&btn[i];int n=slen(b->l);bevel(b->x,b->y,b->w,b->h,on?3:4,on);
  tx((b->x+b->w/2-n*4+4)/8,b->y+3,b->l,on?6:5,on?3:4,n);}
static int btnOn(int i){return (i==0&&playing==1)||(i==1&&playing==2)||(i==3&&edit)||(i==4&&page==0)||(i==5&&page==1)||(i==6&&page==2)||(i==7&&page==3)||(i==9&&view==1)||(i==14&&view==2)||(i==12&&page==5)||(i==15&&page==6);}
static void buttons(void){int i;for(i=0;i<NB;i++)button(i,btnOn(i));}
static void arrow(int x,int y,int up){pc(x,y,up?'+':'-',5,4);}

/* ---------- Seite rechts: 0 Liste, 1 Klang, 2 Samples, 3 Songs, 4 Block ---------- */
#define RX 51
static void pageClear(const char*t){rect(402,13,236,96,4);bevel(402,13,236,96,-1,1);WaitBlit();tx(RX,15,t,5,4,28);}
static void insLine(int i){int k=insTop+i;char b[2];(void)b;tx(RX,25+i*9+i/8,hex2(k),k==curIns?6:3,k==curIns?3:0,3);
  tx(RX+3,25+i*9+i/8,ins[k].name[0]?ins[k].name:(ins[k].len?"(ohne Namen)":""),k==curIns?6:1,k==curIns?3:0,24);}
static void insList(void){int i;if(page!=0)return;if(curIns<insTop)insTop=curIns;if(curIns>insTop+8)insTop=curIns-8;if(insTop>NINS-9)insTop=NINS-9;
  for(i=0;i<9;i++)insLine(i);}
static const char*const kl[10]={"LAUTST","TON","FEIN","ABKL.","BIS","AUSKL.","VIB.AB","VIB.SP","VIB.TF","LOOP"};
static int kval(int i){Ins*q=&ins[curIns];return i==0?q->vol:i==1?q->trans:i==2?q->fine:i==3?q->decS:i==4?q->decT:i==5?q->rel:i==6?q->vDel:i==7?q->vSpd:i==8?q->vDep:q->ll!=0;}
static void klVals(void){int i;for(i=0;i<10;i++){int x=RX+(i&1)*14,y=26+(i>>1)*10;tx(x,y,kl[i],5,4,7);
    if(i==9)tx(x+7,y,kval(9)?" AN":"AUS",1,0,3);else tx(x+7,y,dec(kval(i),3),1,0,3);arrow(x+11,y,0);arrow(x+12,y,1);}}
static void wave(void){Ins*q=&ins[curIns];int i;rect(408,78,224,30,0);
  if(q->data&&q->len){SetAPen(rp,2);for(i=0;i<224;i++){u32 a=(q->len>>8)*i+((q->len&255)*i>>8),n=q->len>>8;int lo=127,hi=-128,k;
      if(a>=q->len)a=q->len-1; if(n<1)n=1;if(n>24)n=24;for(k=0;k<(int)n&&a+k<q->len;k++){int s=q->data[a+k];if(s<lo)lo=s;if(s>hi)hi=s;}
      RectFill(rp,408+i,93-hi*14/128,408+i,93-lo*14/128);}
    if(q->ll){int x=q->ls/((q->len>>8)+1);if(x<224)rect(408+x,78,1,30,1);}}
  WaitBlit();}
static void klPage(void){char t[30];mset(t,0,30);mcpy(t,"KLANG ",6);mcpy(t+6,hex2(curIns),2);t[8]=' ';mcpy(t+9,ins[curIns].name,20);t[28]=0;pageClear(t);klVals();wave();}

/* Dateien */
typedef struct {u8 dir;char n[31];} Ent;
static Ent*ent; static u16*eidx; static int nent,etop; static char path[2][160];
#define MAXENT 600
static u8 fibBuf[268]; static u8*fib;
static int ci(int c){return c>='a'&&c<='z'?c-32:c;}
static int ecmp(const Ent*a,const Ent*b){int i;if(a->dir!=b->dir)return a->dir?-1:1;for(i=0;;i++){int x=ci(a->n[i]),y=ci(b->n[i]);if(x!=y)return x-y;if(!x)return 0;}}
static int isInfo(const char*s){int n=slen(s);return n>5&&ci(s[n-5])=='.'&&ci(s[n-4])=='I'&&ci(s[n-3])=='N'&&ci(s[n-2])=='F'&&ci(s[n-1])=='O';}
static int isMdat(const char*s){return ci(s[0])=='M'&&ci(s[1])=='D'&&ci(s[2])=='A'&&ci(s[3])=='T'&&s[4]=='.';}
static int isMod(const char*s){int n=slen(s);return (ci(s[0])=='M'&&ci(s[1])=='O'&&ci(s[2])=='D'&&s[3]=='.')||(n>4&&s[n-4]=='.'&&ci(s[n-3])=='M'&&ci(s[n-2])=='O'&&ci(s[n-1])=='D');}
static int readDir(void){
  u32 l=Lock((u32)path[page==3],-2);int g,i,j;nent=etop=0;if(!l)return 0;
  if(Examine(l,(u32)fib))while(nent<MAXENT&&ExNext(l,(u32)fib)){
    Ent*e=&ent[nent];e->dir=(s32)g32(fib+4)>0;mcpy(e->n,fib+8,30);e->n[30]=0;
    if(isInfo(e->n)||(page==3&&!e->dir&&!isMdat(e->n)&&!isMod(e->n)))continue; eidx[nent]=nent;nent++;}
  UnLock(l);
  for(g=nent/2;g>0;g/=2)for(i=g;i<nent;i++){u16 k=eidx[i];for(j=i;j>=g&&ecmp(&ent[k],&ent[eidx[j-g]])<0;j-=g)eidx[j]=eidx[j-g];eidx[j]=k;}
  return 1;
}
static void fileList(void){int i;char*p=path[page==3];int n=slen(p);
  tx(RX,15,n>20?p+n-20:p,5,4,20);tx(RX+21,15,"ZURUECK",6,3,7);
  for(i=0;i<9;i++){int k=etop+i;Ent*e=k<nent?&ent[eidx[k]]:0;
    tx(RX,25+i*9+i/8,e?e->n:"",e&&e->dir?2:1,0,25);}
  rect(615,25,15,82,0);if(nent>9){int h=82*9/nent;if(h<5)h=5;rect(617,25+(82-h)*etop/(nent-9),11,h,4);}WaitBlit();}
static const char*const bl[15]={"NEU","KOPIEREN","EINFUEGEN","LOESCHEN","TEILEN","TRENNEN","TON +","TON -","ZURUECK","OKTAVE +","OKTAVE -","ZOOM","POS.x2","POS.EINF.","POS.LOE."};
static void blkPage(void){int i;pageClear("PART  Rechtsklick = Name");for(i=0;i<15;i++){int x=406+(i%3)*77,y=26+(i/3)*16,n=slen(bl[i]);bevel(x,y,75,15,4,0);tx((x+39-n*4+3)/8,y+4,bl[i],5,4,n);}}
static const char*const mn[0x32]={"DMAoff+Reset","DMAon","SetBegin","SetLen","Wait","Loop","Cont","STOP","AddNote","SetNote","Reset","Portamento","Vibrato","AddVolume","SetVolume","Envelope",
 "Loop KeyUp","AddBegin","AddLen","DMAoff","Wait KeyUp","GoSub","Return","SetPeriod","SampleLoop","OneShot","Wait DMA","RandomPlay","SplitKey","SplitVol","RandomMask","PrevNote",
 0,"PlayMacro","SID setbeg","SID setlen","SID 3 ofs","SID 3 frq","SID 2 ofs","SID 2 frq","SID 1","SID stop",0,0,0,0,0,0,"Same Branch","Key up"};
static const char*const mh[0x20]={"aa: 1=spaeter  ..bbbb Lautst.","Ton starten","aaaaaa Anfang im Sample","..aaaa Laenge in Worten","..aaaa Ticks warten","aa mal nach Schritt bbbb","aa Makro, bbbb Schritt","Makro-Ende",
 "aa Halbtoene, bbbb fein","aa feste Note, bbbb fein","Effekte aus","aa Tempo, bbbb Schrittweite","aa Tempo, ....bb Tiefe","....aa + Notenlautst.","....aa Lautstaerke","aa Schritt bb Takt cc Ziel",
 "wie Loop, bis Note aus","aa mal, bbbb Bytes weiter","..aaaa Worte mehr","Ton aus","warten bis Note aus","aa Makro, bbbb Schritt","zurueck aus GoSub","..aaaa Periode","aaaaaa Bytes weiter","Sample nur einmal","..aaaa Durchlaeufe","ohne Wirkung","ab Note aa: Schritt bbbb","ab Lautst. aa: Schritt","ohne Wirkung","vorige Note"};
static int mkSel,mkCol,mkTop; static u8 mkT[MSTEPS*4];
static u8*mkGet(void){if(ins[curIns].own)return mrel[curIns];mset(mkT,0,sizeof mkT);genMacro(curIns,0,0,mkT);return mkT;}
static int mkLen(const u8*m){int n=MSTEPS;while(n>1&&!g32(m+n*4-4))n--;return n;}
static void mkList(void){int i,k;u8*m=mkGet();int n=mkLen(m);char a[8];
  if(mkSel>=n)mkSel=n-1;if(mkSel<mkTop)mkTop=mkSel;if(mkSel>mkTop+7)mkTop=mkSel-7;if(mkTop>n-8)mkTop=n-8;if(mkTop<0)mkTop=0;
  for(i=0;i<8;i++){int s=mkTop+i,y=25+i*9+i/8,on=s==mkSel&&textMode==2;const u8*c=m+s*4;int op=c[0]&0x3f;
    if(s>=n){tx(RX,y,"",1,0,25);continue;}
    tx(RX,y,hex2(s),3,0,3);tx(RX+3,y,hex2(c[0]),2,0,3);tx(RX+6,y,op<0x32&&mn[op]?mn[op]:"?",on?6:1,0,13);
    for(k=0;k<6;k++)a[k]=hexd[(c[1+k/2]>>(k&1?0:4))&15];a[6]=0;tx(RX+19,y,a,2,0,6);
    if(on){int x=mkCol<2?3+mkCol:17+mkCol;pc(RX+x,y,mkCol<2?hexd[(c[0]>>(mkCol?0:4))&15]:a[mkCol-2],0,1);}}
  {int op=m[mkSel*4]&0x3f;tx(RX,99,textMode==2?(op<0x20?mh[op]:""):"Zeile anklicken = bearbeiten",5,4,28);}
  rect(615,25,15,72,0);if(n>8){int h=72*8/n;rect(617,25+(72-h)*mkTop/(n-8),11,h,4);}WaitBlit();}
static void mkPage(void){char t[30];mcpy(t,"MAKRO ..",9);mcpy(t+6,hex2(curIns),2);pageClear(t);tx(RX+10,15,ins[curIns].own?"EIGEN  > AUTOMATIK":"AUTOMATISCH",ins[curIns].own?6:7,ins[curIns].own?3:4,18);mkList();}
/* Einstellungen: Farbschema und Rate des Mischers (nur 7- und 8-Spur-Betrieb) */
static void setupPage(void){int i,n;static const char*const r[4]={"11 kHz","17 kHz","22 kHz","28 kHz"};
  pageClear("FARBEN");
  for(i=0;i<NTH;i++){int x=406+(i&1)*115,y=25+(i>>1)*14,on=cfg[2]==i;n=slen(theme[i].n);bevel(x,y,113,13,on?3:4,on);tx((x+57-n*4+4)/8,y+3,theme[i].n,on?6:5,on?3:4,n);}
  tx(RX,71,"KLANG BEI 7 UND 8 SPUREN",5,4,28);
  for(i=0;i<4;i++){int x=406+i*57,on=cfg[3]==i;bevel(x,81,56,13,on?3:4,on);tx((x+28-24+4)/8,84,r[i],on?6:5,on?3:4,6);}
  tx(RX,98,"hoeher = klarer, mehr Last",7,4,28);}
static void useTheme(void){mcpy(pal,theme[cfg[2]].c,16);{int d=theme[cfg[2]].dark;pTxt=d?6:5;pDim=d?3:7;pBar=d?3:4;}if(scr)LoadRGB4((u8*)scr+44,pal,8);}
static void useRate(void){int i;Disable();mper=mixP[cfg[3]];for(i=0;i<5;i++)if(mv[i].per)mv[i].inc=((u32)mper<<16)/(u32)mv[i].per;if(MIX)CUSTOM[0xd6/2]=mper;Enable();}
static void cfgIo(int wr){u32 h=Open((u32)"PROGDIR:SimpleTracker.cfg",wr?1006:1005);u8 b[4];if(!h)return;
  if(wr)Write(h,cfg,4);else if(Read(h,b,4)==4&&b[0]=='S'&&b[1]=='T'){cfg[2]=b[2]<NTH?b[2]:0;cfg[3]=b[3]<4?b[3]:1;}Close(h);}
static void showPage(void){
  switch(page){case 0:pageClear("INSTRUMENTE");insList();break;case 1:klPage();break;case 5:mkPage();break;
  case 4:blkPage();break; case 6:setupPage();break;
  default:pageClear("");status("Lese Verzeichnis...");if(!readDir()){status("Verzeichnis nicht gefunden");}else status("");fileList();}
}
static void title(void){tx(1,2,"SIMPLE TRACKER " VERSION,5,4,19);tx(20,2,"NAME",7,4,5);tx(25,2,song.name,textMode?6:1,textMode?5:0,21);}
static void drawAll(void){
  int i;rect(0,0,640,111,4);bevel(0,0,640,12,-1,0);bevel(0,12,208,99,-1,0);title();status("Bereit");leftVals();
  for(i=0;i<8;i++){arrow(19,15+i*12,0);arrow(22,15+i*12,1);bevel(148,13+i*12,18,12,-1,0);bevel(172,13+i*12,18,12,-1,0);}
  buttons();showPage();redrawLow();
}

/* ---------- Player-Steuerung ---------- */
static void setMacro(int i){static u8 m[MSTEPS*4];mset(m,0,sizeof m);genMacro(i,(u32)ins[i].data,(u32)pool,m);Disable();mcpy(macros[i],m,sizeof m);Enable();}
static void stopPlay(void){Disable();playing=0;playerReset();Enable();buttons();}
static void startPlay(int m,int r){int a=pos*ROWS+r;if(a>=song.rows)a=0;Disable();playing=0;playerReset();plLo=0;plHi=song.rows;if(m==2){plLo=pos*ROWS;plHi=mn64(plLo+ROWS,song.rows);}plAbs=a;plTick=0;playing=m;Enable();buttons();}
static void audition(const Cell*c){u8 b[16];int n=rowCmds(c,trk,b,0),k;Disable();for(k=0;k<n;k++)patCmd(b+k*4);Enable();}
static void freeSample(int i){Ins*q=&ins[i];int v;s8*d=q->data;u32 n=q->len;
  Disable();for(v=0;v<NT;v++)if(vo[v].mac==macros[i]||ins[i].own){vo[v].state=0;vo[v].dmaW=-1;vo[v].vol=0;vo[v].eFlag=0;vo[v].abC=0;hwOff(1<<v);hwStart(v,emptySample);hwLen(v,1);}
  offLater=0;q->data=0;q->len=q->ls=q->ll=0;Enable();if(q->pool)q->own=q->pool=0;setMacro(i);if(d)FreeMem(d,n);}
static void freePool(void){if(pool)FreeMem(pool,poolLen);pool=0;poolLen=0;}
static void newSong(void){int i;stopPlay();for(i=0;i<NINS;i++)if(ins[i].data){FreeMem(ins[i].data,ins[i].len);ins[i].data=0;}
  freePool();insClear();Disable();songClear();mixMode();Enable();makeTmpl();mute=uMute=uSolo=0;nUndo=0;for(i=0;i<NINS;i++)setMacro(i);
  pos=row=trk=fld=arX=curAbs=rr=0;sel=-1;curIns=1;dirty=0;}

/* ---------- Dateien laden/speichern ---------- */
static void join(char*o,const char*d,const char*n){int k=slen(d);mcpy(o,d,k);if(k&&o[k-1]!=':'&&o[k-1]!='/')o[k++]='/';mcpy(o+k,n,slen(n)+1);}
static char fn[240];
static u8*loadFile(const char*f,u32*n){
  u32 l=Lock((u32)f,-2),h;u8*b;if(!l)return 0;if(!Examine(l,(u32)fib)){UnLock(l);return 0;}UnLock(l);
  *n=g32(fib+124);if(!*n||*n>0x200000)return 0;b=(u8*)AllocMem(*n,ANY);if(!b)return 0;
  h=Open((u32)f,1005);if(!h||Read(h,b,*n)!=(s32)*n){if(h)Close(h);FreeMem(b,*n);return 0;}Close(h);return b;}
static void loadSample(const char*name){
  u32 n;u8*b;Ins t;u32 st;s8*c;Ins*q=&ins[curIns];
  join(fn,path[0],name);status("Lade Sample...");b=loadFile(fn,&n);if(!b){status("Sample nicht ladbar");return;}
  st=parseSample(b,n,&t);c=t.len>=2?(s8*)AllocMem(t.len,CHIP):0;
  if(!c){FreeMem(b,n);status(t.len<2?"Leeres Sample":"Zu wenig Chip-RAM");return;}
  mcpy(c,b+st,t.len);FreeMem(b,n);freeSample(curIns);
  q->len=t.len;q->ls=t.ls;q->ll=t.ll;q->data=c;if(!q->vol)q->vol=64;mset(q->name,0,22);mcpy(q->name,name,slen(name)>21?21:slen(name));
  setMacro(curIns);dirty=1;if(view==1&&!popKind){int t;for(t=0;t<NT;t++)laneHead(t);}tx(48,2,hex2(curIns),5,4,3);tx(51,2,q->name,5,4,28);
}
static void songFile(char*o,const char*pre){char t[32];int i,k=slen(pre);mcpy(t,pre,k);for(i=0;song.name[i]&&i<24;i++){int c=song.name[i];t[k+i]=(c==':'||c=='/'||c==' ')?'_':c;}t[k+i]=0;join(o,path[1],t);}
static int save(int force){
  u32 n,h,i;u8*o;int ok=1;static const u32 zero=0;
  if(!song.name[0]){status("Bitte erst einen Namen eingeben");return 1;}
  songFile(fn,"mdat.");if(!force&&(h=Lock((u32)fn,-2))){UnLock(h);status("Existiert! Nochmal = ersetzen");return 0;}
  n=exportMdat(0);if(!n){status("Zu viel Verschiedenes fuer TFMX");return 1;}
  o=(u8*)AllocMem(n,ANY);if(!o){status("Zu wenig Speicher");return 1;}
  status("Speichere...");exportMdat(o);
  h=Open((u32)fn,1006);if(!h||Write(h,o,n)!=(s32)n)ok=0;if(h)Close(h);FreeMem(o,n);
  if(ok){songFile(fn,"smpl.");h=Open((u32)fn,1006);if(!h||Write(h,(P)&zero,4)!=4)ok=0;
    if(ok&&poolLen&&Write(h,pool,poolLen)!=(s32)poolLen)ok=0;for(i=0;ok&&i<NINS;i++)if(ins[i].len&&Write(h,ins[i].data,ins[i].len)!=(s32)ins[i].len)ok=0;if(h)Close(h);}
  status(ok?"Gespeichert: mdat + smpl":"FEHLER beim Speichern!");if(ok)dirty=0;return 1;
}
static void modProg(int p,int n){status("Rechne MOD...");tx(62,2,dec(p+1,3),5,4,3);tx(66,2,dec(n,3),5,4,3);}
static int saveMod(int force){
  u32 h,n,cap,i;u8*o;int ok=1,anh=!poolLen;static const u32 zero=0;char m[32];
  if(!song.name[0]){status("Bitte erst einen Namen eingeben");return 1;}
  songFile(fn,"mod.");if(!force&&(h=Lock((u32)fn,-2))){UnLock(h);status("Existiert! Nochmal = ersetzen");return 0;}
  cap=1084+(u32)mn64(npos(),100)*ROWS*4*modNt();o=(u8*)AllocMem(cap,ANY);if(!o){status("Zu wenig Speicher");return 1;}
  stopPlay();sim=1;n=exportMod(o,cap,modProg);sim=0;playerReset();
  if(!n){FreeMem(o,cap);status("Zu viele Patterns fuer MOD");return 1;}
  status("Speichere MOD...");h=Open((u32)fn,1006);if(!h||Write(h,o,n)!=(s32)n)ok=0;FreeMem(o,cap);
  for(i=1;ok&&i<32;i++){MSmp*q=&msI[i];u32 k=0;if(!q->len)continue;if(!q->ll){if(Write(h,(P)&zero,2)!=2)ok=0;k=2;}if(q->len>k&&Write(h,(P)(q->d+k),q->len-k)!=(s32)(q->len-k))ok=0;n+=q->len;}
  if(lastIns()>31)anh=0;
  if(ok&&anh){Out w;u8 e[8];int li=lastIns();w.o=0;w.n=0;eChunk(&w,li);cap=w.n+1;o=(u8*)AllocMem(cap,ANY);
    if(o){w.o=o;w.n=0;eChunk(&w,li);if(w.n&1)eb(&w,"",1);p32(e,0x5354524b);p32(e+4,n);if(Write(h,o,w.n)!=(s32)w.n||Write(h,e,8)!=8)ok=0;FreeMem(o,cap);}else anh=0;}
  if(h)Close(h);
  if(!ok){status("FEHLER beim Speichern!");return 1;}
  if(anh)dirty=0;
  if(modLost||modFold){mcpy(m,"MOD ok, ... Werte angepasst",28);i=modLost+modFold;mcpy(m+8,dec(i>999?999:i,3),3);status(m);}else status(anh?"MOD gespeichert":"MOD ok (nur Noten+Samples)");
  return 1;
}
static void loadMod(const char*name){
  u32 n,so=0,at,i;u8*b;int r,ok=1;static s8*od[NINS];static u32 ol[NINS];s8*op=pool;u32 opl=poolLen;(void)name;
  status("Lade MOD...");b=loadFile(fn,&n);if(!b){status("MOD nicht ladbar");return;}
  stopPlay();for(i=0;i<NINS;i++){od[i]=ins[i].data;ol[i]=ins[i].len;}
  modLost=0;r=importMod(b,n,&so);if(!r){FreeMem(b,n);status("Unbekanntes MOD-Format");return;}
  for(i=0;i<NINS;i++){if(od[i])FreeMem(od[i],ol[i]);ins[i].data=0;}
  if(op)FreeMem(op,opl);pool=0;poolLen=0;at=so;
  for(i=0;i<NINS;i++){Ins*q=&ins[i];u32 l=q->len;if(i&&i<32&&l){if(at+l>n){l=at<n?(n-at)&~1:0;q->len=l;if(q->ls+q->ll>l)q->ls=q->ll=0;}
      if(l){q->data=(s8*)AllocMem(l,CHIP);if(q->data)mcpy(q->data,b+at,l);else ok=0;at+=l;}}
    if(!q->data)q->len=q->ls=q->ll=0;setMacro(i);}
  FreeMem(b,n);Disable();mixMode();Enable();makeTmpl();mute=uMute=uSolo=0;nUndo=0;pos=row=trk=fld=arX=curAbs=rr=0;sel=-1;curIns=1;dirty=0;drawAll();
  status(!ok?"Zu wenig Chip-RAM fuer Samples":r==2?"MOD geladen, aber gekuerzt":modLost?"MOD geladen, Effekte fehlen":"MOD geladen");
}
static void loadSong(const char*name){
  u32 n,h,i,opl=poolLen,sl=0;u8*b;int r,fremd=0;static s8*od[NINS];static u32 ol[NINS];s8*op=pool;
  join(fn,path[1],name);if(isMod(name)){loadMod(name);return;}status("Lade Song...");b=loadFile(fn,&n);if(!b){status("Song nicht ladbar");return;}
  {int k=slen(fn)-slen(name);fn[k]+='s'-'m';fn[k+1]+='m'-'d';fn[k+2]+='p'-'a';fn[k+3]+='l'-'t';}
  h=Lock((u32)fn,-2);if(h){if(Examine(h,(u32)fib))sl=g32(fib+124);UnLock(h);}
  stopPlay();for(i=0;i<NINS;i++){od[i]=ins[i].data;ol[i]=ins[i].len;}
  r=importMdat(b,n);
  if(r<0){if(!sl||sl>0x200000){FreeMem(b,n);status("smpl-Datei fehlt");return;}
    status("Setze fremdes TFMX um...");fremd=1;r=convert(b,n,sl);}
  FreeMem(b,n);
  if(r<1){status("Keine lesbare TFMX-Datei");return;}
  for(i=0;i<NINS;i++){if(od[i])FreeMem(od[i],ol[i]);ins[i].data=0;}
  if(op)FreeMem(op,opl);pool=0;
  h=Open((u32)fn,1005);i=h!=0;if(h&&!fremd)Read(h,&n,4);
  if(poolLen){pool=(s8*)AllocMem(poolLen,CHIP);if(!pool||!h||Read(h,pool,poolLen)!=(s32)poolLen){i=0;if(pool)FreeMem(pool,poolLen);pool=0;poolLen=0;}else if(poolLen>4)*(u32*)pool=0;}
  {int ok=i;for(i=0;i<NINS;i++){Ins*q=&ins[i];if(q->len&&ok){q->data=(s8*)AllocMem(q->len,CHIP);
      if(!q->data||Read(h,q->data,q->len)!=(s32)q->len){ok=0;if(q->data)FreeMem(q->data,q->len);q->data=0;}}
    if(!q->data)q->len=q->ls=q->ll=0;
    if(q->pool&&!pool)q->own=q->pool=0;
    setMacro(i);}
  if(h)Close(h);Disable();mixMode();Enable();makeTmpl();mute=uMute=uSolo=0;nUndo=0;pos=row=trk=fld=arX=curAbs=rr=0;sel=-1;curIns=1;dirty=0;drawAll();
  status(!ok?"Samples fehlen/zu wenig RAM":r==2?"Umgesetzt, aber gekuerzt":fremd?"Fremdes TFMX umgesetzt":"Song geladen");}
}

/* ---------- Bedienung ---------- */
static void go(int r){int L=winLen();while(r<0)r+=L;while(r>=L)r-=L;row=r;showPattern();}
static void setPos(int p){if(p<0)p=0;if(p>=npos())p=npos()-1;pos=p;
  if(playing==1){Disable();plAbs=p*ROWS;plTick=0;Enable();}else if(playing==2)stopPlay();
  if(row>=winLen())row=0;curAbs=p*ROWS;leftVals();
  if(view==1){arShow(curAbs);arAll();}else if(!view){header();renderAll();showPattern();}}
static const u8 rs[7]={1,2,4,8,16,32,64};
static void change(int i,int d){
  int v,k;
  switch(i){
  case 0:setPos(pos+d);return;
  case 1:k=partHere();if(view&&k>=0){v=song.part[k].trn+d;v=v<-36?-36:v>36?36:v;if(v==song.part[k].trn)return;pushUndo();Disable();song.part[k].trn=v;partsChanged();Enable();dirty=1;leftVals();if(view==1)drawLane(song.part[k].trk);else{rollCenter();rollAll();}return;}
    if(k<0){if(view)return;if(!editCell(pos*ROWS+row,trk))return;k=edPart;}else{pushUndo();v=song.part[k].tp;
      {int n=0,free=0;do{v+=d<0?-1:1;if(v<0)v=NTP-1;if(v>=NTP)v=0;if(!tpEmpty(v)||tpUsed(v))break;if(!free){free=1;break;}}while(++n<NTP);}
      Disable();song.part[k].tp=v;partsChanged();Enable();}
    dirty=1;leftVals();redrawLow();return;
  case 2:v=npos()+d;v=v<1?1:v>NPOS?NPOS:v;Disable();song.rows=v*ROWS;if(plHi>song.rows||playing==1)plHi=song.rows;if(plAbs>=plHi)plAbs=0;Enable();dirty=1;if(pos>=npos())setPos(npos()-1);if(row>=winLen())row=0;if(view==1)arAll();else if(!view)showPattern();break;
  case 3:for(v=0;v<6&&rs[v]<raster;)v++;v+=d<0?-1:1;raster=rs[v<0?0:v>6?6:v];break;
  case 4:v=song.speed+d;song.speed=v<1?1:v>31?31:v;dirty=1;break;
  case 5:v=oct+d;oct=v<0?0:v>2?2:v;break;
  case 6:v=step+d;step=v<0?0:v>9?9:v;break;
  case 7:v=curIns+d;curIns=v<1?1:v>=NINS?NINS-1:v;if(page==0)insList();if(page==1)klPage();if(page==5){mkSel=mkTop=0;mkPage();}break;
  }
  leftVals();
}
static void klChange(int i,int d){Ins*q=&ins[curIns];int v=kval(i)+d;
  if(q->own){status("Eigenes Makro: Seite MAKRO");return;}
  switch(i){case 0:q->vol=v<0?0:v>64?64:v;break;case 1:q->trans=v<-24?-24:v>24?24:v;break;case 2:q->fine=v<-64?-64:v>64?64:v;break;
  case 3:q->decS=v<0?0:v>64?64:v;break;case 4:q->decT=v<0?0:v>64?64:v;break;case 5:q->rel=v<0?0:v>64?64:v;break;
  case 6:q->vDel=v<0?0:v>99?99:v;break;case 7:q->vSpd=v<0?0:v>30?30:v;break;case 8:q->vDep=v<0?0:v>60?60:v;break;
  case 9:if(q->ll)q->ls=q->ll=0;else if(q->len>=4){q->ls=0;q->ll=q->len;}wave();}
  dirty=1;setMacro(curIns);klVals();}
static void setPage(int p){page=p;buttons();showPage();}
static void setMute(void){int t,m=uSolo?~uSolo&127:uMute,neu=m&~mute;mute=m;Disable();for(t=0;t<NT;t++)if(neu&(1<<t)){vo[t].state=0;vo[t].dmaW=-1;vo[t].vol=0;vo[t].eFlag=0;}Enable();
  if(view==1)for(t=0;t<NT;t++)laneHead(t);else header();}
#define NU 12
typedef struct {Song s;s16 tp;Cell c[ROWS];} Undo;
static Undo undo_[NU]; static u8 uo[NU]={0,1,2,3,4,5,6,7,8,9,10,11};
#define undo(i) undo_[uo[i]]
static void pushUndo(void){int i;if(nUndo==NU){u8 f=uo[0];for(i=1;i<NU;i++)uo[i-1]=uo[i];uo[NU-1]=f;nUndo--;}undo(nUndo).tp=-1;mcpy(&undo(nUndo).s,&song,sizeof(Song));nUndo++;}
static void pushCol(int k){pushUndo();undo(nUndo-1).tp=k;mcpy(undo(nUndo-1).c,cells[k],sizeof undo(0).c);}
static void popUndo(void){char nm[24];int m=song.mode,st=-1,sk=0;if(sel>=0){st=song.part[sel].tp;sk=song.part[sel].trk;}if(!nUndo){status("Nichts zum Zurueckholen");return;}mcpy(nm,song.name,24);Disable();nUndo--;mcpy(&song,&undo(nUndo).s,sizeof(Song));song.mode=m;if(undo(nUndo).tp>=0)mcpy(cells[undo(nUndo).tp],undo(nUndo).c,sizeof undo(0).c);mcpy(song.name,nm,24);partsChanged();
  if(playing==1)plHi=song.rows;if(plAbs>=plHi)plAbs=plLo;Enable();{int i;sel=-1;if(st>=0)for(i=0;i<song.np;i++)if(song.part[i].tp==st&&(sel<0||song.part[i].trk==sk))sel=i;}if(view==2&&sel<0)view=0;if(pos>=npos())pos=npos()-1;if(row>=winLen())row=0;if(rr>=pLen())rr=0;dirty=1;buttons();leftVals();redrawLow();status("Zurueckgeholt");}
static int snap(int r){return (r+raster/2)/raster*raster;}
static int clipOk;static Part clip1;
/* Nach dem Aendern von Parts: Spieler und Anzeige nachziehen */
static void apply(int t,int u){int or_=npos();grow(0);partsChanged();if(playing==1)plHi=song.rows;Enable();dirty=1;leftVals();(void)or_;
  if(t<0)arAll();else{drawLane(t);if(u!=t)drawLane(u);arHead();arLane();}}
static void dropPart(int i,int st,int t,int copy){
  Part*p=&song.part[i];int ot=p->trk,or_=song.rows;
  if(st<0)st=0;if(st+p->len>MAXROWS)st=MAXROWS-p->len; if(st==p->st&&t==p->trk&&!copy)return;
  pushUndo();Disable();
  if(copy){Part q=*p;i=addPart(st,q.len,q.off,t,q.tp,q.trn);if(i<0){Enable();status("Zu viele Parts");return;}likePart(i,&q);}
  else{p->st=st;p->trk=t;i=topPart(i);}
  sel=i;trk=t;grow(st+song.part[i].len);curAbs=st;apply(or_!=song.rows?-1:ot,t);status(copy?"Part kopiert":"Part verschoben");
}
static void sizePart(int i,int st,int len){Part*p=&song.part[i];if(st==p->st&&len==p->len)return;pushUndo();Disable();p->off+=st-p->st;p->st=st;p->len=len;{int o=song.rows;grow(st+len);apply(o!=song.rows?-1:p->trk,p->trk);}status("Part-Laenge geaendert");}
static void freshPart(int abs,int t){int i,k,hi=abs+ROWS,o=song.rows;
  for(i=0;i<song.np;i++){Part*p=&song.part[i];if(p->trk==t&&p->st>abs&&p->st<hi)hi=p->st;}
  if(hi>MAXROWS)hi=MAXROWS;if(hi<=abs)return;pushUndo();k=newTp();if(k==NONE)return;Disable();i=addPart(abs,hi-abs,0,t,k,0);if(i<0){Enable();status("Zu viele Parts");return;}
  sel=i;grow(hi);apply(o!=song.rows?-1:t,t);}
static void blkAct(int i,int right){
  Part*p=sel>=0?&song.part[sel]:0;int v,k,t,o=song.rows;
  if(!p&&(i==1||(i>=3&&i<=7)||i==9||i==10)){status("Erst einen Part anklicken");return;}
  switch(i){
  case 0:freshPart(curAbs,trk);return;
  case 1:clip1=*p;clipOk=1;curAbs=p->st+p->len;drawLane(trk);status("Kopiert, Marke steht dahinter");return;
  case 2:if(!clipOk){status("Erst einen Part kopieren");return;}if(curAbs+clip1.len>MAXROWS)return;pushUndo();Disable();k=addPart(curAbs,clip1.len,clip1.off,trk,clip1.tp,clip1.trn);if(k<0){Enable();status("Zu viele Parts");return;}
    likePart(k,&clip1);sel=k;curAbs+=clip1.len;grow(curAbs);apply(o!=song.rows?-1:trk,trk);return;
  case 3:pushUndo();t=p->trk;Disable();delPart(sel);sel=-1;apply(t,t);status("Part geloescht");return;
  case 4:if(curAbs<=p->st||curAbs>=p->st+p->len){status("Marke in den Part setzen (Klick)");return;}if(song.np>=NPART)return;
    pushUndo();Disable();{Part q=*p;v=curAbs-q.st;p->len=v;k=addPart(curAbs,q.len-v,q.off+v,q.trk,q.tp,q.trn);likePart(k,&q);sel=k;}apply(trk,trk);status("Part geteilt");return;
  case 5:pushUndo();v=newTp();if(v==NONE)return;mcpy(cells[v],cells[p->tp],sizeof cells[v]);Disable();p->tp=v;apply(p->trk,p->trk);status("Part ist jetzt unabhaengig");return;
  case 6:case 7:case 9:case 10:v=p->trn+(i==6?1:i==7?-1:i==9?12:-12);if(v>36||v<-36)return;pushUndo();Disable();p->trn=v;apply(p->trk,p->trk);return;
  case 8:popUndo();return;
  case 11:{int c=arX;zoom=right?(zoom>1?zoom/2:1):(zoom<8?zoom*2:1);c=sel>=0?p->st-16:curAbs-16;arX=c<0?0:c;arAll();}return;
  case 12:case 13:if(song.rows+ROWS>MAXROWS){status("Maximale Laenge erreicht");return;}
    {int at=(pos+(i==12))*ROWS,n=song.np;pushUndo();Disable();for(k=0;k<n;k++)if(song.part[k].st>=at)song.part[k].st=mn64(song.part[k].st+ROWS,MAXROWS-song.part[k].len);
      if(i==12)for(k=0;k<n;k++){Part q=song.part[k];if(q.st>=pos*ROWS&&q.st<at){int z=addPart(q.st+ROWS,q.len,q.off,q.trk,q.tp,q.trn);if(z>=0)likePart(z,&q);}}
      song.rows=mn64(song.rows+ROWS,MAXROWS);apply(-1,0);status(i==12?"Position verdoppelt":"Leere Position eingefuegt");}return;
  case 14:if(npos()<2)return;pushUndo();Disable();for(k=song.np-1;k>=0;k--){Part*q=&song.part[k];if(q->st>=(pos+1)*ROWS)q->st-=ROWS;else if(q->st>=pos*ROWS)delPart(k);}
    sel=-1;song.rows=song.rows>2*ROWS?song.rows-ROWS:ROWS;if(pos>=npos())pos=npos()-1;apply(-1,0);status("Position geloescht");return;
  }
}
static int confirmed(int id,const char*m){if(confirmId==id){confirmId=0;return 1;}confirmId=id;status(m);return 0;}
static void setView(int v){int op=page;
  if(v==2&&sel<0){int k;Cell*c=findCell(pos*ROWS+row,trk,&k);(void)c;if(k<0){pushUndo();k=newPartAt(pos*ROWS+row,trk);}if(k<0)return;sel=k;}
  if(view==0&&v==1){int k;curAbs=pos*ROWS;findCell(pos*ROWS+row,trk,&k);sel=k;arShow(curAbs);}
  if(view&&!v&&sel>=0){Part*p=&song.part[sel];trk=p->trk;if(!playing){pos=p->st/ROWS;if(pos>=npos())pos=npos()-1;row=p->st%ROWS;}}
  view=v;if(v==1)page=4;else if(page==4)page=0;
  if(row>=winLen())row=0;if(v==2){if(rr>=pLen())rr=0;rollCenter();}buttons();if(page!=op)showPage();leftVals();redrawLow();}
/* kleine Auswahlmenues bei den Knoepfen */
static const char*const pm1[3]={"4 Spuren: TFMX oder MOD","7 Spuren: TFMX","8 Spuren: MOD"},*const pm2[2]={"als TFMX (mdat + smpl)","als MOD (mod.name)"};
static void popup(int k){int i,n=k==1?3:2;bevel(208,97,208,n*14+4,4,0);for(i=0;i<n;i++)tx(27,101+i*14,k==1?pm1[i]:pm2[i],k==1&&i==song.mode?6:5,k==1&&i==song.mode?3:4,24);popKind=k;}
/* Instrument fuer eine Spur: nur geladene; Liste blaettert, wenn sie nicht passt */
#define PN 12
static int pTrk,pTop,pCnt; static u8 pList[NINS];
static void insPopup(int t){int i,k;pTrk=t;pCnt=0;pList[pCnt++]=0;for(i=1;i<NINS;i++)if(ins[i].len||ins[i].own)pList[pCnt++]=i;
  if(pTop>=pCnt)pTop=0;popKind=3;{int z=mn64(pCnt-pTop,PN);bevel(8,PY,216,(pCnt>PN||z>PN-1?PN*10+16:z*10+(pCnt==1?16:6)),4,0);}
  for(i=0;i<PN&&pTop+i<pCnt;i++){int on;char b[26];k=pList[pTop+i];on=k==(t<0?song.part[sel].ins:song.tins[t]);mset(b,' ',25);b[25]=0;
    if(!k)mcpy(b,t<0?"wie die Spur            ":"je Note (wie im Pattern)",24);else{mcpy(b,hex2(k),2);mcpy(b+3,ins[k].name,slen(ins[k].name)>21?21:slen(ins[k].name));if(!ins[k].name[0])mcpy(b+3,"(ohne Namen)",12);}
    tx(2,PY+3+i*10,b,on?6:5,on?3:4,25);}
  if(pCnt>PN)tx(2,PY+5+PN*10,"weitere ...",7,4,25);else if(pCnt==1)tx(2,PY+14,"Noch kein Sample geladen",7,4,25);}
static void insPick(int x,int y){
  int n=(y-PY-2)/10;Cell a;
  if(x<8||x>=224||y<PY+2||y>=PY+PN*10+16){popKind=0;redrawLow();return;}
  if(n>=PN){if(pCnt>PN){pTop+=PN;if(pTop>=pCnt)pTop=0;insPopup(pTrk);}return;}
  popKind=0;n+=pTop;pTop=0;if(n>=pCnt){redrawLow();return;}
  if(pTrk<0&&sel<0)return;pushUndo();if(pTrk<0)song.part[sel].ins=pList[n];else{song.tins[pTrk]=pList[n];trk=pTrk;}dirty=1;
  if(pList[n]){curIns=pList[n];leftVals();if(page==0)insList();if(page==1)klPage();if(page==5)mkPage();}
  redrawLow();
  if(pList[n]&&!playing){mset(&a,0,sizeof a);a.note=25;a.ins=pList[n];audition(&a);status(ins[pList[n]].name);}else status(pList[n]?"Instrument gesetzt":pTrk<0?"Part nimmt Instrument der Spur":"Instrument steht wieder je Note");}
static int saveFmt;
static void doSave(int f,int force){int r=f?saveMod(force):save(force);saveFmt=f;confirmId=r?0:108;}
static void setMode(int m){int i,h=0;if(m==song.mode)return;stopPlay();nUndo=0;uMute=uSolo=0;Disable();song.mode=m;mixMode();Enable();mute=0;dirty=1;makeTmpl();if(trk>=NT)trk=0;if(sel>=0&&song.part[sel].trk>=NT){sel=-1;if(view==2)view=0;}
  for(i=0;i<song.np;i++)if(song.part[i].trk>=NT)h=1;leftVals();drawAll();if(h)status("Spuren ausgeblendet, nicht weg");}
static void press(int i){
  int c=confirmId;if(i!=8&&i!=10&&i!=11&&i!=13)confirmId=0;(void)c;
  switch(i){
  case 0:startPlay(1,0);break; case 1:startPlay(2,0);break; case 2:stopPlay();break;
  case 3:edit=!edit;buttons();break;
  case 4:setPage(0);break;case 5:setPage(1);break;case 6:setPage(2);break;case 7:setPage(3);break;
  case 8:if(confirmId==108){doSave(saveFmt,1);break;}confirmId=0;if(song.mode==1)doSave(0,0);else if(song.mode==2)doSave(1,0);else popup(2);break;
  case 9:setView(view==1?0:1);break;
  case 14:setView(view==2?0:2);break;
  case 10:if(!dirty||confirmed(110,"Alles loeschen? Nochmal = ja")){confirmId=0;newSong();drawAll();}break;
  case 12:setPage(5);break; case 15:setPage(6);break;
  case 13:popup(1);break;
  case 11:if(!dirty||confirmed(111,"Nicht gespeichert! Nochmal=Ende"))quit=1;break;
  }
}
static void openBlock(int v){if(sel<0)return;if(v==2)rr=0;else{Part*p=&song.part[sel];if(playing)stopPlay();pos=p->st/ROWS;if(pos>=npos())pos=npos()-1;row=p->st%ROWS;trk=p->trk;}fld=0;setView(v);}
static int rep,repKind,repIdx,repDir,lmb,mx,my,dragK,dragI,dragO,dragV,dragS,lastP=-1,lastClk,frames;   /* dragK 1 schieben, 2 rechte, 3 linke Kante */
static void fileClick(int i){Ent*e;int k=etop+i,n;char*p=path[page==3];if(k>=nent)return;e=&ent[eidx[k]];
  if(e->dir){n=slen(p);if(n+33>(int)sizeof path[0])return;{char t[160];join(t,p,e->n);mcpy(p,t,slen(t)+1);}showPage();}
  else if(page==2)loadSample(e->n);
  else if(!dirty||confirmed(200+k,"Nicht gespeichert! Nochmal=laden"))confirmId=0,loadSong(e->n);}
static void parent(void){char*p=path[page==3];int n=slen(p);while(n&&p[n-1]!='/'&&p[n-1]!=':')n--;if(!n)return;if(p[n-1]=='/')n--;p[n]=0;showPage();}
static int dragN,dnR,dnTp,laneR=-1,laneP=-1;
static void velOne(int x,int y){const Lane*l=&lanes[lane];int r=(x-64)>>3,v,H=VH,k,w=0;Cell*c;if(r<0||r>=pLen())return;
  c=pCell(r);
  if(dragV==2){laneDel(c);dirty=1;volBar(r);return;}
  if(lane==2&&insAt(sel,song.part[sel].trk)){status("Part/Spur hat festes Instrument");return;}
  k=laneGet(c,&w);if(k==2){status("Zeile hat anderen Effekt");return;}if(!k&&l->note&&(!c->note||c->note==NOTEOFF||(lane>2&&c->fx)))return;
  if(l->lo<0){int m=VY+H/2;v=y>m?-((y-m)*-l->lo/(H/2)):(m-y)*l->hi/(H/2);}else v=l->lo+(VY+H-1-y)*(l->hi-l->lo+1)/(H-1);
  if(v<l->lo)v=l->lo;if(v>l->hi)v=l->hi;if(k&&v==w&&laneR==r)return;
  laneR=r;laneSet(c,v);dirty=1;volBar(r);if(lane==1&&view==2)rollAll();laneInfo(r);}
static void velAt(int x,int y){int r=(x-64)>>3;if(r<0)r=0;if(r>=ROWS)r=ROWS-1;if(laneP<0)laneP=r;while(laneP!=r){laneP+=laneP<r?1:-1;if(laneP!=r)velOne(64+laneP*8,y);}velOne(64+r*8,y);}
static void velStart(int x,int y,int right){if(sel<0)return;dragV=right?2:1;laneR=laneP=-1;pushCol(song.part[sel].tp);velAt(x,y);}
static void hear(int n){Cell a;if(playing)return;mset(&a,0,sizeof a);a.note=n;a.ins=insNow();audition(&a);}
static int rollN(int y){int n=rollLo+RN-1-(y<PY?-1:(y-PY)/RH);return n<1?1:n>NOTEMAX?NOTEMAX:n;}
static int nFx(const Cell*c){return c->fx==3||c->fx==14;}          /* Effekt gehoert zur Note */
static void noNote(Cell*c){c->note=c->ins=c->vol=0;if(nFx(c))c->fx=c->par=0;}
static Cell dnM;
static void putNote(Cell*c){if(nFx(c))c->fx=c->par=0;c->note=dnM.note;c->ins=dnM.ins;c->vol=dnM.vol;if(nFx(&dnM)&&!c->fx){c->fx=dnM.fx;c->par=dnM.par;}}
static void act(void);
static Cell dnC[ROWS];static int dnLen,dnG,dnBody,dnY;   /* Part ohne die gezogene Note, Laenge (0 = bis zur naechsten), Griffpunkt */
static void rollMove(int d){rollLo+=d;if(rollLo<1)rollLo=1;if(rollLo>NOTEMAX-RN+1)rollLo=NOTEMAX-RN+1;rollAll();}
static Cell*pBase(void){return cells[song.part[sel].tp];}
/* gezogene Note an Zeile r eintragen; das Uebrige kommt aus dnC */
static void dnPut(int r){int d=dnM.note,L=pLen();Disable();mcpy(pBase(),dnC,sizeof dnC);dnM.note=unTrn(d,pTrn());putNote(pCell(r));dnM.note=d;
  if(dnLen&&r+dnLen<L){int e=noteEnd(r);Cell*c=pCell(r+dnLen);if(e>r+dnLen&&!c->note){noNote(c);c->note=NOTEOFF;}}
  Enable();rollSel=r;}
/* Note, deren Balken (Zeile r, Tonhoehe n) ueberdeckt; -1 = keine */
static int noteAt(int r,int n){for(;r>=0;r--){Cell*c=pCell(r);if(c->note==NOTEOFF)return -1;if(c->note)return trNote(c->note)==n?r:-1;}return -1;}
static void rollDown(int x,int y,int right){
  int r=(x-64)>>3,n=rollN(y),k,e;Cell*c;
  if(x>=586&&x<612){repDir=y<PY+45?1:-1;if(right)repDir*=12;repKind=5;act();return;}
  if(x<64){hear(n);return;} if(r>=pLen())return;
  k=noteAt(r,n);
  if(right){if(k<0){c=pCell(r);if(!c->note||c->note==NOTEOFF)return;k=r;}e=noteEnd(k);pushCol(song.part[sel].tp);Disable();noNote(pCell(k));if(e<pLen()&&pCell(e)->note==NOTEOFF)noNote(pCell(e));Enable();dirty=1;rollSel=-1;rollAll();arLane();return;}
  pushCol(song.part[sel].tp);dnBody=0;dnLen=0;dnG=0;dnY=n;dragN=1;dnTp=sel;dirty=1;
  if(k<0){                                   /* neue Note */
    c=pCell(r);Disable();noNote(c);Enable();mset(&dnM,0,sizeof dnM);dnM.ins=insNow();dnM.note=n;k=r;
  }else{
    c=pCell(k);dnM=*c;dnM.note=n;e=noteEnd(k);dnG=r-k;dnBody=r>k;
    if(e<pLen()&&pCell(e)->note==NOTEOFF)dnLen=e-k;
    if(e-k>1&&r==e-1&&(x&7)>=3){dragN=3;dnBody=0;}       /* rechtes Ende: Laenge */
    Disable();noNote(c);if(dnLen)noNote(pCell(e));Enable();
  }
  mcpy(dnC,pBase(),sizeof dnC);dnR=k;rr=k;dnPut(k);hear(n);rollAll();arLane();}
static void rollDrag(int x,int y){
  int r=(x-64)>>3,n,o=dnR;static int w;if(sel!=dnTp||view!=2){dragN=0;return;}
  if(dragN==3){int L;r=(x-64+4)>>3;if(r<=dnR)r=dnR+1;if(r>pLen())r=pLen();L=r-dnR;if(L==dnLen)return;dnLen=L;dnPut(dnR);rollAll();{int i=dnR+L;if(i<pLen())volBar(i);}status("Notenlaenge geaendert");return;}
  if((y<PY-2||y>=PY+RN*RH+2)&&++w>4){w=0;rollMove(y<PY?1:-1);}
  if(y>=PY+RN*RH)y=PY+RN*RH-1;n=rollN(y);r-=dnG;if(r<0)r=0;if(r>=pLen())r=pLen()-1;
  if(dragN==1&&r==dnR&&n==dnY)return;        /* noch nicht bewegt */
  if(dragN==2&&r==dnR&&n==dnM.note)return;
  dragN=2;if(n!=dnM.note)hear(n);dnM.note=n;dnR=r;rr=r;dnPut(r);rollAll();if(o!=r)arLane();else volBar(r);}
/* Loslassen: kurzer Klick auf den Balken hinter dem Anfang setzt dort eine neue Note */
static void rollUp(void){
  if(dragN==1&&dnBody&&sel==dnTp&&view==2){int r=dnR+dnG;Cell*c=pCell(r);Disable();noNote(c);c->note=unTrn(dnM.note,pTrn());c->ins=insNow();Enable();rr=r;arLane();}
  rollSel=-1;if(dragN&&view==2)rollAll();dragN=0;}
static void act(void){int d=repDir;if(repKind==4){int n=mkLen(mkGet());mkSel+=d;if(mkSel<0)mkSel=0;if(mkSel>=n)mkSel=n-1;mkList();return;}
  if(repKind==5){rollMove(d);return;}
  if(repKind==1)change(repIdx,d);else if(repKind==2)klChange(repIdx,d);
  else if(repKind==3){etop+=d;if(etop>nent-9)etop=nent-9;if(etop<0)etop=0;fileList();}}
/* Name eines Parts: Rechtsklick oeffnet ein Feld direkt am Part */
static char pnBuf[PNAME];
static void nameBox(void){char b[PNAME+1];int n=slen(pnBuf),x,y;Part*p=&song.part[sel];
  x=rowX(p->st);x=x<TX0?TX0:x>640-PNAME*8-16?640-PNAME*8-16:x;x=(x+7)&~7;y=PY+p->trk*LH;if(y>PY+72-14)y=PY+72-14;
  mset(b,' ',PNAME);b[PNAME]=0;mcpy(b,pnBuf,n);b[n]='_';
  bevel(x,y,PNAME*8+16,14,0,0);tx(x/8+1,y+3,b,1,0,PNAME);}
static void nameOpen(void){if(sel<0||view!=1)return;mcpy(pnBuf,song.part[sel].name,PNAME);popKind=6;lastP=-1;nameBox();status("Name tippen, Return = fertig");}
static void nameDone(int ok){int i,d=0;popKind=0;if(sel<0||view!=1)return;
  for(i=slen(pnBuf);i<PNAME;i++)pnBuf[i]=0;
  for(i=0;i<PNAME;i++)if(pnBuf[i]!=song.part[sel].name[i])d=1;
  if(ok&&d){pushUndo();mcpy(song.part[sel].name,pnBuf,PNAME);dirty=1;status(pnBuf[0]?"Part benannt":"Name entfernt");}else status("");
  arAll();}
static void setClick(int x,int y){int i;
  if(x<406||x>=636)return;
  if(y>=25&&y<67){i=(y-25)/14*2+(x>=521);if(i>=NTH||cfg[2]==i)return;cfg[2]=i;useTheme();drawAll();cfgIo(1);status(theme[i].n);}
  else if(y>=81&&y<94){i=(x-406)/57;if(i>3||cfg[3]==i)return;cfg[3]=i;useRate();setupPage();cfgIo(1);}}
static void mouseDown(int x,int y,int right){
  int i,tm=textMode;if(textMode){textMode=0;title();if(tm==2&&page==5)mkList();}
  lmb=1;repKind=0;rep=14;
  if(popKind==6){nameDone(1);return;}
  if(popKind==3){insPick(x,y);return;}
  if(popKind){int k=popKind,n=(y-99)/14;popKind=0;drawAll();if(x>=208&&x<416&&y>=99&&n<(k==1?3:2)){if(k==1)setMode(n);else doSave(n,0);}return;}
  if(menuOpen){int n=(y-(256-NL*10-2))/10;if(x<150&&y>=256-NL*10-2&&n<NL)lane=n;redrawLow();return;}
  if(y<12){if(x>=196&&x<368){textMode=1;title();status("Name tippen, Return = fertig");}return;}
  if(x<208&&y<111){i=(y-13)/12;if(i<0||i>7)return;if(x>=148&&x<166)repDir=-1;else if(x>=172&&x<190)repDir=1;else return;if(right)repDir*=10;repKind=1;repIdx=i;act();return;}
  if(y<111&&x<400){for(i=0;i<NB;i++){const Btn*b=&btn[i];if(x>=b->x&&x<b->x+b->w&&y>=b->y&&y<b->y+b->h){press(i);return;}}return;}
  if(y<111){
    int l=(y-25)/9;int cx=x/8;
    if(page==6){setClick(x,y);return;}
    if(page==0&&y>=25&&l<9){change(7,insTop+l-curIns);return;}
    if(page==1&&y>=26&&y<76){i=((y-26)/10)*2+(cx>=RX+14);cx-=RX+(i&1)*14;if(cx==11)repDir=-1;else if(cx==12)repDir=1;else return;if(right)repDir*=10;repKind=2;repIdx=i;act();if(i==9)repKind=0;return;}
    if(page==5){if(y<24){if(ins[curIns].own&&cx>=RX+10){if(ins[curIns].pool){status("Fremdes Makro bleibt eigen");return;}ins[curIns].own=0;setMacro(curIns);dirty=1;mkPage();}return;}
      if(x>=612){repDir=y<61?-1:1;if(right)repDir*=8;repKind=4;act();return;}
      if(y<97){int n=mkLen(mkGet());l=(y-25)/9;if(mkTop+l>=n)return;mkSel=mkTop+l;cx-=RX;mkCol=cx<4?0:cx<19?1:cx-17;if(mkCol>7)mkCol=7;textMode=2;status("Return Entf Tab=hoeren Esc");mkList();}return;}
    if(page==2||page==3){if(y<24){if(cx>=RX+20)parent();return;}
      if(x>=612){if(nent>9){int h=82*9/nent,ty;if(h<5)h=5;ty=25+(82-h)*etop/(nent-9);repDir=y<ty?-8:y>ty+h?8:0;if(right&&nent>9){etop=(y-25)*(nent-9)/82;if(etop>nent-9)etop=nent-9;fileList();return;}repKind=3;act();}return;}
      if(l<9)fileClick(l);return;}
    if(page==4&&y>=26){i=((y-26)/16)*3+(x-406)/77;if(i<15&&x>=406&&x<637)blkAct(i,right);return;}
    return;
  }
  if(!view){
    if(y<PY){i=(x/8-trX+1)/trW;if(i>=0&&i<NT){if(right)uSolo^=1<<i;else uMute^=1<<i;setMute();}return;}
    {int cx=x/8-trX,r=row+(y-PY)/8-CR;if(cx<0)return;i=cx/trW;if(i>=NT)return;trk=i;cx%=trW;for(fld=0;fld<6&&cx>=fo[fld+1];)fld++;
      header();if(!playing&&r>=0&&r<winLen())row=r;leftVals();showPattern();}
    return;
  }
  if(y>=VY&&x<64){if(y<VY+14)laneMenu();else if(y>=VY+15&&y<VY+29&&sel>=0){pTop=0;insPopup(-1);}return;}
  if(view==2){if(y<PY)return;if(y<PY+RN*RH)rollDown(x,y,right);else if(y>=VY-1&&x>=64)velStart(x,y,right);return;}
  if(y<PY+72){
    int t=(y-PY)/LH,a=arX+(x-TX0)/zoom,k,ot,os;Part*p;
    if(y<PY){if(x>=TX0&&a<song.rows){pos=a/ROWS;if(playing==1){Disable();plAbs=a;plTick=0;Enable();}curAbs=snap(a);leftVals();arHead();drawLane(trk);}return;}
    if(t>=NT)return;
    if(x<TX0){if(x>=121&&x<141)uSolo^=1<<t;else if(x>=101&&x<121)uMute^=1<<t;else if(x<100){pTop=0;insPopup(t);return;}else return;setMute();return;}
    /* obersten Part unter der Maus suchen */
    k=-1;for(i=pfrom[t];i<pfrom[t+1];i++){p=&song.part[pidx[i]];if(a>=p->st&&a<p->st+p->len)k=pidx[i];}
    ot=trk;os=sel>=0?song.part[sel].trk:-1;trk=t;sel=k;curAbs=snap(a);if(!playing&&a/ROWS<npos())pos=a/ROWS;
    if(ot!=t)drawLane(ot);if(os>=0&&os!=t&&os!=ot&&os<NT)drawLane(os);drawLane(t);arHead();arLane();leftVals();if(page!=4)setPage(4);
    if(frames-lastClk<25&&lastP==(k<0?-2:k)){lastP=-1;if(k>=0)openBlock(2);else freshPart(a/ROWS*ROWS+((a%ROWS)&~15),t);return;}
    lastP=k<0?-2:k;lastClk=frames;
    if(k>=0&&right){nameOpen();return;}
    if(k>=0){int w,e;p=&song.part[k];w=p->len*zoom;e=w>=24?6:w>=12?3:0;dragI=k;dragO=a-p->st;dragS=x;dragK=x>=rowX(p->st+p->len)-e&&e?2:x<rowX(p->st)+e&&e?3:1;}
    return;
  }
  if(y<PY+82){if(x>=SBX){dragK=4;}return;}
  if(y>=VY-2&&x>=64)velStart(x,y,right);
}
static int dgS,dgL,dgT,dgOk;
static void dragCalc(int x,int y){
  Part*p=&song.part[dragI];int a=arX+(x<TX0?-1:(x-TX0)/zoom),t=(y-PY)/LH;
  dgOk=1;dgS=p->st;dgL=p->len;dgT=p->trk;
  if(dragK==1){if(y<PY-6||y>PY+80){dgOk=0;return;}if(t<0)t=0;if(t>=NT)t=NT-1;dgT=t;dgS=(x>dragS?x-dragS:dragS-x)<3?p->st:snap(a-dragO<0?0:a-dragO);if(dgS+dgL>MAXROWS)dgS=MAXROWS-dgL;}
  else if(dragK==2){int e=snap(a+1);if(e<=p->st)e=p->st+1;if(e-p->st>ROWS-p->off)e=p->st+ROWS-p->off;if(e>MAXROWS)e=MAXROWS;dgL=e-p->st;}
  else if(dragK==3){int b=snap(a<0?0:a);if(b>=p->st+p->len)b=p->st+p->len-1;if(b<p->st-p->off)b=p->st-p->off;dgS=b;dgL=p->st+p->len-b;}
}
static void mouseUp(int x,int y,int shift){
  int k=dragK;lmb=0;repKind=0;dragV=0;dragK=0;if(dragN)rollUp();
  if(k>=1&&k<=3&&view==1&&dragI<song.np){dragK=k;dragCalc(x,y);dragK=0;ghost(0,0,0,0);if(dgOk){if(k==1)dropPart(dragI,dgS,dgT,shift&&(dgS!=song.part[dragI].st||dgT!=song.part[dragI].trk));else sizePart(dragI,dgS,dgL);}}
}
/* jeden Frame waehrend des Ziehens */
static void dragArr(int x,int y){
  static int wait;char b[32];Part*p;
  if(dragK==4){int tot=lastRow()+64,v=arVis();if(tot>v)arScroll((x-SBX)*tot/SBW-v/2);return;}
  if(dragI>=song.np){dragK=0;return;}
  p=&song.part[dragI];if((x<TX0-6&&arX>0)||(x>=636&&arX+arVis()<MAXROWS)){if(++wait>5){wait=0;ghost(0,0,0,0);arX+=x<TX0-6?-32/zoom:32/zoom;if(arX<0)arX=0;arAll();}}
  dragCalc(x,y);
  if(!dgOk||(dgS==p->st&&dgL==p->len&&dgT==p->trk)){ghost(0,0,0,0);return;}
  if(!ghOn||dgS!=ghS||dgL!=ghL||dgT!=ghT){ghost(1,dgS,dgL,dgT);mset(b,' ',31);b[31]=0;mcpy(b,"SPUR . AB ...:.. LAENGE ..",26);b[5]='1'+dgT;mcpy(b+10,dec(dgS/ROWS,3),3);mcpy(b+14,dec(dgS%ROWS,2),2);mcpy(b+24,dec(dgL,2),2);status(b);}
}
static const u8 lowK[]={0x31,0x21,0x32,0x22,0x33,0x34,0x24,0x35,0x25,0x36,0x26,0x37,0x38,0x28,0x39,0x29,0x3a};
static const u8 upK[]={0x10,0x02,0x11,0x03,0x12,0x13,0x05,0x14,0x06,0x15,0x07,0x16,0x17,0x09,0x18,0x0a,0x19};
static const u8 hexK[]={0x0a,1,2,3,4,5,6,7,8,9,0x20,0x35,0x33,0x22,0x12,0x23};
static const char az[]="QWERTZUIOP",as[]="ASDFGHJKL",ay[]="YXCVBNM";
static void advance(void){
  if(view==2){volBar(rr);rr=(rr+step)%pLen();rollAll();return;}
  renderRow(row);if(!playing){int r=row+step;go(r);}else showPattern();}
static int keyChar(int k,int sh){int c=0;
  if(k>=1&&k<=0x0a)c='0'+k%10;else if(k>=0x10&&k<=0x19)c=az[k-0x10];else if(k>=0x20&&k<=0x28)c=as[k-0x20];else if(k>=0x31&&k<=0x37)c=ay[k-0x31];else if(k==0x40)c=' ';else if(k==0x39)c='.';else if(k==0x3a||k==0x0b)c='-';
  if(c>='A'&&!sh)c+=32;return c;}
static void nameKey(int k,int sh){int n=slen(pnBuf),c;
  if(k==0x44||k==0x43||k==0x42){nameDone(1);return;} if(k==0x45){nameDone(0);return;}
  if(k==0x41){if(n)pnBuf[n-1]=0;}else if(k==0x46)pnBuf[0]=0;else{c=keyChar(k,sh);if(!c||n>=PNAME-1)return;pnBuf[n]=c;pnBuf[n+1]=0;}
  nameBox();}
static void typeName(int k,int sh){int n=slen(song.name),c=0;
  if(k==0x44||k==0x45||k==0x43){textMode=0;title();status("");return;}
  if(k==0x41){if(n)song.name[n-1]=0;title();dirty=1;return;}
  if(k>=1&&k<=0x0a)c='0'+k%10;else if(k>=0x10&&k<=0x19)c=az[k-0x10];else if(k>=0x20&&k<=0x28)c=as[k-0x20];else if(k>=0x31&&k<=0x37)c=ay[k-0x31];else if(k==0x40)c='_';else if(k==0x3a||k==0x0b)c='-';
  if(c>='A'&&!sh&&c!='_')c+=32; if(c&&n<20){song.name[n]=c;song.name[n+1]=0;title();dirty=1;}}
static void mkKey(int k){
  int i;u8*m;Ins*q=&ins[curIns];
  if(k==0x45){textMode=0;mkList();status("");return;}
  if(k==0x4c){if(mkSel)mkSel--;mkList();return;} if(k==0x4d){mkSel++;mkList();return;}
  if(k==0x4e){mkCol=(mkCol+1)&7;mkList();return;} if(k==0x4f){mkCol=(mkCol-1)&7;mkList();return;}
  if(k==0x42){Cell a;mset(&a,0,sizeof a);a.note=oct*12+13;a.ins=curIns;audition(&a);return;}
  for(i=0;i<16;i++)if(hexK[i]==k)break;
  if(i==16&&k!=0x44&&k!=0x46)return;
  if(!q->own){mcpy(mrel[curIns],mkGet(),MSTEPS*4);q->own=1;tx(RX+10,15,"EIGEN  > AUTOMATIK",6,3,18);}
  m=mrel[curIns];
  if(k==0x44){if(g32(m+MSTEPS*4-4)){status("Makro ist voll");return;}for(i=MSTEPS*4-1;i>=mkSel*4+4;i--)m[i]=m[i-4];p32(m+mkSel*4,0x04000000);}
  else if(k==0x46){if(mkLen(m)>1){for(i=mkSel*4;i<MSTEPS*4-4;i++)m[i]=m[i+4];p32(m+MSTEPS*4-4,0);}}
  else{u8*c=m+mkSel*4+(mkCol>>1);*c=mkCol&1?(*c&0xf0)|i:(*c&15)|i<<4;if(mkCol<7)mkCol++;}
  dirty=1;setMacro(curIns);mkList();
}
static void key(int k,int q){
  int i,sh=q&3,n=0;Cell*c;
  if(k&0x80)return;
  if(textMode==2&&page==5){mkKey(k);return;}
  if(popKind==6){nameKey(k,sh);return;}
  if(textMode){typeName(k,sh);return;}
  if(k==0x67){press(0);return;} if(k==0x65){press(1);return;}
  if(k==0x40){if(playing)stopPlay();else{stopPlay();edit=!edit;buttons();}return;}
  if(k>=0x50&&k<=0x52){oct=k-0x50;leftVals();return;}
  if(k==0x53){press(9);return;} if(k==0x54){press(14);return;} if((k==0x31||k==0x15)&&(q&0x48)){popUndo();return;}   /* F4 Spuren, F5 Noten */
  if(popKind==3){popKind=0;redrawLow();}else if(popKind){popKind=0;drawAll();}
  if(menuOpen)redrawLow();
  if(k>=0x55&&k<=0x59&&view!=1){static const u8 f[]={0,16,32,48,63};if(!playing){if(view==2){rr=f[k-0x55]>=pLen()?pLen()-1:f[k-0x55];rollCur();}else go(f[k-0x55]>=winLen()?winLen()-1:f[k-0x55]);}return;}
  if(k==0x4e&&sh){change(0,1);return;} if(k==0x4f&&sh){change(0,-1);return;}
  if(view==1){
    if(k>=0x4c&&k<=0x4f){
      if(k>=0x4e&&sel>=0&&(q&8)){Part*p=&song.part[sel];int st=p->st+(k==0x4e?raster:-raster);if(st>=0){int i=sel;dropPart(i,st,p->trk,0);}return;}   /* Strg+links/rechts: Part schieben */
      if(k==0x4c&&trk)trk--;else if(k==0x4d&&trk<NT-1)trk++;else if(k==0x4e)curAbs=mn64(curAbs+(raster<4?4:raster),MAXROWS-1);else if(k==0x4f)curAbs=curAbs>(raster<4?4:raster)?curAbs-(raster<4?4:raster):0;
      {int i;sel=-1;for(i=pfrom[trk];i<pfrom[trk+1];i++){Part*p=&song.part[pidx[i]];if(curAbs>=p->st&&curAbs<p->st+p->len)sel=pidx[i];}}
      if(curAbs/ROWS<npos()&&!playing)pos=curAbs/ROWS;leftVals();arShow(curAbs);arAll();return;}
    if(k==0x44){openBlock(0);return;}  if(k==0x46){blkAct(3,0);return;}
    if((q&8)&&k==0x33){blkAct(1,0);return;} if((q&8)&&k==0x34){blkAct(2,0);return;}
  } else if(view==2){
    if(k==0x4c||k==0x4d){rollMove(k==0x4c?(sh?12:1):(sh?-12:-1));return;}
    if(k==0x4e||k==0x4f){int L=pLen();rr=(rr+(k==0x4e?1:L-1))%L;rollCur();return;}
    if(k==0x42){int i,n=pfrom[NT];if(!n)return;for(i=0;i<n&&pidx[i]!=sel;)i++;sel=pidx[(i+(sh?n-1:1))%n];trk=song.part[sel].trk;rr=0;rollCenter();leftVals();redrawLow();return;}
  } else {
    if(k==0x4c){if(!playing)go(row-1);return;} if(k==0x4d){if(!playing)go(row+1);return;}
    if(k==0x4e){if(++fld>6){fld=0;trk=(trk+1)%NT;header();}showPattern();return;}
    if(k==0x4f){if(--fld<0){fld=6;trk=(trk+NT-1)%NT;header();}showPattern();return;}
    if(k==0x42){fld=0;trk=(trk+(sh?NT-1:1))%NT;header();showPattern();return;}
  }
  if(view==2)fld=0;
  if(!view&&fld==0||view){
    for(i=0;i<17;i++){if(lowK[i]==k)n=oct*12+i+1;if(upK[i]==k)n=oct*12+12+i+1;}
    if(n>48)n=48;
    if(n){Cell a;mset(&a,0,sizeof a);a.note=n;a.ins=insNow();audition(&a);
      if(edit&&view!=1){if(view==2){if(sel<0)return;c=pCell(rr);edTrn=pTrn();}else if(!(c=editCell(pos*ROWS+row,trk)))return;setNote1(c,n,edTrn);c->ins=insNow();dirty=1;header();advance();}return;}
  }
  if(view==1||!edit)return;
  {int kk;if(view==2){if(sel<0)return;c=pCell(rr);}else{if((k==0x46||k==0x41||k==0x44)&&!findCell(pos*ROWS+row,trk,&kk)&&kk<0)return;if(!(c=editCell(pos*ROWS+row,trk)))return;}}
  if(k==0x46){if(sh)mset(c,0,sizeof*c);else if(fld==0)c->note=c->ins=c->vol=0;else if(fld<3)c->ins=0;else if(fld==3)c->vol=0;else c->fx=c->par=0;dirty=1;advance();return;}
  if(k==0x41||k==0x44){Part*p;int r0,r;if(view==2){edPart=sel;r0=rr;}else r0=pos*ROWS+row-song.part[edPart].st;p=&song.part[edPart];c=&cells[p->tp][p->off];
    if(k==0x41){if(!r0)return;for(r=r0-1;r<p->len-1;r++)c[r]=c[r+1];mset(&c[p->len-1],0,sizeof*c);if(view==2)rr--;else if(row)row--;}
    else{for(r=p->len-1;r>r0;r--)c[r]=c[r-1];mset(&c[r0],0,sizeof*c);}
    dirty=1;if(view==2){rollAll();arLane();}else{renderAll();showPattern();}return;}
  if(fld==0){if(k==0x30||k==0x00||k==0x0d){c->note=NOTEOFF;c->ins=c->vol=0;dirty=1;audition(c);advance();}return;}
  for(i=0;i<16;i++)if(hexK[i]==k)break;if(i==16)return;
  if((fld==1||fld==2)&&insAt(edPart,trk)){status("Part/Spur hat festes Instrument");return;}
  switch(fld){case 1:if(i>7)return;c->ins=(c->ins&15)|i<<4;break;case 2:c->ins=(c->ins&0x70)|i;break;case 3:c->vol=i+1;break;
    case 4:if(i&&i!=3&&i!=4&&i!=10&&i!=12&&i!=14){status("Effekte: 3 4 A C E");return;}c->fx=i;break;case 5:c->par=(c->par&15)|i<<4;break;case 6:c->par=(c->par&240)|i;break;}
  dirty=1;advance();
}

/* ---------- Start ---------- */
static u8 port[34],ioa[68]; static u8 chans[1]={15};
static void vu(void){static u8 old[TRACKS];int t;if(view)return;for(t=0;t<NT;t++){int w=vuPeak[t]>>2;if(w!=old[t]){int x=(trX+t*trW+(song.mode==2?6:MIX?6:15))*8;if(w)rect(x,113,w,5,2);if(w<16)rect(x+w,113,16-w,5,7);old[t]=w;}}}
static void cpuFlush(void){}
int amain(void){
  P wbm=0;u8*proc;int i;u32 oldWin;P audioOk=0;static u8 nsc[32],nw[48];P tf;static struct{const char*n;u16 y;u8 s,f;} ta={"topaz.font",8,0,0};
  SysBase=*(P*)4;me=(P)FindTask(0);proc=me;
  if(!*(u32*)(proc+172)){WaitPort(proc+92);wbm=(P)GetMsg(proc+92);}
  DosBase=OpenLibrary("dos.library",36);IntBase=OpenLibrary("intuition.library",36);GfxBase=OpenLibrary("graphics.library",36);
  if(!DosBase||!IntBase||!GfxBase)goto out;
  oldWin=*(u32*)(proc+184);*(u32*)(proc+184)=~0UL;
  fib=(u8*)(((u32)fibBuf+3)&~3);
  ent=(Ent*)AllocMem(MAXENT*sizeof(Ent),ANY);eidx=(u16*)AllocMem(MAXENT*2,ANY);
  emptySample=AllocMem(8,CHIP);off.pl[0]=(u8*)AllocMem(40960*2,ANY);off.pl[1]=off.pl[0]+40960;off.bpr=80;off.rows=512;off.depth=2;
  mbuf=(s8*)AllocMem(MN*2,CHIP);if(!ent||!eidx||!emptySample||!off.pl[0]||!mbuf)goto mem;
  if(!(g16((u8*)SysBase+296)&2))mper=443;   /* 68000: 8 kHz, ab 68020: 17,5 kHz */
  mixInit();
  p16(nsc+4,640);p16(nsc+6,256);p16(nsc+8,3);nsc[10]=0;nsc[11]=1;p16(nsc+12,0x8000);p16(nsc+14,0x10f);
  scr=OpenScreen(nsc);if(!scr)goto mem;
  cfgIo(0);useTheme();mper=mixP[cfg[3]];
  p16(nw+4,640);p16(nw+6,256);nw[8]=0;nw[9]=1;p32(nw+10,0x408);p32(nw+14,0x31900|0x40);p32(nw+30,(u32)scr);p16(nw+46,15);
  win=OpenWindow(nw);if(!win)goto scrc;
  rp=(u8*)scr+84;bpr=g16((u8*)scr+184);dst.bpr=bpr;dst.rows=256;dst.depth=2;for(i=0;i<3;i++)pl[i]=*(u8**)((u8*)scr+192+i*4);dst.pl[0]=pl[0];dst.pl[1]=pl[1];
  tf=OpenFont(&ta);if(tf){const u8*f=tf;fdata=*(const u8**)(f+34);fmod=g16(f+38);floc=*(const u8**)(f+40);flo=f[32];
    for(i=0;i<96;i++){int bit=g16(floc+(i+32-flo)*4),k;for(k=0;k<8;k++)font[i][k]=fdata[k*fmod+(bit>>3)];}}
  i=AllocSignal(-1);port[8]=4;port[15]=i;*(P*)(port+16)=me;{u8*l=port+20;*(P*)l=l+4;*(P*)(l+4)=0;*(P*)(l+8)=l;}
  *(P*)(ioa+14)=port;ioa[9]=127;*(const u8**)(ioa+34)=chans;p32(ioa+38,1);
  if(!OpenDevice("audio.device",0,ioa,0))audioOk=ioa;
  mcpy(path[0],"SYS:ST-XX",10);{u32 l=Lock((u32)path[0],-2);if(l)UnLock(l);else mcpy(path[0],"SYS:",5);}
  mcpy(path[1],"PROGDIR:Songs",14);{u32 l=Lock((u32)path[1],-2);if(!l)l=CreateDir((u32)path[1]);if(l)UnLock(l);}
  irq3.type=2;irq3.name="SimpleTracker";irq3.code=mixStub;oldVec=SetIntVector(10,&irq3);
  newSong();drawAll();if(!audioOk)status("Audio ist belegt!");
  i=AllocSignal(-1);vblSig=1UL<<i;winSig=1UL<<((u8*)*(P*)((u8*)win+86))[15];
  irq.type=2;irq.pri=-10;irq.name="SimpleTracker";irq.code=vblStub;AddIntServer(5,&irq);
  while(!quit){
    u32 s=Wait(vblSig|winSig);P m;P up=*(P*)((u8*)win+86);
    while((m=(P)GetMsg(up))){u8*u=m;u32 cl=g32(u+20);int cd=g16(u+24),q=g16(u+26);mx=(s16)g16(u+32);my=(s16)g16(u+34);ReplyMsg(m);
      if(cl==0x400)key(cd,q);
      else if(cl==8){if(cd==0x68)mouseDown(mx,my,0);else if(cd==0x69)mouseDown(mx,my,1);else if(cd==0xe8||cd==0xe9)mouseUp(mx,my,q&3);}
      if(quit)break;}
    if(s&vblSig){frames++;
      mx=(s16)g16((u8*)win+14);my=(s16)g16((u8*)win+12);
      if(lmb&&repKind&&--rep<=0){rep=3;act();}
      if(dragV)velAt(mx,my);if(dragN)rollDrag(mx,my);if(dragK)dragArr(mx,my);
      if(playing&&rowFlag){int p,r,a;rowFlag=0;a=plAbs;p=a/ROWS;r=a%ROWS;
        if(view==1){if(p!=pos){pos=p;if(!dragK&&!menuOpen&&!popKind){leftVals();if(a>=arX+arVis()||a<arX){arX=p*ROWS;arAll();}else arHead();}}if(!menuOpen&&!popKind)playHead(a);}
        else if(view==2){pos=p;row=r;if(!dragN&&!menuOpen&&!popKind&&sel>=0){Part*q=&song.part[sel];if(a>=q->st&&a<q->st+q->len){rr=a-q->st;rollCur();}}}
        else if(popKind){}
        else if(p!=pos){pos=p;row=r;leftVals();header();renderAll();showPattern();}
        else if(r!=row){row=r;if(song.speed>2)belowPattern();showPattern();}}
      vu();}
  }
  Disable();playing=0;playerReset();Enable();RemIntServer(5,&irq);CUSTOM[0x9a/2]=0x400;CUSTOM[0x96/2]=15;CUSTOM[0x9c/2]=0x400;SetIntVector(10,oldVec);freePool();
  for(i=0;i<NINS;i++)if(ins[i].data){FreeMem(ins[i].data,ins[i].len);ins[i].data=0;}
  if(audioOk)CloseDevice(ioa);
  CloseWindow(win);
scrc:CloseScreen(scr);
mem:if(ent)FreeMem(ent,MAXENT*sizeof(Ent));if(eidx)FreeMem(eidx,MAXENT*2);if(emptySample)FreeMem((P)emptySample,8);if(mbuf)FreeMem(mbuf,MN*2);if(off.pl[0])FreeMem(off.pl[0],40960*2);
  *(u32*)(proc+184)=oldWin;
out:if(GfxBase)CloseLibrary(GfxBase);if(IntBase)CloseLibrary(IntBase);if(DosBase)CloseLibrary(DosBase);
  if(wbm)ReplyMsg(wbm);
  (void)cpuFlush;return 0;
}
/* Hilfsroutinen fuer den 68000 */
typedef unsigned int U;
U __mulsi3(U a,U b){U r;asm("move.l %1,%%d0\n	move.l %2,%%d1\n	move.l %%d0,%%d2\n	mulu.w %%d1,%%d0\n	move.l %%d2,%%a0\n	swap %%d2\n	mulu.w %%d1,%%d2\n	swap %%d2\n	clr.w %%d2\n	add.l %%d2,%%d0\n	move.l %%a0,%%d2\n	swap %%d1\n	mulu.w %%d2,%%d1\n	swap %%d1\n	clr.w %%d1\n	add.l %%d1,%%d0\n	move.l %%d0,%0":"=g"(r):"g"(a),"g"(b):"d0","d1","d2","a0","cc");return r;}
static U dm(U n,U d,U*rem){U q=0,r=0;int i;if(d<=0xffff){register U hi=n>>16,lo=n&0xffff,t;asm("divu.w %2,%0":"=d"(t):"0"(hi),"d"((u16)d):"cc");q=(t&0xffff)<<16;t=(t&0xffff0000)|lo;asm("divu.w %2,%0":"=d"(t):"0"(t),"d"((u16)d):"cc");*rem=t>>16;return q|(t&0xffff);}
  for(i=0;i<32;i++){r=(r<<1)|(n>>31);n<<=1;q<<=1;if(r>=d){r-=d;q|=1;}}*rem=r;return q;}
U __udivsi3(U a,U b){U r;return dm(a,b,&r);}
U __umodsi3(U a,U b){U r;dm(a,b,&r);return r;}
int __divsi3(int a,int b){U r,q=dm(a<0?-(U)a:a,b<0?-(U)b:b,&r);return (a<0)!=(b<0)?-(int)q:(int)q;}
int __modsi3(int a,int b){U r;dm(a<0?-(U)a:a,b<0?-(U)b:b,&r);return a<0?-(int)r:(int)r;}
void*memcpy(void*d,const void*s,unsigned long n){u8*a=d;const u8*b=s;while(n--)*a++=*b++;return d;}
void*memset(void*d,int c,unsigned long n){u8*a=d;while(n--)*a++=c;return d;}
