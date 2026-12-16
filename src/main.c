/* Simple Tracker fuer Amiga (Kickstart 2.0+, 68000+) */
#define AMIGA 1
#include "core.c"
#include "amiga.h"
#define VERSION "0.24"
#define CUSTOM ((volatile u16*)0xdff000)
#define CHIP 0x10002
#define ANY  0x10000
#ifdef SHOT
static void lg(const char*t,u32 v){u32 h=Open((u32)"PROGDIR:log",1004);char b[10];int i;if(!h)return;Seek(h,0,1);for(i=0;t[i];)i++;Write(h,(P)t,i);for(i=0;i<8;i++)b[i]="0123456789ABCDEF"[v>>(28-i*4)&15];b[8]=10;Write(h,b,9);Close(h);}
#else
#define lg(a,b)
#endif
#include "hw.c"
#include "gfx.c"
#include "edit.c"
#include "view.c"
#include "win.c"
static void cfgIo(int wr){u32 h=Open((u32)"PROGDIR:SimpleTracker.cfg",wr?1006:1005);u8 b[16];int n;if(!h)return;
  if(wr)Write(h,cfg,16);else if((n=Read(h,b,16))>=6&&b[0]=='S'){cfg[2]=b[2]<NTH?b[2]:0;cfg[3]=b[3]<4?b[3]:1;cfg[5]=b[5];if(n>=12){cfg[10]=b[10];cfg[11]=b[11]&1;}if(n==16){cfg[13]=b[13];cfg[14]=b[14]&7;if((cfg[14]&3)==3)cfg[14]&=5;}if(n>=14&&b[12]&&b[12]<17)cfg[12]=b[12];if(b[1]=='V'&&n>=10&&g16(b+6)>=640&&g16(b+8)>=480){cfg[4]=b[4]&1;mcpy(cfg+6,b+6,4);}}Close(h);}
static void playerQuiet(void){Disable();playerReset();Enable();}
#include "smped.c"
#include "sid.c"
#include "pitch.c"
#include "flt.c"
#include "syn.c"
#include "ui.c"
#ifdef SHOT
/* nur fuer Tests: Hilfe-Taste schreibt den Bildschirminhalt als Bitplanes */
static void shot(void){u8*bm=*(u8**)((u8*)scr+88);u32 h=Open((u32)"SYS:shot.raw",1006),i,n=g16(bm)*SH;u8 hd[8];if(!h)return;p16(hd,SW);p16(hd+2,SH);p16(hd+4,g16(bm));p16(hd+6,bm[5]);Write(h,hd,8);for(i=0;i<bm[5];i++)Write(h,*(P*)(bm+8+i*4),n);Close(h);status("Bild geschrieben");}
#endif
#ifdef SHOT
static void bench(void){u32 t,v[6];char b[90],*p=b;int i,k;t=ticks;drawView();WaitBlit();v[0]=ticks-t;
  t=ticks;drawVals();WaitBlit();v[1]=ticks-t;t=ticks;drawInfo();drawTrans();WaitBlit();v[2]=ticks-t;
  t=ticks;if(!view)for(i=0;i<10;i++){row++;showPattern();}else if(view==1)for(i=0;i<10;i++)drawLane(3);else for(i=0;i<10;i++)rollAll();WaitBlit();v[3]=ticks-t;
  to(MAIN);t=ticks;for(i=0;i<1000;i++)rect(300,300,5,5,0);WaitBlit();v[4]=ticks-t;t=ticks;for(i=0;i<200;i++)tx(FIX,200,300,"C-2 01 F C40",6);WaitBlit();v[5]=ticks-t;
  p=add(p,nat?"N ":"- ");t=ticks;for(i=0;i<1000;i++){lockL();unlockL();}p=add(p,num(ticks-t));p=add(p," ");t=ticks;{int X,Y;for(i=0;i<1000;i++){X=Y=300;direct(&X,&Y,5,5);}}p=add(p,num(ticks-t));p=add(p," ");t=ticks;{volatile int X=0;for(i=0;i<10000;i++)X+=i;}p=add(p,num(ticks-t));p=add(p," | ");
  for(k=0;k<6;k++){p=add(p,num(v[k]));p=add(p," ");}status(b);}
