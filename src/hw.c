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
/* Bei 4 Spuren liegt jede Spur auf dem Kanal, den das Mischpult bestimmt (0 und 3 links, 1 und 2 rechts) */
#define HC(v) (MIX?(v):song.ch[v]&3)
static int hcM(int m){int v,r=0;for(v=0;v<4;v++)if(m>>v&1)r|=1<<HC(v);return r;}
/* LED-Filter: Bit 1 an CIA-A, 0 = an. Solange der Song nichts vorgibt, bleibt er, wie er war */
static u8 ledWas;
static int ledNow(void){return !(*(volatile u8*)0xbfe001&2);}
static void ledSet(void){int on=song.led?song.led==1:ledWas;if(on==ledNow())return;Disable();if(on)*(volatile u8*)0xbfe001&=~2;else *(volatile u8*)0xbfe001|=2;Enable();}
static void hwOff(int m){
  if(sim)return;
  if(MIX){int k;CUSTOM[0x96/2]=m&7;for(k=0;k<5;k++)if(m&(8<<k))mv[k].on=0;}
  else CUSTOM[0x96/2]=hcM(m);}
static void hwOn(int m){
  if(sim)return;
  if(MIX){int k;for(k=0;k<5;k++)if(m&(8<<k)){MV*q=&mv[k];q->on=0;q->cs=(const s8*)q->st;q->cl=q->ln?q->ln*2:2;q->pos=0;q->fr=0;q->on=1;}m&=7;}
  else m=hcM(m);
  if(m){rasterWait(9);CUSTOM[0x96/2]=0x8200|m;rasterWait(1);}}
static void hwStart(int v,u32 a){if(sim)return;if(MIX&&v>2){mv[v-3].st=a;return;}if(v<4)*(volatile u32*)(0xdff0a0+HC(v)*16)=a;}
static void hwLen(int v,u32 w){if(sim)return;if(MIX&&v>2){mv[v-3].ln=w?w:1;return;}if(v<4)CUSTOM[(0xa4+HC(v)*16)/2]=w;}
static void hwPV(int v,int per,int vol){
  if(sim)return;
  if(per<113)per=113;
  if(MIX&&v>2){MV*q=&mv[v-3];if(q->per!=per){q->per=per;q->inc=((u32)mper<<16)/(u32)per;}q->vol=vol;return;}
  if(v<4){v=HC(v);CUSTOM[(0xa6+v*16)/2]=per;CUSTOM[(0xa8+v*16)/2]=vol;}}

static P me; static u32 vblSig,winSig;
static volatile u32 ticks;
/* Der Player laeuft im BPM-Takt: CIA-B-Timer -> Softint, damit der Mischer (Level 4) weiter dazwischen darf.
   Ist kein Timer frei, zaehlt die Bildfrequenz im richtigen Verhaeltnis. */
static struct {P s,p;u8 type,pri;const char*name;P data;void(*code)(void);} irqC,irqS;
static P ciaB; static int ciaT=-1; static u8 curBpm; static int bpmAcc;
#define CIAB(o) (*(volatile u8*)(0xbfd000+(o)))
static int tick(void){if(!sim)playerTick();return 0;}
static int ciaInt(void){Cause(&irqS);return 0;}
static void setRate(void){u32 e=*(u32*)((u8*)SysBase+568);curBpm=song.bpm;if(ciaT<0)return;if(e<600000||e>800000)e=709379;e=e*5/2/(curBpm<32?125:curBpm);if(e>65535)e=65535;
  if(ciaT){CIAB(0x600)=e;CIAB(0x700)=e>>8;}else{CIAB(0x400)=e;CIAB(0x500)=e>>8;}}
static void clockOn(void);
static void clockOff(void){if(ciaT<0)return;Disable();if(ciaT)CIAB(0xf00)&=0xfe;else CIAB(0xe00)&=0xfe;Enable();RemICR(ciaB,ciaT,&irqC);ciaT=-1;}
static int vblank(void){ticks++;if(song.bpm!=curBpm)setRate();if(ciaT<0){bpmAcc+=song.bpm;while(bpmAcc>=125){bpmAcc-=125;tick();}}Signal(me,vblSig);return 0;}
static int tick(void) __attribute__((used)); static int ciaInt(void) __attribute__((used));
asm("	.text\n	.even\nciaStub:	movem.l %d2-%d7/%a2-%a6,-(%sp)\n	jsr ciaInt\n	movem.l (%sp)+,%d2-%d7/%a2-%a6\n	moveq #0,%d0\n	rts\n");
asm("	.text\n	.even\ntickStub:	movem.l %d2-%d7/%a2-%a6,-(%sp)\n	jsr tick\n	movem.l (%sp)+,%d2-%d7/%a2-%a6\n	moveq #0,%d0\n	rts\n");
extern void ciaStub(void),tickStub(void);
static void clockOn(void){int k;irqS.type=2;irqS.pri=32;irqS.name="SimpleTracker";irqS.code=tickStub;irqC.type=2;irqC.name="SimpleTracker";irqC.code=ciaStub;
  ciaB=OpenResource("ciab.resource");if(ciaB)for(k=1;k>=0;k--)if(!AddICR(ciaB,k,&irqC)){Disable();ciaT=k;setRate();if(k)CIAB(0xf00)=(CIAB(0xf00)&0x80)|0x11;else CIAB(0xe00)=(CIAB(0xe00)&0xc0)|0x11;Enable();break;}}
asm("	.text\n	.even\nvblStub:	movem.l %d2-%d7/%a2-%a6,-(%sp)\n	jsr vblank\n	movem.l (%sp)+,%d2-%d7/%a2-%a6\n	moveq #0,%d0\n	rts\n");
extern void vblStub(void);
static int vblank(void) __attribute__((used));
static struct {P s,p;u8 type,pri;const char*name;P data;void(*code)(void);} irq,irq3; static P oldVec;
