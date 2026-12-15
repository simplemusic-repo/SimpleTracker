/* Simple Tracker fuer Amiga (Kickstart 2.0+, 68000+) */
#define AMIGA 1
#include "core.c"
#include "amiga.h"
#define VERSION "0.2"
#define CUSTOM ((volatile u16*)0xdff000)
#define CHIP 0x10002
#define ANY  0x10000

/* ---------- Paula ---------- */
static void rasterWait(int lines){ while(lines--){u8 l=((volatile u8*)0xdff006)[0];int g=2000;while(((volatile u8*)0xdff006)[0]==l&&g--);} }
/* Mischer: Stimmen 4-7 teilen sich Paula-Kanal 3 */
#define MN 128
typedef struct {u32 st,ln;const s8*cs;u32 cl,pos,inc;u16 fr,per;u8 on,vol;} MV;
static MV mv[4]; static s8 vt[65][256]; static s8 clip[1024]; static s16 acc[MN]; static s8*mbuf; static u8 mwh; static u16 mper=202;
static void mixInit(void){int v,i;for(v=0;v<65;v++)for(i=0;i<256;i++)vt[v][i]=(s8)i*v/64;
  for(i=0;i<1024;i++){int x=i-512;clip[i]=x<-128?-128:x>127?127:x;}}