#endif
/* Bildschirm im laufenden Betrieb wechseln; die Musik laeuft weiter */
static int mainUp(void){lg("theme ",rtg);useTheme(cfg[2]);lg("win ",0);if(!openWin(MAIN,0,0,SW,SH,0))return 0;lg("nat ",0);to(MAIN);natInit();lg("pat ",nat);patBuf();winSig=1UL<<((u8*)port0)[15];return 1;}
static void scrDown(void){int i;ptrSet(M_STD);phX=-1;ghOn=0;dragK=dragV=dragN=dragE=lmb=0;dragL=0;repZ.rep=0;popShut();for(i=NW-1;i>=0;i--){if(i==SMP&&wn[i].w)smpKeep(1);closeWin(i);}edWin=-1;nz=0;nat=0;curRp=0;CloseScreen(scr);scr=0;}
static void switchMode(int m){static s16 ow,oh,oc;int w,h,c,back=m<0;
  if(back){w=ow;h=oh;c=oc;modeEnd=0;}else{if(!modeEnd){ow=SW;oh=SH;oc=!rtg;}c=m==1;w=c?640:md[m-2][0];h=c?512:md[m-2][1];}
  scrDown();
  if(!openScr(w,h,c)||!mainUp()){if(scr){closeWin(MAIN);CloseScreen(scr);scr=0;}back=1;modeEnd=0;if(!openScr(ow,oh,oc)||!mainUp()){quit=1;return;}status(TX("This resolution cannot be opened","Diese Auflösung geht nicht auf"));}
  arX&=~7;layout();if(view==2)rollFix();drawMain();
  if(!back){modeEnd=ticks+500;askWhat=2;openTool(ASK);}}
/* ---------- Start ---------- */
static u8 port[34],ioa[68]; static u8 chans[1]={15};
static void follow(void){int a=plAbs,p=a/ROWS,r=a%ROWS;if(wn[POP].w)return;
  if(view==1){if(p!=pos){pos=p;if(!dragK){if(a>=arX+arVis()||a<arX){int t;arX=p*ROWS;arHead();for(t=0;t<NT;t++)drawLane(t);arBar();}else arHead();}}if(a>=arX&&a<arX+arVis())phOn(rowX(a),AY,NT*LH-1);else phOff();}
  else if(view==2){pos=p;row=r;if(sel>=0){Part*q=&song.part[sel];if(a>=q->st&&a<q->st+q->len){int z=a-q->st;if((z<rX||z>=rX+EV)&&!dragN&&!dragV)rScroll(z/EV*EV);if(z>=rX&&z<rX+EV)phOn(NX+(z-rX)*RW,NTY,RN*RH);else phOff();}else phOff();}}
  else if(p!=pos){pos=p;row=r;patHead();showAll();}
  else if(r!=row){row=r;showPattern();}
  drawPos();}