static void mixFill(s8*o){
  int k,i; u32*q=(u32*)acc; for(i=0;i<MN/2;i++)*q++=0;
  for(k=0;k<4;k++){MV*m=&mv[k]; const s8*t; const s8*c; s16*a=acc; u32 p,ih;u32 f,il; int left=MN;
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
static void mixMode(void){                 /* nach jeder Aenderung von song.v7 */
  int i;CUSTOM[0x9a/2]=0x400;CUSTOM[0x96/2]=8;rasterWait(9);CUSTOM[0x9c/2]=0x400;
  for(i=0;i<4;i++)mv[i].on=0;
  if(song.v7){for(i=0;i<MN*2;i++)mbuf[i]=0;mwh=0;*(volatile u32*)0xdff0d0=(u32)mbuf;CUSTOM[0xd4/2]=MN/2;CUSTOM[0xd6/2]=mper;CUSTOM[0xd8/2]=64;
    CUSTOM[0x9a/2]=0x8400;CUSTOM[0x96/2]=0x8208;}
  else CUSTOM[0xd8/2]=0;
}
static void hwOff(int m){
  if(song.v7){int k;CUSTOM[0x96/2]=m&7;for(k=0;k<4;k++)if(m&(8<<k))mv[k].on=0;}
  else CUSTOM[0x96/2]=m&15;}
static void hwOn(int m){
  if(song.v7){int k;for(k=0;k<4;k++)if(m&(8<<k)){MV*q=&mv[k];q->on=0;q->cs=(const s8*)q->st;q->cl=q->ln?q->ln*2:2;q->pos=0;q->fr=0;q->on=1;}m&=7;}
  else m&=15;
  if(m){rasterWait(9);CUSTOM[0x96/2]=0x8200|m;rasterWait(1);}}
static void hwStart(int v,u32 a){if(song.v7&&v>2){mv[v-3].st=a;return;}if(v<4)*(volatile u32*)(0xdff0a0+v*16)=a;}
static void hwLen(int v,u32 w){if(song.v7&&v>2){mv[v-3].ln=w?w:1;return;}if(v<4)CUSTOM[(0xa4+v*16)/2]=w;}
static void hwPV(int v,int per,int vol){
  if(per<113)per=113;
  if(song.v7&&v>2){MV*q=&mv[v-3];if(q->per!=per){q->per=per;q->inc=((u32)mper<<16)/(u32)per;}q->vol=vol;return;}
  if(v<4){CUSTOM[(0xa6+v*16)/2]=per;CUSTOM[(0xa8+v*16)/2]=vol;}}

static P me; static u32 vblSig,winSig;
static int vblank(void){playerTick();Signal(me,vblSig);return 0;}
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
static u16 pal[8]={0x111,0xfd7,0x8d8,0x776,0xaa9,0x000,0xfff,0x554};
#define PY 120
#define CR 8

static void pc(int x,int y,int ch,int fg,int bg){
  int p,i; const u8*g; if(ch<32||ch>127)ch=32; g=font[ch-32];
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
static int selP,selT,insTop=1,confirmId,textMode;
static int tp(void){return song.ord[pos][trk];}
#define GS (song.v7?8:4)
#define GM (song.v7?30:62)
static int groupOf(int p){int t,g=song.ord[p][0]/GS;for(t=0;t<NT;t++)if(song.ord[p][t]!=g*GS+t)return -1;return g;}
static int findFree(void){int i,p,t;for(i=0;i<BLANK;i++){for(p=0;p<song.len;p++)for(t=0;t<TRACKS;t++)if(song.ord[p][t]==i)goto n;if(tpEmpty(i))return i;n:;}return BLANK;}
static int own(int p,int t){ if(song.ord[p][t]==BLANK){song.ord[p][t]=findFree();} return song.ord[p][t]; }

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
  int t,i,nt=NT,rx=song.v7?0:1; char n[4];
  for(i=0;i<2;i++){u32*d=(u32*)(off.pl[i]+r*640);const u32*s=(const u32*)tmpl[i];int k=160;while(k--)*d++=*s++;}
  opc(rx,r,'0'+r/10,r&3?3:1);opc(rx+1,r,'0'+r%10,r&3?3:1);
  for(t=0;t<nt;t++){
    Cell*c=&cells[song.ord[pos][t]][r];int x=trX+t*trW;
    if(c->note){note3(c->note,n);opc(x,r,n[0],1);opc(x+1,r,n[1],1);opc(x+2,r,n[2],1);}
    if(c->ins){opc(x+fo[1],r,hexd[c->ins>>4],2);opc(x+fo[2],r,hexd[c->ins&15],2);}
    if(c->vol)opc(x+fo[3],r,hexd[c->vol-1],1);
    if(c->fx||c->par){opc(x+fo[4],r,hexd[c->fx],2);opc(x+fo[5],r,hexd[c->par>>4],2);opc(x+fo[6],r,hexd[c->par&15],2);}
  }
}
static const u8 fo4[7]={0,5,6,9,12,13,14},fo7[7]={0,4,5,6,7,8,9}; static const u8*fo=fo4;
static void makeTmpl(void){
  int t,i,p,k,cw; const char*e=song.v7?"--- ......":"---  --  -  ---"; mset(tmpl,0,sizeof tmpl);
  if(song.v7){trX=3;trW=11;LH=10;fo=fo7;cw=10;}else{trX=5;trW=18;LH=18;fo=fo4;cw=15;}
  for(p=0;p<2;p++)for(t=0;t<NT;t++){int x=trX+t*trW;
    for(i=0;i<cw;i++)for(k=0;k<8;k++)tmpl[p][k*80+x+i]=e[i]==' '?0:(i<3?font['-'-32][k]:font['.'-32][k]);
    for(k=0;k<8;k++)tmpl[p][k*80+x-(song.v7?1:2)]=0x10;}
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
static void showPattern(void){
  int L=song.plen[pos],r0=row-CR,a=0,n=17,i; if(view)return;
  if(r0<0){a=-r0;n-=a;r0=0;} if(r0+n>L)n=L-r0;
  WaitBlit();cpLines(0,PY,a*8);if(n>0)cpLines(r0*8+1,PY+a*8,n*8);if(a+n<17)cpLines(0,PY+(a+n)*8,(17-a-n)*8);
  barPlane();
  { Cell*c=&cells[tp()][row];char t[16];int w=fld?1:3,x=trX+trk*trW+fo[fld];
    note3(c->note,t); if(!c->note)t[0]=t[1]=t[2]='-';
    i=fld==1?(c->ins?hexd[c->ins>>4]:'.'):fld==2?(c->ins?hexd[c->ins&15]:'.'):fld==3?(c->vol?hexd[c->vol-1]:'.'):
      !(c->fx||c->par)?'.':fld==4?hexd[c->fx]:fld==5?hexd[c->par>>4]:hexd[c->par&15];
    if(!fld)tx(x,PY+CR*8,t,6,5,w); else pc(x,PY+CR*8,i,6,5); }
}
static void header(void){
  int t;char b[20]; rect(0,111,640,9,7);WaitBlit();
  if(!view)for(t=0;t<NT;t++){int k;if(song.v7){mcpy(b,"1 P..",6);b[0]='1'+t;k=3;}else{mcpy(b,"SPUR 1  PAT ..",15);b[5]='1'+t;k=12;}
    if(song.ord[pos][t]!=BLANK){hex2(song.ord[pos][t]);b[k]=nb[0];b[k+1]=nb[1];}
    tx(trX+t*trW,111,b,mute&(1<<t)?3:trk==t?1:6,7,k+2);}
}

/* ---------- Spuransicht ---------- */
#define AX 8            /* Spalte der ersten Position */
#define AN 18
#define VY 202          /* Lautstaerke-Leiste */
static int arTop;
static void block(int p,int t){
  int x=(AX+(p-arTop)*4)*8,y=PY+t*LH,o,sel=p==selP&&t==selT; char b[5];
  if(p<arTop||p>=arTop+AN)return;
  if(p>=song.len){rect(x,y,32,LH,0);return;}
  o=song.ord[p][t];
  if(song.v7){int e=o==BLANK||tpEmpty(o),bg=sel?(e?3:1):e?0:4;s8 tr=song.trn[p][t];rect(x,y,32,LH,0);rect(x,y,31,LH-1,e&&!sel?7:bg);if(e&&!sel)rect(x+1,y+1,29,LH-3,0);WaitBlit();
    if(o!=BLANK){hex2(o);b[0]=nb[0];b[1]=nb[1];b[2]=tr<0?'-':tr?'+':' ';b[3]=0;tx(x/8,y+1,b,e?(sel?6:3):5,bg,3);}return;}
  if(o==BLANK||tpEmpty(o)){bevel(x,y,31,LH-1,sel?3:0,1);WaitBlit();if(o!=BLANK)tx(x/8+1,y+5,hex2(o),sel?6:3,sel?3:0,2);return;}
  bevel(x,y,31,LH-1,sel?1:4,0);
  hex2(o);b[0]=nb[0];b[1]=nb[1];b[2]=0;
  if(song.trn[p][t]){tx(x/8+1,y+1,b,5,sel?1:4,2);o=song.trn[p][t];b[0]=o<0?'-':'+';if(o<0)o=-o;b[1]='0'+o/10;b[2]='0'+o%10;b[3]=0;if(o<10){b[1]=b[2];b[2]=0;}
    tx(x/8+1,y+9,b,7,sel?1:4,slen(b));}
  else tx(x/8+1,y+5,b,5,sel?1:4,2);
}
static void arHead(void){int i;tx(0,111,"POSITION",6,7,8);for(i=0;i<AN;i++){int p=arTop+i;tx(AX+i*4,111,p<song.len?dec(p,3):"",p==pos?1:6,7,4);}}
static void volBar(int r){
  Cell*c=&cells[song.ord[selP][selT]][r];int x=64+r*8,h=0,b=r&3?0:7;
  rect(x,VY,7,51,0);if(!b==0)rect(x,VY+50,7,1,3);
  if(r>=song.plen[selP]){rect(x,VY,7,51,7);WaitBlit();return;}
  if(c->note&&c->note!=NOTEOFF){h=(c->vol?c->vol:16)*3;rect(x,VY+50-h,6,h,1);rect(x,VY+49-(c->note-1),6,2,2);}
  else if(c->note)rect(x,VY+47,6,3,3);
  WaitBlit();
}
static void arLane(void){int r;char b[9];
  rect(0,PY+72,640,10,7);WaitBlit();
  tx(1,PY+72+1,"LAUTSTAERKE  SPUR",6,7,18);tx(19,PY+72+1,dec(selT+1,1),1,7,2);tx(22,PY+72+1,"POSITION",6,7,9);tx(31,PY+72+1,dec(selP,3),1,7,4);
  tx(36,PY+72+1,"mit der Maus ziehen, gruen = Tonhoehe",6,7,42);
  (void)b;for(r=0;r<ROWS;r++)volBar(r);}
static void arAll(void){
  int p,t; rect(0,PY,640,136,0);WaitBlit();header();arHead();
  for(t=0;t<NT;t++){int ty=PY+t*LH+(song.v7?1:5);tx(1,ty,"SPUR",mute&(1<<t)?3:6,0,4);tx(5,ty,dec(t+1,1),mute&(1<<t)?3:1,0,2);
    for(p=arTop;p<arTop+AN;p++)block(p,t);}
  tx(1,VY+2,"laut",3,0,6);tx(1,VY+42,"leise",3,0,6);arLane();
}
static void redrawLow(void){ if(view)arAll();else{rect(0,PY,640,136,0);WaitBlit();header();renderAll();showPattern();} }

/* ---------- Panel links ---------- */
static void param(int i,const char*l,const char*v){int y=15+i*12;tx(1,y,l,5,4,11);tx(13,y,v,1,0,4);}
static void leftVals(void){
  int g=groupOf(pos);
  param(0,"POSITION",dec(pos,3)); param(1,"PATTERN",g<0?"---":dec(g,2)); param(2,"SONGLAENGE",dec(song.len,3));
  param(3,"ZEILEN",dec(song.plen[pos],2)); param(4,"TEMPO",dec(song.speed,2)); param(5,"OKTAVE",dec(oct,1));
  param(6,"SCHRITT",dec(step,1)); param(7,"INSTRUMENT",hex2(curIns));
}
typedef struct {s16 x,y,w,h;const char*l;} Btn;
#define BX(i) (212+((i)&1)*94),(13+((i)>>1)*14),92,13
#define NB 14
static const Btn btn[NB]={{BX(0),"SONG >"},{BX(1),"PATTERN >"},{BX(2),"STOP"},{BX(3),"EDIT"},{BX(4),"INSTRUM."},{BX(5),"KLANG"},
 {BX(6),"SAMPLES"},{BX(8),"SONG LADEN"},{BX(9),"SPEICHERN"},{BX(10),"SPUREN"},{BX(12),"NEU"},{BX(13),"ENDE"},{BX(7),"MAKRO"},{BX(11),"7 STIMMEN"}};
static void button(int i,int on){const Btn*b=&btn[i];int n=slen(b->l);bevel(b->x,b->y,b->w,b->h,on?3:4,on);
  tx((b->x+b->w/2-n*4+4)/8,b->y+3,b->l,on?6:5,on?3:4,n);}
static int btnOn(int i){return (i==0&&playing==1)||(i==1&&playing==2)||(i==3&&edit)||(i==4&&page==0)||(i==5&&page==1)||(i==6&&page==2)||(i==7&&page==3)||(i==9&&view)||(i==12&&page==5)||(i==13&&song.v7);}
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
static int readDir(void){
  u32 l=Lock((u32)path[page==3],-2);int g,i,j;nent=etop=0;if(!l)return 0;
  if(Examine(l,(u32)fib))while(nent<MAXENT&&ExNext(l,(u32)fib)){
    Ent*e=&ent[nent];e->dir=(s32)g32(fib+4)>0;mcpy(e->n,fib+8,30);e->n[30]=0;
    if(isInfo(e->n)||(page==3&&!e->dir&&!isMdat(e->n)))continue; eidx[nent]=nent;nent++;}
  UnLock(l);
  for(g=nent/2;g>0;g/=2)for(i=g;i<nent;i++){u16 k=eidx[i];for(j=i;j>=g&&ecmp(&ent[k],&ent[eidx[j-g]])<0;j-=g)eidx[j]=eidx[j-g];eidx[j]=k;}
  return 1;
}
static void fileList(void){int i;char*p=path[page==3];int n=slen(p);
  tx(RX,15,n>20?p+n-20:p,5,4,20);tx(RX+21,15,"ZURUECK",6,3,7);
  for(i=0;i<9;i++){int k=etop+i;Ent*e=k<nent?&ent[eidx[k]]:0;
    tx(RX,25+i*9+i/8,e?e->n:"",e&&e->dir?2:1,0,25);}
  rect(615,25,15,82,0);if(nent>9){int h=82*9/nent;if(h<5)h=5;rect(617,25+(82-h)*etop/(nent-9),11,h,4);}WaitBlit();}
static const char*const bl[10]={"NEU","KOPIEREN","EINFUEGEN","LOESCHEN","TON +","TON -","OKTAVE +","OKTAVE -","POS. EINF.","POS. LOE."};
static void blkPage(void){int i;pageClear("BLOCK (Doppelklick: oeffnen)");for(i=0;i<10;i++){int x=408+(i&1)*114,y=26+(i>>1)*16;bevel(x,y,110,15,4,0);tx(x/8+2,y+4,bl[i],5,4,slen(bl[i]));}}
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
static void showPage(void){
  switch(page){case 0:pageClear("INSTRUMENTE");insList();break;case 1:klPage();break;case 5:mkPage();break;
  case 4:blkPage();break;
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
static void startPlay(int m,int r){Disable();playing=0;playerReset();plPos=pos;plRow=r;plTick=0;playing=m;Enable();buttons();}
static void audition(Cell*c){u8 b[16];int n=rowCmds(c,trk,b,0),k;Disable();for(k=0;k<n;k++)patCmd(b+k*4);Enable();}
static void freeSample(int i){Ins*q=&ins[i];int v;s8*d=q->data;u32 n=q->len;
  Disable();for(v=0;v<NT;v++)if(vo[v].mac==macros[i]||ins[i].own){vo[v].state=0;vo[v].dmaW=-1;vo[v].vol=0;vo[v].eFlag=0;vo[v].abC=0;hwOff(1<<v);hwStart(v,emptySample);hwLen(v,1);}
  offLater=0;q->data=0;q->len=q->ls=q->ll=0;Enable();if(q->pool)q->own=q->pool=0;setMacro(i);if(d)FreeMem(d,n);}
static void freePool(void){if(pool)FreeMem(pool,poolLen);pool=0;poolLen=0;}
static void newSong(void){int i;stopPlay();for(i=0;i<NINS;i++)if(ins[i].data){FreeMem(ins[i].data,ins[i].len);ins[i].data=0;}
  freePool();insClear();Disable();songClear();mixMode();Enable();makeTmpl();mute=0;for(i=0;i<NINS;i++)setMacro(i);
  pos=row=trk=fld=selP=selT=arTop=0;curIns=1;dirty=0;}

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
  setMacro(curIns);dirty=1;tx(48,2,hex2(curIns),5,4,3);tx(51,2,q->name,5,4,28);
}
static void songFile(char*o,const char*pre){char t[32];int i;mcpy(t,pre,5);for(i=0;song.name[i]&&i<24;i++){int c=song.name[i];t[5+i]=(c==':'||c=='/'||c==' ')?'_':c;}t[5+i]=0;join(o,path[1],t);}
static int save(int force){
  u32 n,h,i;u8*o;int ok=1;static const u32 zero=0;
  if(!song.name[0]){status("Bitte erst einen Namen eingeben");return 1;}
  songFile(fn,"mdat.");if(!force&&(h=Lock((u32)fn,-2))){UnLock(h);status("Existiert! Nochmal = ersetzen");return 0;}
  n=exportMdat(0);if(!n){status("Mehr als 127 Spur-Patterns");return 1;}
  o=(u8*)AllocMem(n,ANY);if(!o){status("Zu wenig Speicher");return 1;}
  status("Speichere...");exportMdat(o);
  h=Open((u32)fn,1006);if(!h||Write(h,o,n)!=(s32)n)ok=0;if(h)Close(h);FreeMem(o,n);
  if(ok){songFile(fn,"smpl.");h=Open((u32)fn,1006);if(!h||Write(h,(P)&zero,4)!=4)ok=0;
    if(ok&&poolLen&&Write(h,pool,poolLen)!=(s32)poolLen)ok=0;for(i=0;ok&&i<NINS;i++)if(ins[i].len&&Write(h,ins[i].data,ins[i].len)!=(s32)ins[i].len)ok=0;if(h)Close(h);}
  status(ok?"Gespeichert: mdat + smpl":"FEHLER beim Speichern!");if(ok)dirty=0;return 1;
}
static void loadSong(const char*name){
  u32 n,h,i,opl=poolLen,sl=0;u8*b;int r,fremd=0;static s8*od[NINS];static u32 ol[NINS];s8*op=pool;
  join(fn,path[1],name);status("Lade Song...");b=loadFile(fn,&n);if(!b){status("Song nicht ladbar");return;}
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
  if(h)Close(h);Disable();mixMode();Enable();makeTmpl();mute=0;pos=row=trk=fld=selP=selT=arTop=0;curIns=1;dirty=0;drawAll();
  status(!ok?"Samples fehlen/zu wenig RAM":r==2?"Umgesetzt, aber gekuerzt":fremd?"Fremdes TFMX umgesetzt":"Song geladen");}
}

/* ---------- Bedienung ---------- */
static void go(int r){int L=song.plen[pos];while(r<0)r+=L;while(r>=L)r-=L;row=r;showPattern();}
static void setPos(int p){if(p<0)p=0;if(p>=song.len)p=song.len-1;pos=p;if(playing){Disable();plPos=p;if(plRow>=song.plen[p])plRow=0;Enable();}if(row>=song.plen[p])row=0;leftVals();
  if(view){selP=p;if(p<arTop)arTop=p;if(p>=arTop+AN)arTop=p-AN+1;arAll();}else{header();renderAll();showPattern();}}
static void change(int i,int d){
  int t,g,v;
  switch(i){
  case 0:setPos(pos+d);return;
  case 1:g=groupOf(pos);if(g<0)g=song.ord[pos][0]/GS;g+=d;if(g<0)g=0;if(g>GM)g=GM;Disable();for(t=0;t<NT;t++){song.ord[pos][t]=g*GS+t;song.trn[pos][t]=0;}Enable();dirty=1;setPos(pos);return;
  case 2:v=song.len+d;song.len=v<1?1:v>NPOS?NPOS:v;dirty=1;if(pos>=song.len)setPos(song.len-1);if(view){if(selP>=song.len)selP=song.len-1;arAll();}break;
  case 3:v=song.plen[pos]+d;song.plen[pos]=v<1?1:v>ROWS?ROWS:v;dirty=1;if(row>=song.plen[pos])row=song.plen[pos]-1;if(view)arLane();else showPattern();break;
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
static int clipTp=-1;static s8 clipTr;
static void blkAct(int i){
  int o=song.ord[selP][selT],v=song.trn[selP][selT],p;u32 k;
  switch(i){
  case 0:v=findFree();if(v==BLANK){status("Keine freien Patterns mehr");return;}Disable();song.ord[selP][selT]=v;song.trn[selP][selT]=0;Enable();break;
  case 1:clipTp=o;clipTr=v;status("Block kopiert");return;
  case 2:if(clipTp<0){status("Erst einen Block kopieren");return;}Disable();song.ord[selP][selT]=clipTp;song.trn[selP][selT]=clipTr;Enable();break;
  case 3:Disable();song.ord[selP][selT]=BLANK;song.trn[selP][selT]=0;Enable();break;
  case 4:case 5:case 6:case 7:v+=i==4?1:i==5?-1:i==6?12:-12;if(v>24||v<-24)return;song.trn[selP][selT]=v;break;
  case 8:if(song.len>=NPOS){status("Maximale Laenge erreicht");return;}Disable();for(p=song.len;p>selP;p--){mcpy(song.ord[p],song.ord[p-1],TRACKS);mcpy(song.trn[p],song.trn[p-1],TRACKS);song.plen[p]=song.plen[p-1];}
    song.len++;selP++;Enable();break;
  case 9:if(song.len<2)return;Disable();for(p=selP;p<song.len-1;p++){mcpy(song.ord[p],song.ord[p+1],TRACKS);mcpy(song.trn[p],song.trn[p+1],TRACKS);song.plen[p]=song.plen[p+1];}
    song.len--;if(plPos>=song.len)plPos=0;Enable();if(selP>=song.len)selP=song.len-1;break;
  }
  (void)k;dirty=1;pos=selP;trk=selT;if(selP>=arTop+AN)arTop=selP-AN+1;leftVals();if(i>=8)arAll();else{block(selP,selT);arLane();}
}
static int confirmed(int id,const char*m){if(confirmId==id){confirmId=0;return 1;}confirmId=id;status(m);return 0;}
static void press(int i){
  int c=confirmId;if(i!=8&&i!=10&&i!=11&&i!=13)confirmId=0;(void)c;
  switch(i){
  case 0:startPlay(1,0);break; case 1:startPlay(2,0);break; case 2:stopPlay();break;
  case 3:edit=!edit;buttons();break;
  case 4:setPage(0);break;case 5:setPage(1);break;case 6:setPage(2);break;case 7:setPage(3);break;
  case 8:{int f=confirmId==108;confirmId=0;if(!save(f))confirmId=108;}break;
  case 9:view=!view;if(view){selP=pos;selT=trk;page=4;}else{pos=selP;trk=selT;if(row>=song.plen[pos])row=0;if(page==4)page=0;}buttons();showPage();leftVals();redrawLow();break;
  case 10:if(!dirty||confirmed(110,"Alles loeschen? Nochmal = ja")){confirmId=0;newSong();drawAll();}break;
  case 12:setPage(5);break;
  case 13:{int p,t,u=0;if(song.v7){for(p=0;p<song.len;p++)for(t=4;t<7;t++)if(!tpEmpty(song.ord[p][t]))u=1;
      if(u&&!confirmed(113,"Spur 5-7 weg? Nochmal = ja"))break;}
    confirmId=0;stopPlay();Disable();if(song.v7)for(p=0;p<NPOS;p++)for(t=4;t<7;t++)song.ord[p][t]=BLANK;
    song.v7=!song.v7;mixMode();Enable();mute=0;dirty=1;makeTmpl();if(trk>=NT)trk=selT=0;leftVals();buttons();redrawLow();}break;
  case 11:if(!dirty||confirmed(111,"Nicht gespeichert! Nochmal=Ende"))quit=1;break;
  }
}
static void openBlock(void){if(song.ord[selP][selT]==BLANK){song.ord[selP][selT]=findFree();dirty=1;}pos=selP;trk=selT;fld=0;row=0;press(9);}

static int rep,repKind,repIdx,repDir,lmb,mx,my,dragP,dragT=-1,dragV,lastP=-1,lastT,lastClk,frames;
static void fileClick(int i){Ent*e;int k=etop+i,n;char*p=path[page==3];if(k>=nent)return;e=&ent[eidx[k]];
  if(e->dir){n=slen(p);if(n+33>(int)sizeof path[0])return;{char t[160];join(t,p,e->n);mcpy(p,t,slen(t)+1);}showPage();}
  else if(page==2)loadSample(e->n);
  else if(!dirty||confirmed(200+k,"Nicht gespeichert! Nochmal=laden"))confirmId=0,loadSong(e->n);}
static void parent(void){char*p=path[page==3];int n=slen(p);while(n&&p[n-1]!='/'&&p[n-1]!=':')n--;if(!n)return;if(p[n-1]=='/')n--;p[n]=0;showPage();}
static void velAt(int x,int y){int r=(x-64)>>3,v;Cell*c;if(r<0||r>=song.plen[selP])return;c=&cells[song.ord[selP][selT]][r];
  if(!c->note||c->note==NOTEOFF)return;v=(VY+50-y+2)/3;c->vol=v<1?1:v>16?16:v;dirty=1;volBar(r);}
static void act(void){int d=repDir;if(repKind==4){int n=mkLen(mkGet());mkSel+=d;if(mkSel<0)mkSel=0;if(mkSel>=n)mkSel=n-1;mkList();return;}
  if(repKind==1)change(repIdx,d);else if(repKind==2)klChange(repIdx,d);
  else if(repKind==3){etop+=d;if(etop>nent-9)etop=nent-9;if(etop<0)etop=0;fileList();}}
static void mouseDown(int x,int y,int right){
  int i,tm=textMode;if(textMode){textMode=0;title();if(tm==2&&page==5)mkList();}
  lmb=1;repKind=0;rep=14;
  if(y<12){if(x>=196&&x<368){textMode=1;title();status("Name tippen, Return = fertig");}return;}
  if(x<208&&y<111){i=(y-13)/12;if(i<0||i>7)return;if(x>=148&&x<166)repDir=-1;else if(x>=172&&x<190)repDir=1;else return;if(right)repDir*=10;repKind=1;repIdx=i;act();return;}
  if(y<111&&x<400){for(i=0;i<NB;i++){const Btn*b=&btn[i];if(x>=b->x&&x<b->x+b->w&&y>=b->y&&y<b->y+b->h){press(i);return;}}return;}
  if(y<111){
    int l=(y-25)/9;int cx=x/8;
    if(page==0&&y>=25&&l<9){change(7,insTop+l-curIns);return;}
    if(page==1&&y>=26&&y<76){i=((y-26)/10)*2+(cx>=RX+14);cx-=RX+(i&1)*14;if(cx==11)repDir=-1;else if(cx==12)repDir=1;else return;if(right)repDir*=10;repKind=2;repIdx=i;act();if(i==9)repKind=0;return;}
    if(page==5){if(y<24){if(ins[curIns].own&&cx>=RX+10){if(ins[curIns].pool){status("Fremdes Makro bleibt eigen");return;}ins[curIns].own=0;setMacro(curIns);dirty=1;mkPage();}return;}
      if(x>=612){repDir=y<61?-1:1;if(right)repDir*=8;repKind=4;act();return;}
      if(y<97){int n=mkLen(mkGet());l=(y-25)/9;if(mkTop+l>=n)return;mkSel=mkTop+l;cx-=RX;mkCol=cx<4?0:cx<19?1:cx-17;if(mkCol>7)mkCol=7;textMode=2;status("Return Entf Tab=hoeren Esc");mkList();}return;}
    if(page==2||page==3){if(y<24){if(cx>=RX+20)parent();return;}
      if(x>=612){if(nent>9){int h=82*9/nent,ty;if(h<5)h=5;ty=25+(82-h)*etop/(nent-9);repDir=y<ty?-8:y>ty+h?8:0;if(right&&nent>9){etop=(y-25)*(nent-9)/82;if(etop>nent-9)etop=nent-9;fileList();return;}repKind=3;act();}return;}
      if(l<9)fileClick(l);return;}
    if(page==4&&y>=26){i=((y-26)/16)*2+(x>=522);if(i<10)blkAct(i);return;}
    return;
  }
  if(!view){
    if(y<PY){i=(x/8-trX+1)/trW;if(i>=0&&i<NT){mute^=1<<i;Disable();vo[i].state=0;vo[i].vol=0;vo[i].eFlag=0;Enable();header();}return;}
    {int cx=x/8-trX,r=row+(y-PY)/8-CR;if(cx<0)return;i=cx/trW;if(i>=NT)return;trk=i;cx%=trW;for(fld=0;fld<6&&cx>=fo[fld+1];)fld++;
      header();if(!playing&&r>=0&&r<song.plen[pos])row=r;showPattern();}
    return;
  }
  if(y<PY+72){
    int t=(y-PY)/LH,p=arTop+(x/8-AX)/4;if(t>=NT)return;if(y<PY){if(x>=64&&p<song.len)setPos(p);return;}
    if(x<64){mute^=1<<t;Disable();vo[t].state=0;vo[t].vol=0;vo[t].eFlag=0;Enable();arAll();return;}
    if(p>=song.len)return;
    {int op=selP,ot=selT;selP=p;selT=t;pos=p;trk=t;block(op,ot);block(p,t);arHead();arLane();leftVals();if(page!=4)setPage(4);}
    if(p==lastP&&t==lastT&&frames-lastClk<25){lastP=-1;openBlock();return;}
    lastP=p;lastT=t;lastClk=frames;dragP=p;dragT=t;return;
  }
  if(y>=VY-4&&x>=64){dragV=1;velAt(x,y);}
}
static void mouseUp(int x,int y,int shift){
  lmb=0;repKind=0;dragV=0;
  if(view&&dragT>=0&&y>=PY&&y<PY+72&&x>=64){int t=(y-PY)/LH,p=arTop+(x/8-AX)/4;
    if(t<NT&&p<song.len&&(p!=dragP||t!=dragT)){Disable();song.ord[p][t]=song.ord[dragP][dragT];song.trn[p][t]=song.trn[dragP][dragT];
      if(!shift){song.ord[dragP][dragT]=BLANK;song.trn[dragP][dragT]=0;}Enable();dirty=1;selP=p;selT=t;pos=p;trk=t;lastP=-1;arAll();leftVals();status(shift?"Block kopiert":"Block verschoben");}}
  dragT=-1;
}
static const u8 lowK[]={0x31,0x21,0x32,0x22,0x33,0x34,0x24,0x35,0x25,0x36,0x26,0x37,0x38,0x28,0x39,0x29,0x3a};
static const u8 upK[]={0x10,0x02,0x11,0x03,0x12,0x13,0x05,0x14,0x06,0x15,0x07,0x16,0x17,0x09,0x18,0x0a,0x19};
static const u8 hexK[]={0x0a,1,2,3,4,5,6,7,8,9,0x20,0x35,0x33,0x22,0x12,0x23};
static const char az[]="QWERTZUIOP",as[]="ASDFGHJKL",ay[]="YXCVBNM";
static void advance(void){renderRow(row);if(!playing){int r=row+step;go(r);}else showPattern();}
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
  if(textMode){typeName(k,sh);return;}
  if(k==0x67){press(0);return;} if(k==0x65){press(1);return;}
  if(k==0x40){if(playing)stopPlay();else{stopPlay();edit=!edit;buttons();}return;}
  if(k>=0x50&&k<=0x52){oct=k-0x50;leftVals();return;}
  if(k>=0x55&&k<=0x59&&!view){static const u8 f[]={0,16,32,48,63};if(!playing)go(f[k-0x55]>=song.plen[pos]?song.plen[pos]-1:f[k-0x55]);return;}
  if(k==0x4e&&sh){change(0,1);return;} if(k==0x4f&&sh){change(0,-1);return;}
  if(view){
    if(k>=0x4c&&k<=0x4f){int op=selP,ot=selT;if(k==0x4c&&selT)selT--;if(k==0x4d&&selT<NT-1)selT++;if(k==0x4e&&selP<song.len-1)selP++;if(k==0x4f&&selP)selP--;
      pos=selP;trk=selT;leftVals();if(selP<arTop||selP>=arTop+AN){arTop=selP<arTop?selP:selP-AN+1;arAll();}else{block(op,ot);block(selP,selT);arHead();arLane();}return;}
    if(k==0x44){openBlock();return;} if(k==0x46){blkAct(3);return;}
    if((q&8)&&k==0x33){blkAct(1);return;} if((q&8)&&k==0x34){blkAct(2);return;}
  } else {
    if(k==0x4c){if(!playing)go(row-1);return;} if(k==0x4d){if(!playing)go(row+1);return;}
    if(k==0x4e){if(++fld>6){fld=0;trk=(trk+1)%NT;header();}showPattern();return;}
    if(k==0x4f){if(--fld<0){fld=6;trk=(trk+NT-1)%NT;header();}showPattern();return;}
    if(k==0x42){fld=0;trk=(trk+(sh?NT-1:1))%NT;header();showPattern();return;}
  }
  if(!view&&fld==0||view){
    for(i=0;i<17;i++){if(lowK[i]==k)n=oct*12+i+1;if(upK[i]==k)n=oct*12+12+i+1;}
    if(n>48)n=48;
    if(n){Cell a;mset(&a,0,sizeof a);a.note=n;a.ins=curIns;audition(&a);
      if(edit&&!view){c=&cells[own(pos,trk)][row];c->note=n;c->ins=curIns;dirty=1;header();advance();}return;}
  }
  if(view||!edit)return;
  c=&cells[own(pos,trk)][row];
  if(k==0x46){if(sh)mset(c,0,sizeof*c);else if(fld==0)c->note=c->ins=c->vol=0;else if(fld<3)c->ins=0;else if(fld==3)c->vol=0;else c->fx=c->par=0;dirty=1;advance();return;}
  if(k==0x41){c=cells[tp()];if(row){for(i=row-1;i<ROWS-1;i++)c[i]=c[i+1];mset(&c[ROWS-1],0,sizeof*c);row--;dirty=1;renderAll();showPattern();}return;}
  if(k==0x44){c=cells[tp()];for(i=ROWS-1;i>row;i--)c[i]=c[i-1];mset(&c[row],0,sizeof*c);dirty=1;renderAll();showPattern();return;}
  if(fld==0){if(k==0x30||k==0x00||k==0x0d){c->note=NOTEOFF;c->ins=c->vol=0;dirty=1;audition(c);advance();}return;}
  for(i=0;i<16;i++)if(hexK[i]==k)break;if(i==16)return;
  switch(fld){case 1:if(i>7)return;c->ins=(c->ins&15)|i<<4;break;case 2:c->ins=(c->ins&0x70)|i;break;case 3:c->vol=i+1;break;
    case 4:if(i&&i!=3&&i!=4&&i!=10&&i!=12&&i!=14){status("Effekte: 3 4 A C E");return;}c->fx=i;break;case 5:c->par=(c->par&15)|i<<4;break;case 6:c->par=(c->par&240)|i;break;}
  dirty=1;advance();
}

/* ---------- Start ---------- */
static u8 port[34],ioa[68]; static u8 chans[1]={15};
static void vu(void){static u8 old[TRACKS];int t;if(view)return;for(t=0;t<NT;t++){int w=vuPeak[t]>>2;if(w!=old[t]){int x=(trX+t*trW+(song.v7?6:15))*8;if(w)rect(x,113,w,5,2);if(w<16)rect(x+w,113,16-w,5,7);old[t]=w;}}}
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
  LoadRGB4((u8*)scr+44,pal,8);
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
      if(dragV)velAt(mx,my);
      if(playing&&rowFlag){int p,r;rowFlag=0;Disable();p=plPos;r=plRow;Enable();
        if(p!=pos){pos=p;row=r;leftVals();if(view){if(pos<arTop||pos>=arTop+AN){arTop=pos;arAll();}else arHead();}else{header();renderAll();showPattern();}}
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