int amain(void){
  P wbm=0;u8*proc;int i;u32 oldWin;P audioOk=0;
  SysBase=*(P*)4;me=(P)FindTask(0);proc=me;
  if(!*(u32*)(proc+172)){WaitPort(proc+92);wbm=(P)GetMsg(proc+92);}
  DosBase=OpenLibrary("dos.library",36);IntBase=OpenLibrary("intuition.library",36);GfxBase=OpenLibrary("graphics.library",36);KeyBase=OpenLibrary("keymap.library",36);
  if(!DosBase||!IntBase||!GfxBase)goto out;
  if(!(g16((u8*)SysBase+296)&2)){static const char t[]="Simple Tracker needs a 68020 or better.\n";u32 o=Output();if(o)Write(o,(P)t,sizeof t-1);goto out;}
  oldWin=*(u32*)(proc+184);*(u32*)(proc+184)=~0UL;
  fib=(u8*)(((u32)fibBuf+3)&~3);
  for(i=0;i<2;i++){dr[i].e=(Ent*)AllocMem(MAXENT*sizeof(Ent),ANY);dr[i].x=(u16*)AllocMem(MAXENT*2,ANY);if(!dr[i].e||!dr[i].x)goto mem;}dr[1].songs=1;
  emptySample=AllocMem(8,CHIP);mbuf=(s8*)AllocMem(MN*2,CHIP);if(!emptySample||!mbuf||!fontInit()||!ptrInit())goto mem;
  ledWas=ledNow();mixInit();cfgIo(0);mper=mixP[cfg[3]];
  lg("gfxver ",g16((u8*)GfxBase+20));AddFont(tf[UI]);p16(tf[UI]+30,1);lg("list ",0);listModes();lg("modes ",nMd);       /* eine Benutzung vormerken, damit sie beim Bildschirmwechsel bleibt */
itMenu=-1;
  lg("scr ",0);if(!openScr(g16(cfg+6),g16(cfg+8),cfg[4]))goto font;
  if(!mainUp())goto scrc;
  i=AllocSignal(-1);port[8]=4;port[15]=i;*(P*)(port+16)=me;{u8*l=port+20;*(P*)l=l+4;*(P*)(l+4)=0;*(P*)(l+8)=l;}
  *(P*)(ioa+14)=port;ioa[9]=127;*(const u8**)(ioa+34)=chans;p32(ioa+38,1);
  if(!OpenDevice("audio.device",0,ioa,0))audioOk=ioa;
  {static const char*const p[3]={"PROGDIR:ST-XX","SYS:ST-XX",""};for(i=0;i<3;i++){u32 l;mcpy(dr[0].path,p[i],slen(p[i])+1);if(!p[i][0])break;l=Lock((u32)p[i],-2);if(l){UnLock(l);mcpy(srBase,p[i],slen(p[i])+1);break;}}}      /* Sampledisks neben dem Programm oder im Hauptverzeichnis */
  mcpy(dr[1].path,"PROGDIR:Songs",14);{u32 l=Lock((u32)dr[1].path,-2);if(!l)l=CreateDir((u32)dr[1].path);if(l)UnLock(l);}
  irq3.type=2;irq3.name="SimpleTracker";irq3.code=mixStub;oldVec=SetIntVector(10,&irq3);
  lg("draw ",0);newSong();layout();drawMain();lg("ok ",0);status(audioOk?"Simple Tracker " VERSION:TX("Audio is in use by another program!","Audio ist von einem anderen Programm belegt!"));
  i=AllocSignal(-1);vblSig=1UL<<i;
  irq.type=2;irq.pri=-10;irq.name="SimpleTracker";irq.code=vblStub;AddIntServer(5,&irq);clockOn();lg("cia ",ciaT);
  while(!quit){
    u32 s=Wait(vblSig|winSig);P m;
    while((m=(P)GetMsg(port0))){u8*u=m;u32 cl=g32(u+20);int cd=g16(u+24),q=g16(u+26),x=(s16)g16(u+32),y=(s16)g16(u+34),w;P iw=*(P*)(u+44);ReplyMsg(m);
      for(w=0;w<NW&&wn[w].w!=iw;)w++;if(w==NW)continue;if((cl==8&&!(cd&0x80))||(cl==0x400&&!(cd&0x80)))tipHide();if(w==TIP)continue;x-=wn[w].ox;y-=wn[w].oy;
      if(cl==0x400||cl==8){modQ=q&0xff;if(cl==0x400&&(cd&0x7f)>=0x60&&(cd&0x7f)<=0x67){static const u8 b[8]={1,2,0,8,0x10,0x20,0x40,0x80};int z=b[cd&7];if(cd&0x80)modQ&=~z;else modQ|=z;}}
      if(cl==0x400){
#ifdef SHOT
#endif
        key(w,cd,q);}
      else if(cl==0x200){if(w==SMP)shutTool(w);else cancelWin(w);}
      else if(cl==8){mQ=q;if(cd==0x68)mouseDown(w,x,y,0);else if(cd==0x69)mouseDown(w,x,y,1);else if(cd==0xe8||cd==0xe9)mouseUp(x,y,q&3);}
      to(MAIN);if(quit)break;}
    if(quit)break;
    if(modeEnd&&(s32)(ticks-modeEnd)>=0)newMode=-1;
    if(newMode){int k=newMode;newMode=0;switchMode(k);if(quit)break;continue;}
    if(srWant)srRun();if(smpWant){smpTry();to(MAIN);}
    if(s&vblSig){frames++;if(frames%25==0){drawMem(0);to(MAIN);}
      if(wn[POP].w)popHover();popWatch();hearTick();tipTick();to(MAIN);
      if(frames%25==12&&!lmb&&!bakN&&!smpWant&&!syWant&&syK<0)varSync();
      if(frames%25==6&&!lmb&&!bakN&&!smpWant&&!syWant&&syK<0&&!srWant)mxSync();
      if(cfgD&&frames-cfgD>150){cfgD=0;cfgIo(1);}
      mx=(s16)g16((u8*)wn[MAIN].w+14);my=(s16)g16((u8*)wn[MAIN].w+12);
      ptrHover(mx,my);
      if(lmb&&repZ.rep&&--rep<=0){rep=3;cmd(repZ.cmd,repZ.arg,repR);}
      synTick();mxTick();inDrag();if(dragV)velAt(mx-INW,my);if(dragN)rollDrag(mx-INW,my);if(dragK)dragArr(mx-INW,my);
      if(dragE&&wn[SND].w){sedDrag((s16)g16((u8*)wn[SND].w+14)-wn[SND].ox,(s16)g16((u8*)wn[SND].w+12)-wn[SND].oy);to(MAIN);}
      if(dragL){List*l=dragL;int H=l->rows*LR,y=(s16)g16((u8*)wn[l->win].w+12)-wn[l->win].oy-l->y;if(l->n>l->rows)lsTop(l,(y*l->n/H)-l->rows/2);to(MAIN);}
      if(playing&&rowFlag&&(dragK<6||dragK==9)&&dragN!=7&&!mqOn){rowFlag=0;follow();}
      vu(0);mxVu();inTick();}
  }
  if(cfgD)cfgIo(1);song.led=0;ledSet();
  clockOff();Disable();playing=0;playerReset();Enable();RemIntServer(5,&irq);CUSTOM[0x9a/2]=0x400;CUSTOM[0x96/2]=15;CUSTOM[0x9c/2]=0x400;SetIntVector(10,oldVec);smpKeep(1);edExit();freePool();
  for(i=0;i<NINS;i++)if(ins[i].data){FreeMem(ins[i].data,ins[i].len);ins[i].data=0;}
  if(audioOk)CloseDevice(ioa);
  FreeSignal(port[15]);for(i=0;i<32;i++)if(vblSig>>i&1)FreeSignal(i);
  for(i=NW-1;i>=0;i--)closeWin(i);
scrc:if(scr)CloseScreen(scr);
font:RemFont(tf[UI]);
mem:srExit();if(mData)FreeMem(mData,NM*MDW*4);if(pc_)FreeMem(pc_,PCSZ);fontExit();for(i=0;i<2;i++){if(dr[i].e)FreeMem(dr[i].e,MAXENT*sizeof(Ent));if(dr[i].x)FreeMem(dr[i].x,MAXENT*2);}if(emptySample)FreeMem((P)emptySample,8);if(mbuf)FreeMem(mbuf,MN*2);
  *(u32*)(proc+184)=oldWin;
out:if(KeyBase)CloseLibrary(KeyBase);if(GfxBase)CloseLibrary(GfxBase);if(IntBase)CloseLibrary(IntBase);if(DosBase)CloseLibrary(DosBase);
  if(wbm)ReplyMsg(wbm);
  return 0;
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
