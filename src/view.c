/* ---------- Hauptfenster ---------- */
enum {C_NONE,C_NEW,C_OPEN,C_SAVE,C_SAVEAS,C_SONGNAME,C_SETUP,C_QUIT,C_UNDO,C_PART,C_EDITPART,C_PATPART,C_RENAME,C_TRN,C_SMP,C_LST,C_SND,C_MAC,
 C_PLAY,C_PLAYPAT,C_STOP,C_REC,C_RECORD,C_LOOP,C_TOP,C_SEEK,C_VIEW,C_ZOOM,C_LH,C_TOOL,C_RSCR,C_DRUM,C_DRUMNEW,C_SETPAD,C_PADNEW,C_PADTUNE,C_DLY,C_DLYWIN,C_DTIME,C_DVOL,C_DREP,C_MEM,C_LANG,C_SYN,C_SYG,C_SYSTEP,C_SYW,C_SYK,C_SYPOP,C_SYSET,C_SYNEW,C_SYRND,C_PADSID,C_UNMUTE,C_MODE,C_MENU,
 C_RASSET,C_EDINS,C_EDONE,C_TTYPE,C_SVASK,C_SVSET,C_SVADD,C_SFILT,C_SALL,C_SDEL,C_SRFLD,C_SRCAT,C_SRNEW,
 C_TEMPO,C_LEN,C_OCT,C_STEP,C_INS,C_RASTER,C_PST,C_PLEN,C_PTRN,C_SVOL,C_CONT,C_LANEPOP,C_PINSPOP,C_TINSPOP,C_SETLANE,C_SETPINS,C_SETTINS,C_MUTE,C_SOLO,C_ROLLUP,
 C_PARENT,C_DISK,C_OK,C_CANCEL,C_FMT,C_KVAL,C_SED,C_ENV,C_AUTO,C_THEME,C_RATE,C_SIZE,C_SETSIZE,C_KEEP,C_FIELD,C_SBAR,C_DELINS,C_MIX,C_MXDOCK,C_MXB,C_MXF,C_MXFLT,C_MXP,C_LED,C_ADDTRK,C_INSP,C_SWING,C_INB,C_INFD,C_ITRN,C_IOFF,C_TUNE,C_SFX,C_SCH,C_FXPOP,C_CHPOP,C_CHOWN,C_CHJOIN,C_MXFX,C_MXBAKE,C_WIDE,C_PING,C_ARPPOP,C_ARP,C_MERGEPOP,C_MERGE,C_SLICEPOP,C_SLICE,C_ED,C_REDO};
#define MBH 19
#define TBH 30
#define ILH 21
#define CY (MBH+TBH+ILH)
#define TRH 42
#define CB (SH-TRH)
#define LSH 21
#define LHMIN 19             /* flacher passen M und S nicht mehr */
static int EV=ROWS,eZ=ROWS;                     /* sichtbare Zeilen im Editor, Zoom mit Shift + Mausrad */
#define LPH 12              /* Loop-Leiste ueber Lineal und Noten */
#define TX0MIN 140          /* schmaler bleibt vom Namen nichts uebrig */
static int LHX,TX0,LH,AY,ASY,VY,VH,SY,NX=64,NTY,RH=10,RN,RW,LX,LW,PTY,PRN,CR,TWP;
static int MXH,MB; static void mxDraw(void); static void mxNames(void);       /* angedocktes Mischpult: Hoehe und obere Kante (= Unterkante der Ansicht) */
#define MXMIN 100
static int keyW,keyB;                                        /* Stifte fuer weisse/schwarze Tasten */
static int mxMax(void){int a=CY+17+LPH+NT*LHMIN+13,b=CY+14+LPH+KIT*12;a=CB-(a>b?a:b)-LSH-36;return a<MXMIN?MXMIN:a;}
static void layout(void){
  INW=cfg[14]&4&&view?SW>=780?158:150:0;wn[VIEW]=wn[MAIN];wn[VIEW].ox+=INW;
  MXH=cfg[14]&1?clampi(cfg[13]?cfg[13]*2:SH>=580?136:112,MXMIN,mxMax()):0;MB=CB-MXH;VH=SH>=580?clampi(SH/6,104,180):80;if(MXH){int m=MB-LSH-(CY+17+LPH+NT*28+13);VH=clampi(VH,36,m<36?36:m);}VY=MB-VH;SY=VY-LSH;TX0=cfg[5]?clampi(cfg[5]*2,TX0MIN,VW-230):VW>=780?196:170;      /* am rechten Rand ziehbar */
  AY=CY+17+LPH;ASY=SY-13;LHX=(ASY-AY)/NT;if(LHX>120)LHX=120;{int m=SH>=700?72:48;LH=cfg[10]?clampi(cfg[10],LHMIN,LHX):mn64(LHX,m);}
  NTY=CY+14+LPH;if(view==2&&drumSel()){RN=KIT;RH=clampi((SY-NTY)/KIT,12,26);NX=VW>=780?156:134;}else{NX=64;RH=clampi((SY-NTY)/NOTEMAX,10,16);RN=(SY-NTY)/RH;if(RN>NOTEMAX)RN=NOTEMAX;}EV=view==2?eZ:ROWS;if(view==2&&(VW-NX-18)/EV<4)EV=eZ=ROWS;RW=(VW-NX-18)/EV;
  LX=view==2?NX:TX0;LW=view==2?RW:(VW-TX0-2)/ROWS;
  PTY=CY+20;PRN=(MB-PTY)/13;if(!(PRN&1))PRN--;CR=PRN/2;TWP=(VW-30)/NT/6*6;if(TWP>240)TWP=240;
  {const u32*c=theme[cfg[2]].c;keyW=(c[LIGHT]>>8&255)>(c[BTX]>>8&255)?LIGHT:BTX;keyB=DARK;}
}
/* Abspiellinie: XOR, vor jedem Neuzeichnen darunter wegnehmen */
static int phX=-1,phY,phH;
static void phOff(void){int o=cwin;if(phX<0)return;to(VIEW);xorr(phX,phY,1,phH);phX=-1;to(o);}
static void phOn(int x,int y,int h){int o=cwin;if(x==phX)return;phOff();if(x<0)return;phX=x;phY=y;phH=h;to(VIEW);xorr(x,y,1,h);to(o);}
static char stB[180]; static int stLong;                  /* stLong: passt nicht in die Zeile, kommt als Kasten darunter */
 static s16 mnX[8];
/* Speicheranzeige rechts oben: belegter Anteil von Chip- und Fast-RAM */
static u32 memT[2],memF[2]; static s16 memO[2]={-1,-1};
static void memRead(void){u8*h,*n;memT[0]=memT[1]=memF[0]=memF[1]=0;Forbid();for(h=*(u8**)((u8*)SysBase+322);(n=*(u8**)h);h=n){int k=g16(h+14)&2?0:1;memT[k]+=g32(h+24)-g32(h+20);memF[k]+=g32(h+28);}Permit();}
/* genau sagen, was fehlt, damit man gegensteuern kann */
static void noChip(u32 n){char b[80],*p=b;memRead();p=add(p,TX("Chip RAM: ","Chip-RAM: "));p=add(p,num((n+1023)>>10));p=add(p,TX(" KB needed, "," KB nötig, "));p=add(p,num(memF[0]>>10));add(p,memF[0]>n+1024?TX(" KB free, but in pieces. Save and reload the song"," KB frei, aber zerstückelt. Song speichern und neu laden"):TX(" KB free. Clear unused instruments"," KB frei. Unbenutzte Instrumente leeren"));status(b);}
static int memPc(int k){u32 t=memT[k]>>10,u=(memT[k]-memF[k])>>10;return t?(u*100+t/2)/t:-1;}
static int memX(void){return SW-(memT[1]&&SW>=780?112:56);}
static void drawMem(int all){int k,x,o=cwin,n;memRead();n=memT[1]&&SW>=780?2:1;x=memX();to(MAIN);if(all)rect(x-4,0,SW-x+4,MBH-1,PANEL);
  for(k=0;k<n;k++,x+=56){int p=memPc(k),w;char b[12],*q;if(p==memO[k]&&!all)continue;memO[k]=p;q=add(b,k?"Fast ":"Chip ");q=add(q,num(p));add(q,"%");
    rect(x,1,52,MBH-3,PANEL);tx(SMALL,x,2,b,TXT);rect(x,13,50,3,FLD);w=p*50/100;if(w>50)w=50;rect(x,13,w,3,p>=85?TC+3:TC+1);}
  zone(C_MEM,0,memX(),0,SW-memX(),MBH,0);to(o);}
static void drawStatus(void){int o=cwin,x=mnX[7]+6,e=memX()-8;to(MAIN);rect(x,1,e-x,MBH-3,PANEL);{int w=tw(UI,stB);if(w>e-x-2){w=e-x-2;if(stLong<0)stLong=1;}txw(UI,e-w,4,w,stB,TXT);}to(o);}
static void status(const char*s){s=tr(s);int n=slen(s);if(n>179)n=179;stLong=-1;if(s!=stB)mcpy(stB,s,n);stB[n]=0;if(wn[MAIN].w)drawStatus();if(stLong<0)stLong=0;}

static const char*const mnT[7]={T2("File","Datei"),T2("Edit","Bearbeiten"),"Part","Instrument","Transport",T2("View","Ansicht"),T2("Mode","Modus")};
static void drawMenuBar(int on){int i,x=6;rect(0,0,SW,MBH-1,PANEL);rect(0,MBH-1,SW,1,DARK);
  for(i=0;i<7;i++){int w=tw(BOLD,mnT[i])+14;mnX[i]=x;if(i==on)rect(x,1,w,MBH-2,ACC);tx(BOLD,x+7,4,mnT[i],i==on?DARK:TXT);zone(C_MENU,i,x,0,w,MBH,0);x+=w;}mnX[7]=x;drawMem(1);drawStatus();}
typedef struct {u8 ic;s16 cmd,arg;} Tool;
static const Tool tools[]={{I_NEW,C_NEW,0},{I_OPEN,C_OPEN,0},{I_SAVE,C_SAVE,0},{I_SAVEAS,C_SAVEAS,0},{255},{I_UNDO,C_UNDO,0},{I_COPY,C_ED,1},{I_PASTE,C_ED,2},{I_DEL,C_ED,5},{255},{I_ARROW,C_TOOL,0},{I_PEN,C_TOOL,3},{I_CUT,C_TOOL,1},{I_GLUE,C_TOOL,2},{255},
 {I_VTR,C_VIEW,1},{I_VNO,C_VIEW,2},{I_VPA,C_VIEW,0},{255},{I_SMP,C_SMP,0},{I_INS,C_LST,0},{I_SND,C_SND,0},{I_MAC,C_MAC,0},{I_MIX,C_MIX,0},{I_SID,C_SYN,0},{I_INSP,C_INSP,0},{I_SET,C_SETUP,0}};
static int toolOn(const Tool*t){return t->cmd==C_VIEW?view==t->arg:t->cmd==C_TOOL?tool==t->arg:t->cmd==C_SMP?wn[SMP].w!=0:t->cmd==C_LST?wn[LST].w!=0:t->cmd==C_SND?wn[SND].w!=0:t->cmd==C_MAC?wn[MAC].w!=0:t->cmd==C_INSP?(cfg[14]&4)!=0:t->cmd==C_MIX?(cfg[14]&1)||wn[MXW].w!=0:t->cmd==C_SETUP?wn[SET].w!=0:t->cmd==C_SYN?wn[SID].w!=0:0;}
static void drawTools(void){int i,x=4,y=MBH,o=cwin;to(MAIN);rect(0,y,SW,TBH-1,PANEL);rect(0,y,SW,1,LIGHT);rect(0,y+TBH-1,SW,1,DARK);
  for(i=0;i<(int)(sizeof tools/sizeof*tools);i++){const Tool*t=&tools[i];if((t->cmd==C_SYN||t->cmd==C_MAC)&&SW<780)continue;if(t->ic==255){rect(x+3,y+4,1,TBH-9,DARK);rect(x+4,y+4,1,TBH-9,LIGHT);x+=8;continue;}
    {int on=toolOn(t);bevel(x,y+2,25,TBH-5,on?LIGHT:PANEL,on);icon(t->ic,x+3,y+6,0);zone(t->cmd,t->arg,x,y+2,25,TBH-5,0);x+=26;}}
  if(SW>=780){x+=8;tx(SMALL,x,y+10,"Song",TXT);x+=26;}else x+=4;{int w=mn64(SW-x-6,220);frame(x,y+6,w,17,DARK,LIGHT);rect(x+1,y+7,w-2,15,FLD);txw(UI,x+5,y+9,w-10,song.name,LCD);zone(C_SONGNAME,0,x,y+6,w,17,0);}
  to(o);}
static const char*insName(int k){return ins[k].name[0]?ins[k].name:ins[k].len?TX("(no name)","(ohne Namen)"):TX("empty","leer");}
static const char*partIns(void){int k=sel<0?0:song.part[sel].ins;return k?insName(k):TX("same as track","wie die Spur");}
static const u8 rs[7]={1,2,4,8,16,32,64}; static const char*const rsN[7]={"1/16","1/8","1/4","1/2","1/1",T2("2 bars","2 Takte"),T2("4 bars","4 Takte")};
static int rsI(void){int i=0;while(i<6&&rs[i]<raster)i++;return i;}
/* Infozeile wie in Cubase: Werte des gewaehlten Parts */
static int vNum(int c);static int ilX; static void ilab(const char*s){tx(SMALL,ilX,CY-ILH+6,s,TXT);ilX+=tw(SMALL,s)+3;}
static void ilspin(int cmd,const char*l,int w,const char*v){ilab(l);spin(cmd,ilX,CY-ILH+2,w,v);ilX+=w+7;}
static void posStr(char*o,int a){mcpy(o,dec(a/ROWS,3),3);o[3]='.';mcpy(o+4,dec(a%ROWS,2),3);}
static void drawInfo(void){char b[12];pFix();int y=CY-ILH,o=cwin;to(MAIN);rect(0,y,SW,ILH-1,PANEL);rect(0,y,SW,1,LIGHT);rect(0,y+ILH-1,SW,1,DARK);
  {int c;for(c=C_RASTER;c<=C_CONT;c++)zcmd(c);zcmd(C_RENAME);}
  ilX=6;
  if(view){ilab(TX("Grid","Raster"));drop(C_RASTER,0,ilX,y+2,66,rsN[rsI()],1);ilX+=73;ilspin(C_SVOL,TX("Volume","Laut"),40,num(vNum(stdV)));
    if(sel>=0){Part*p=&song.part[sel];int w=SW>=780?110:66;
      ilab("Name");frame(ilX,y+2,w,17,DARK,LIGHT);rect(ilX+1,y+3,w-2,15,FLD);txw(UI,ilX+5,y+5,w-8,p->name[0]?p->name:"-",LCD);zone(C_RENAME,0,ilX,y+2,w,17,0);ilX+=w+7;
      posStr(b,p->st);ilspin(C_PST,"Start",62,b);ilspin(C_PLEN,TX("Length","Länge"),40,num(p->len));if(song.drum[p->trk]){ilX+=4;tx(UI,ilX,y+5,dV(p->trk)==2?TX("Drums, 2 hits at once","Drums, 2 Schläge gleichzeitig"):TX("Drums, 1 hit at a time","Drums, 1 Schlag gleichzeitig"),DIM);}
      else{int w;ilspin(C_PTRN,TX("Tune","Ton"),42,sgn(p->trn));w=mn64(SW-ilX-36,150);ilab(SW>=780?"Instrument":"Ins");w=mn64(SW-ilX-6,150);drop(C_PINSPOP,0,ilX,y+2,w,partIns(),p->ins!=0);}}
    else tx(UI,ilX+8,y+5,TX("No part selected. Double-click an empty spot to create one.","Kein Part gewählt. Doppelklick auf eine leere Stelle legt einen an."),DIM);}
  else{int k=partHere();ilspin(C_CONT,TX("Part data","Part-Inhalt"),42,k<0?"--":hex2(song.part[k].tp));ilab(TX("Track","Spur"));tx(BOLD,ilX,y+5,num(trk+1),TXT);ilX+=16;
    tx(UI,ilX+8,y+5,edit?TX("Input is on","Eingabe ist an"):TX("* records, Shift + Space enters notes while stopped","Stern nimmt auf, Shift + Leertaste gibt im Stand ein"),edit?TXT:DIM);}
  to(o);}

/* ---------- Transportleiste ---------- */
static int trPX,trVX;
static void drawPos(void){char b[12];int o=cwin,y=CB+7;to(MAIN);posStr(b,playing?plAbs:view==1?curAbs:view==2&&sel>=0?song.part[sel].st+rr:pos*ROWS+row);rect(trPX+1,y+1,SW>=780?106:84,27,FLD);txc(BIG,trPX+1,y+7,SW>=780?106:84,b,LCD);to(o);}
static u8 vuO[TRACKS]; static void vu(int all);
static const Tool trn[]={{I_TOP,C_TOP,0},{I_REW,C_SEEK,-1},{I_FF,C_SEEK,1},{I_LOOP,C_PLAYPAT,0},{I_STOP,C_STOP,0},{I_PLAY,C_PLAY,0},{I_REC,C_RECORD,0}};
static void trLab(int x,const char*s){tx(SMALL,x+1,CB+4,s,TXT);}
static void drawTrans(void){int i,x=6,y=CB,bw=SW>=780?31:26,o=cwin;if(!wn[MAIN].w)return;to(MAIN);rect(0,y,SW,TRH,PANEL);rect(0,y,SW,1,DARK);rect(0,y+1,SW,1,LIGHT);
  for(i=0;i<7;i++){const Tool*t=&trn[i];int on=(t->cmd==C_PLAY&&playing==1)||(t->cmd==C_PLAYPAT&&playing==2)||(t->cmd==C_RECORD&&edit)||(t->cmd==C_STOP&&!playing);
    bevel(x,y+7,bw-1,29,on?LIGHT:PANEL,on);icon(t->ic,x+(bw-21)/2,y+13,0);zone(t->cmd,t->arg,x,y+7,bw-1,29,t->cmd==C_SEEK);x+=bw;}
  x+=6;trPX=x;{int w=SW>=780?108:86;frame(x,y+7,w,29,DARK,LIGHT);x+=w+8;}drawPos();
  {int w=SW>=780?48:42;trLab(x,"BPM");spin(C_TEMPO,x,y+17,w,num(bpmGet()));x+=w+4;trLab(x,TX("Length","Länge"));spin(C_LEN,x,y+17,w,num(npos()));x+=w+4;
   trLab(x,TX("Octave","Oktave"));spin(C_OCT,x,y+17,w-4,num(oct));x+=w;trLab(x,TX("Step","Schritt"));spin(C_STEP,x,y+17,w-4,num(step));x+=w+4;}
  {int w=SW-x-NT*9-12;char b[30];trLab(x,"Instrument");mcpy(b,hex2(curIns),2);b[2]=' ';mcpy(b+3,insName(curIns),slen(insName(curIns))+1);
   spin(C_INS,x,y+17,w,"");txw(UI,x+5,y+20,w-21,b,LCD);x+=w+6;}
  trVX=x;for(i=0;i<NT;i++)frame(x+i*9,y+6,8,31,DARK,LIGHT);vu(1);
  to(o);}
static void vu(int all){int t,o=cwin;to(MAIN);for(t=0;t<NT;t++){int h=vuPeak[t]*29/64;if(h>29)h=29;if(h==vuO[t]&&!all)continue;vuO[t]=h;rect(trVX+t*9+1,CB+7,6,29-h,FLD);rect(trVX+t*9+1,CB+36-h,6,h,mute>>t&1?DIM:TC+1);}to(o);}

/* ---------- Werteleiste ---------- */
static void volBar1(int r); static void volBar(int r){int o=cwin;to(VIEW);volBar1(r);to(o);}
static void volBar1(int r){
  Cell*c;const Lane*l=&lanes[lane];int x=LX+(r-rX)*LW,v=0,k,y=VY,H=VH,w=LW-1;
  if(r<rX||r>=rX+EV)return;
  if(r>=pLen()){rect(x,y,LW,H,PANEL);return;}
  c=lCell(r);rect(x,y,w,H,r&4?BG:BG2);rect(x+w,y,1,H,r%4==3?GRID:BG);
  k=laneGet(c,&v);
  if(k==2)rect(x+w/2-1,y+H-4,3,3,DIM);
  else if(k){int cl=TC+(song.part[sel].trk&3);
    if(l->lo<0){int m=y+H/2,h=v<0?-v*(H/2-1)/-l->lo:v*(H/2-1)/l->hi;if(v<0)rect(x,m,w,h+1,ACC);else rect(x,m-h,w,h+1,cl);}
    else{int h=(v-l->lo+1)*(H-1)/(l->hi-l->lo+1);if(h<1)h=1;rect(x,y+H-h,w,h,DARK);rect(x+1,y+H-h+1,w-2,h-1,cl);}
  }
}
/* lange Parts: Ausschnitt von 64 Zeilen, Balken rechts in der Leiste */
static void rXfix(void){int m=pLen()-EV;if(m<0)m=0;rX=clampi(rX,0,m)&~3;}
#define RSX (VW-168)
#define RSWW 160
static void drawRScr(void){int L=pLen(),w,x;zcmd(C_RSCR);if(L<=EV)return;w=RSWW*EV/L;x=(RSWW-w)*rX/(L-EV);rect(RSX,SY+5,RSWW,12,BG2);bevel(RSX+x,SY+5,w,12,LIGHT,0);}
static void drawLaneStrip(void){int x=4,y=SY+2;rect(0,SY,VW,LSH,PANEL);rect(0,SY,VW,1,DARK);rect(0,SY+1,VW,1,LIGHT);rect(0,SY+LSH-1,VW,1,DARK);
  drop(C_LANEPOP,0,x,y+1,148,lanes[lane].l,1);x+=156;
  if(sel>=0)tx(SMALL,x,y+6,view==2&&!tool?TX("Mouse: double-click sets a note, a frame selects, Alt + drag copies.  A: pencil","Maus: Doppelklick setzt eine Note, Rahmen wählt aus, Alt + Ziehen kopiert.  A: Stift"):view==2&&drumSel()?TX("Pencil: click sets or clears, drag paints, Shift selects.  A: mouse","Stift: Klick setzt oder löscht, Ziehen malt, Shift wählt aus.  A: Maus"):view==2?TX("Pencil: click sets, right end changes length, right-click deletes.  A: mouse","Stift: Klick setzt, rechtes Ende ändert Länge, Rechtsklick löscht.  A: Maus"):TX("Drag paints, right-click clears.  Double-click a part to open its notes","Ziehen malt, Rechtsklick löscht.  Doppelklick auf den Part öffnet die Noten"),DIM);
  rect(RSX-6,SY+2,VW-RSX+6,LSH-3,PANEL);drawRScr();}
static void drawVals(void){int r,o=cwin;to(VIEW);rXfix();drawLaneStrip();rect(0,VY,LX,VH,PANEL);rect(LX+EV*LW,VY,VW-LX-EV*LW,VH,PANEL);if(sel<0)rect(LX,VY,EV*LW,VH,PANEL);else for(r=rX;r<rX+EV;r++)volBar(r);to(o);}
static void laneInfo(int r){Cell*c=lCell(r);int v=0,k=laneGet(c,&v);char b[60],*p=b;p=add(p,TX("Row ","Zeile "));p=add(p,num(r));p=add(p,"   ");p=add(p,lanes[lane].l);
  if(k==1){p=add(p," ");if(lane==1){char t[4];note3(v,t);p=add(p,t);}else p=add(p,num(lane?v:vNum(v)));}status(b);}

/* ---------- Spuransicht ---------- */
static int arVis(void){return (VW-TX0)/zoom;}
static int rowX(int r){return TX0+(r-arX)*zoom;}
static int snap(int a){return a/raster*raster;}
static void arBar(void){int tot=lastRow()+64,v=arVis(),w,x,W=VW-TX0-2;if(tot<v)tot=v;w=W*v/tot;if(w<16)w=16;x=tot>v?(W-w)*arX/(tot-v):0;if(x>W-w)x=W-w;
  rect(0,ASY,VW,13,PANEL);rect(TX0,ASY+1,W+1,11,BG2);bevel(TX0+x,ASY+1,w,11,LIGHT,0);}
static void drawPart(int i){
  Part*p=&song.part[i];int x0=rowX(p->st),x1=rowX(p->st+p->len),y=AY+p->trk*LH+1,h=(dV(p->trk)==2?2*LH:LH)-2,s=isSel(i),c=s?ACC:p->st>=song.rows?BG2:TC+(p->trk&3),xa=x0,r,lo=99,hi=0;
  if(x1<=TX0||x0>=VW)return; if(x0<TX0)x0=TX0;if(x1>VW)x1=VW;if(x1-x0<3)x1=x0+3;
  rect(x0+1,y+1,x1-x0-2,h-2,c);frame(x0,y,x1-x0,h,DARK,DARK);rect(x0+1,y+1,x1-x0-2,1,LIGHT);
  if(song.drum[p->trk]){int top=y+(h>=24?13:2),H=h-(h>=24?15:4),v;int m=3,j;for(j=0;j<KIT;j++)if(song.kit[j].ins&&j>m)m=j;for(v=0;v<2;v++)for(r=0;r<p->len;r++){Cell*q=dCell(p,v,r);int x=xa+r*zoom+1,w=zoom*2>2?zoom*2:2,k;if(!q)break;if(isHit(q)&&(k=padOf(q))>=0&&x>=x0+1&&x+w<x1)rect(x,top+k*(H-2)/m,w,2,DARK);}}
  else if(h>=24){const Cell*q=&cells[p->tp][p->off];int top=y+13,H=h-16;                         /* Vorschau der Noten */
    for(r=0;r<p->len;r++)if(q[r].note&&q[r].note!=NOTEOFF){if(q[r].note<lo)lo=q[r].note;if(q[r].note>hi)hi=q[r].note;}
    for(r=0;hi&&r<p->len;r++)if(q[r].note&&q[r].note!=NOTEOFF){int x=xa+r*zoom+1,w=zoom*2>2?zoom*2:2,yy=hi>lo?top+(hi-q[r].note)*(H-2)/(hi-lo):top+H/2;if(x>=x0+1&&x+w<x1)rect(x,yy,w,2,DARK);}}
  if(p->ins&&x1-x0>14)rect(x1-7,y+3,4,4,DARK);
  if(p->grp&&x1-x0>22&&linked(i)){rect(x1-17,y+3,7,2,DARK);rect(x1-17,y+6,7,2,DARK);}                    /* = verknuepfte Kopie, wie in Cubase */
  if(p->name[0]&&x1-x0>10)txw(SMALL,x0+4,y+(h>=20?2:(h-9)/2),x1-x0-(p->grp&&x1-x0>40?22:p->ins?13:7),p->name,DARK);
}
static void drawLane(int t_){
  int t=mst(t_),y=AY+t*LH,r,i,st=raster,x,o=cwin;while(st*zoom<4)st*=2;to(VIEW);phOff();
  for(i=0;i<(dV(t)==2?2:1);i++,y+=LH){rect(TX0,y,VW-TX0,LH-1,(t+i)&1?BG2:BG);rect(TX0,y+LH-1,VW-TX0,1,GRID);
    for(r=(arX+st-1)/st*st;(x=rowX(r))<VW;r+=st){if(r>song.rows)break;rect(x,y,1,LH-1,r%ROWS?r&15?GRID:PANEL:DIM);}
    x=rowX(song.rows);if(x<VW){if(x<TX0)x=TX0;rect(x,y,VW-x,LH-1,PANEL);rect(x,y,2,LH,DARK);}}
  y=AY+t*LH;
  for(i=pfrom[t];i<pfrom[t+1];i++)drawPart(pidx[i]);
  x=rowX(curAbs);if(x>=TX0&&x<VW&&t==trk)rect(x,y,1,LH-1,ACC);
  to(o);
}
/* Loop-Leiste: nur zum Setzen des Bereichs, die Wiedergabe bleibt unberuehrt */
static int lpX(int a){return view==2?NX+(a-(sel>=0?song.part[sel].st:0)-rX)*RW:rowX(a);}
static void loopBar(void){int o=cwin,x0=view==2?NX:TX0,x1=view==2?NX+EV*RW:VW,a,b;if(!view)return;to(VIEW);rect(0,CY,VW,LPH-1,PANEL);rect(0,CY+LPH-1,VW,1,DARK);tx(SMALL,6,CY,"Loop",lpOn?TXT:DIM);rect(x0,CY,x1-x0,LPH-1,FLD);
  if(lpB>lpA){a=lpX(lpA);b=lpX(lpB);if(a<x0)a=x0-3;if(b>x1)b=x1+3;if(b>a){int l=a<x0?x0:a,r=b>x1?x1:b;if(r>l){rect(l,CY+1,r-l,LPH-3,lpOn?ACC:DIM);if(a>=x0)rect(a,CY+1,2,LPH-3,LCD);if(b<=x1)rect(b-2,CY+1,2,LPH-3,LCD);}}}
  to(o);}
static void arHead(void){int p,o=cwin;to(VIEW);phOff();loopBar();rect(0,CY+LPH,VW,16,PANEL);rect(0,CY+LPH+16,VW,1,DARK);tx(SMALL,6,CY+LPH+4,TX("Track","Spur"),TXT);bevel(40,CY+LPH+1,17,14,PANEL,0);txc(BOLD,41,CY+LPH+2,15,"+",TXT);zone(C_ADDTRK,0,40,CY+LPH+1,17,14,0);{int i;for(i=0;i<3;i++){rect(TX0-8+i*3,CY+LPH+3,1,11,DARK);rect(TX0-7+i*3,CY+LPH+3,1,11,LIGHT);}}                 /* Anfasser fuer die Spaltenbreite */
  for(p=(arX+ROWS-1)/ROWS;;p++){int x=rowX(p*ROWS),on=p==pos;if(x>VW-4)break;if(p*ROWS>song.rows)break;rect(x,CY+LPH+4,1,12,DARK);if(zoom==1&&VW<780&&p&1&&!on)continue;if(x+24<VW)tx(on?BOLD:SMALL,x+4,CY+LPH+(on?2:4),num(p),TXT);
    if(on){int w=ROWS*zoom-1;if(x+w>VW)w=VW-x;rect(x+1,CY+LPH+14,w,2,ACC);}}
  to(o);}
static int ttT=-1,ttI,ttO;                      /* "Sample" als Art gewaehlt: Spur, Instrument dafuer, voriges Instrument */
static const char*const drT[3]={"","Drums","Drums"};
/* Was liegt auf der Spur? Instrumente sammeln (hoechstens m), Anzahl zurueck. Festes Instrument der Spur geht vor. */
static int trkIns(int t,u8*l,int m){int i,r,k,n=0;
  if(song.drum[t]){for(i=0;i<KIT&&n<m;i++){int x=song.kit[i].ins;if(!x)continue;for(k=0;k<n&&l[k]!=x;)k++;if(k==n)l[n++]=x;}return n;}
  if(song.tins[t]){l[0]=song.tins[t];return 1;}
  for(i=pfrom[t];i<pfrom[t+1]&&n<m;i++){Part*p=&song.part[pidx[i]];const Cell*c=&cells[p->tp][p->off];
    for(r=0;r<(p->ins?1:p->len)&&n<m;r++){int x=p->ins?p->ins:c[r].note&&c[r].note!=NOTEOFF?bI(c[r].ins):0;if(!x||x>=NINS)continue;for(k=0;k<n&&l[k]!=x;)k++;if(k==n)l[n++]=x;}}
  return n;}
static int isSid(int i){return sid[i].on&&ins[i].len;}
/* Symbol im Editor-Knopf: 0 Welle, 1 Tastatur, 2 Trommel */
static const u16 edG[3][10]={{0x0100,0x0100,0x0910,0x0950,0x1ff5,0x0d50,0x0950,0x0910,0x0100,0x0100},
 {0x1fff,0x1339+0x80,0x13b9,0x13b9,0x13b9,0x13b9,0x1111,0x1111,0x1111,0x1fff},{0x07fc,0x0802,0x1001,0x0802,0x17fd,0x1001,0x1001,0x1001,0x0802,0x07fc}};
static void edIcon(int k,int x,int y,int c){int r,b,e;for(r=0;r<10;r++)for(b=0;b<13;b=e+1){for(e=b;e<13&&edG[k][r]>>(12-e)&1;)e++;if(e>b)rect(x+b,y+r,e-b,1,c);}}
static void laneHead(int t){int y,m,s,k,by,w=TX0-104,H,o=cwin,d;t=mst(t);d=dV(t);y=AY+t*LH;H=d==2?2*LH:LH;m=uMute>>t&1;s=uSolo>>t&1;k=song.tins[t];by=y+(H-1-17)/2;to(VIEW);
  rect(0,y,TX0-1,H-1,t==trk?LIGHT:PANEL);rect(0,y+H-1,TX0,1,DARK);rect(TX0-1,y,1,H,DARK);rect(0,y,5,H-1,TC+(t&3));
  txc(BOLD,6,by+3,12,num(t+1),TXT);if(d==2&&H>=50)txc(SMALL,6,by+19,12,num(t+2),DIM);drop(C_TINSPOP,t,20,by,w,d?drT[d]:k?insName(k):TX("Per note","je Note"),d||k!=0);
  {u8 l;int n=trkIns(t,&l,1);bevel(20+w+2,by,18,17,PANEL,0);edIcon(d?2:n&&isSid(l),20+w+5,by+4,n?TXT:DIM);zone(C_EDINS,t,20+w+2,by,18,17,0);w+=19;}
  bevel(20+w+2,by,18,17,m?TC+3:PANEL,m);txc(BOLD,20+w+3,by+3,16,"M",m?DARK:TXT);zone(C_MUTE,t,20+w+2,by,18,17,0);
  bevel(20+w+21,by,18,17,s?TC+2:PANEL,s);txc(BOLD,20+w+22,by+3,16,"S",s?DARK:TXT);zone(C_SOLO,t,20+w+21,by,18,17,0);
  d=song.dly[t].on;bevel(20+w+40,by,18,17,d?TC+1:PANEL,d);txc(BOLD,20+w+41,by+3,16,"D",d?DARK:TXT);zone(C_DLY,t,20+w+40,by,18,17,0);to(o);}
static void heads(void){int t;if(view==1)for(t=0;t<NT;t++)laneHead(t);mxNames();}
static void drawArr(void){int t,y;arHead();for(t=0;t<NT;t++){if(slave(t))continue;laneHead(t);drawLane(t);}y=AY+NT*LH;rect(0,y,VW,ASY-y,PANEL);arBar();drawVals();}
static void arShow(int a){int v=arVis();if(a<arX||a>=arX+v-8){arX=a-v/4;if(arX<0)arX=0;arX&=~15;}}
static int ghOn,ghS,ghL,ghT;
static int ghM;                                           /* 1 = alle gewaehlten Parts zeigen, versetzt wie der gezogene */
static void ghOne(int st,int len,int t){int x0=rowX(st),x1=rowX(st+len),y=AY+t*LH;if(x0<TX0)x0=TX0;if(x1>VW)x1=VW;if(x1-x0<5)return;{int H=dV(t)==2?2*LH:LH;xorr(x0,y,x1-x0,2);xorr(x0,y+H-3,x1-x0,2);xorr(x0,y+2,2,H-5);xorr(x1-2,y+2,2,H-5);}}
static void ghXor(void){int i;if(!ghM||sel<0){ghOne(ghS,ghL,ghT);return;}for(i=0;i<song.np;i++)if(isSel(i)&&song.part[i].trk<NT)ghOne(song.part[i].st+ghS-song.part[sel].st,song.part[i].len,mst(clampi(song.part[i].trk+ghT-song.part[sel].trk,0,NT-1)));}
static void ghost(int on,int st,int len,int t){if(on==ghOn&&(!on||(st==ghS&&len==ghL&&t==ghT)))return;to(VIEW);if(ghOn)ghXor();ghOn=on;ghS=st;ghL=len;ghT=t;if(on)ghXor();}
static void apply(int t,int u){grow(0);partsChanged();if(playing==1)plHi=song.rows;Enable();dirty=1;
  if(view!=1||t<0){drawView();drawTrans();}else{drawLane(t);if(u!=t)drawLane(u);heads();arHead();arBar();drawVals();}drawInfo();drawPos();}

static u32 chMask(int c);
/* ---------- Noten-Editor ---------- */
static int rollY(int n){return NTY+(RN-1-(n-rollLo))*RH;}
static void rollCur(void){int o=cwin;if(view!=2)return;to(VIEW);rect(NX,NTY-4,EV*RW,3,PANEL);if(rr>=rX&&rr<rX+EV)rect(NX+(rr-rX)*RW,NTY-4,RW,3,ACC);to(o);}
static void rollFix(void){rollLo=clampi(rollLo,1,NOTEMAX-RN+1);}
/* Linien im Raster, Viertel kraeftiger, Takte doppelt */
static void rollGrid(int ve){int r,st=raster<16?raster:16;for(r=(rX/st+1)*st;r<ve;r+=st)rect(NX+(r-rX)*RW-(r&15?1:2),NTY,r&15?1:2,RN*RH,r&3?GRID:r&15?PANEL:DIM);}
static void drumAll(void){int i,r,v,L=pLen(),W,o=cwin,cl,ve,d,k;Part*p=&song.part[sel];if(sel<0||view!=2)return;to(VIEW);phOff();rXfix();ve=L<rX+EV?L:rX+EV;W=(ve-rX)*RW;cl=TC+(p->trk&3);d=dV(p->trk);
  for(i=0;i<KIT;i++){int y=NTY+i*RH,on=i==selPad,in=song.kit[i].ins;rect(NX,y,W,RH,i&1?BG2:BG);rect(NX,y+RH-1,W,1,GRID);bevel(0,y,NX-4,RH,on?LIGHT:PANEL,0);
    txw(UI,5,y+(RH-11)/2,NX-28,in?insName(in):TX("Choose sample","Sample wählen"),in?TXT:DIM);tri(NX-18,y+RH/2-2,4,1,TXT);}
  rect(NX-4,NTY,4,RN*RH,PANEL);rect(0,NTY+RN*RH,VW,SY-NTY-RN*RH,PANEL);
  rollGrid(ve);
  rect(NX+W,NTY,VW-NX-W,RN*RH,PANEL);
  for(v=0;v<2;v++)for(r=rX;r<ve;r++){Cell*c=dCell(p,v,r);int x=NX+(r-rX)*RW,y;if(!c)break;if(!isHit(c))continue;k=padOf(c);if(k<0){tri(x+1,NTY+RN*RH-5,4,1,ACC);continue;}
    y=NTY+k*RH+2;if(v&&d==1&&isHit(dCell(p,0,r))){frame(x,y,RW-1,RH-5,DIM,DIM);continue;}          /* klingt nur mit zwei Spuren */
    frame(x,y,RW-1,RH-5,DARK,DARK);if(tool&&sFor==sel&&sM[r]>>v&1){frame(x,y,RW-1,RH-5,ACC,ACC);rect(x+1,y+1,RW-3,RH-7,FLD);}else{rect(x+1,y+1,RW-3,RH-7,(tool?k==selPad:sFor==sel&&sM[r]>>v&1)?ACC:cl);rect(x+1,y+1,RW-3,1,LIGHT);}if(RW>=9&&c->ins<NINS&&vB[c->ins])rect(x+RW/2-2,y+(RH-5)/2-1,3,3,tool&&sM[r]>>v&1&&sFor==sel?ACC:DARK);}
  rollCur();to(o);}
static void rollAll(void){
  static const u8 bk[12]={0,1,0,1,0,0,1,0,1,0,1,0}; int i,r,n,L=pLen(),W,o=cwin,cl,ve;char t[4];
  if(sel<0||view!=2)return;if(drumSel()){drumAll();return;}rXfix();ve=L<rX+EV?L:rX+EV;W=(ve-rX)*RW;to(VIEW);phOff();cl=TC+(song.part[sel].trk&3);
  for(i=0;i<RN;i++){n=rollLo+i;r=rollY(n);rect(NX,r,W,RH,bk[(n-1)%12]?BG2:BG);
    rect(0,r,NX-4,RH,keyW);if(bk[(n-1)%12])rect(0,r,36,RH,keyB);else if((n-1)%12==0||(n-1)%12==5)rect(0,r+RH-1,NX-4,1,DIM);
    if((n-1)%12==0){rect(NX,r+RH-1,W,1,GRID);note3(n,t);t[1]=t[2];t[2]=0;tx(SMALL,NX-20,r,t,keyW==LIGHT?BTX:DARK);}}
  rect(NX-4,NTY,4,RN*RH,PANEL);rect(0,NTY+RN*RH,VW,SY-NTY-RN*RH,PANEL);
  rollGrid(ve);
  rect(NX+W,NTY,VW-NX-W,RN*RH,PANEL);
  for(r=0;r<L;r++){Cell*c=pCell(r);int x,e,w,y,s=r==rollSel||(sFor==sel&&sM[r]&1),vor=r<rX;
    if(!c->note||c->note==NOTEOFF||r>=ve)continue;
    n=trNote(c->note);e=noteEnd(r);if(e<=rX)continue;x=NX+(vor?0:r-rX)*RW;w=((e>ve?ve:e)-(vor?rX:r))*RW-1;
    if(n<rollLo||n>=rollLo+RN){tri(x+1,n<rollLo?NTY+RN*RH-5:NTY+1,4,n<rollLo,ACC);continue;}
    y=rollY(n);frame(x,y,w,RH,DARK,DARK);rect(x+1,y+1,w-2,RH-2,s?ACC:cl);
    if(!s){rect(x+1,y+1,w-2,1,LIGHT);if(!vor)rect(x+1,y+1,w>8?4:w-2,RH-2,DARK);}
    if(w>=14&&e<=ve)rect(x+w-4,y+2,1,RH-4,DARK);if(w>=10&&c->ins<NINS&&vB[c->ins])rect(x+w/2-1,y+RH/2-1,3,3,DARK);
    if(c->ins<NINS&&vB[c->ins]&&rec[vT[c->ins]].c){u32 k=chMask(rec[vT[c->ins]].c)>>1;int i;for(i=1;k;i++,k>>=1)if(k&1&&n+i<rollLo+RN&&n+i<=NOTEMAX)rect(x,rollY(n+i)+RH/2-1,w,3,s?ACC:cl),rect(x,rollY(n+i)+RH/2+2,w,1,DARK);}}                  /* Toene des Akkords */
  {int H=RN*RH,h,yy,m=NOTEMAX;h=H*RN/m;if(h<12)h=12;yy=m>RN?(H-h)*(m-RN+1-rollLo)/(m-RN):0;rect(VW-14,NTY,13,H,BG2);bevel(VW-14,NTY+yy,13,h,LIGHT,0);}
  rollCur();to(o);
}
static void rollCenter(void){int r,lo=99,hi=0;Cell*c;if(sel<0)return;c=pCell(0);for(r=0;r<pLen();r++,c++)if(c->note&&c->note!=NOTEOFF){int n=trNote(c->note);if(n<lo)lo=n;if(n>hi)hi=n;}
  rollSel=-1;if(hi)rollLo=(lo+hi)/2-RN/2;rollFix();}
static void drawRoll(void){int r;rXfix();rect(0,CY+LPH,VW,NTY-CY-LPH,PANEL);loopBar();tx(SMALL,6,CY+LPH+2,TX("Track","Spur"),TXT);tx(BOLD,28,CY+LPH,num(song.part[sel].trk+1),TXT);
  {int st=4;while(st*RW<22)st*=2;for(r=(rX+st-1)/st*st;r<pLen()&&r<rX+EV;r+=st)tx(SMALL,NX+(r-rX)*RW+1,CY+LPH,num(r),r&15?DIM:TXT);}rollFix();rollAll();drawVals();}

/* ---------- Pattern ---------- */
static const u8 fo[7]={0,4,5,7,9,10,11};
static void prow(int r,int y){
  int t,k,L=winLen(),abs=pos*ROWS+r,cur=r==row,bg=cur?ACC:r&15?(r&3?BG:BG2):GRID,fw=TWP/6;Cell cc,*c=&cc;static char ln[5][330];char*b=ln[0],*o=ln[1],n[4];int hv[5];
  if(r<0||r>=L){rect(0,y,VW,13,PANEL);return;}
  rect(0,y,VW,13,bg);if(bkOn&&bkP==pos&&!cur){int a=bkR<bkR2?bkR:bkR2,b=bkR<bkR2?bkR2:bkR,c=bkT<bkT2?bkT:bkT2,d=bkT<bkT2?bkT2:bkT;if(r>=a&&r<=b)rect(30+c*TWP,y,(d-c+1)*TWP-1,13,PANEL);}tx(FIX,8,y,dec(r,2),cur?DARK:r&3?DIM:BTX);
  /* ein Text je Farbe ueber alle Spuren: 0 Striche, 1 Noten, 2 stumme Spuren, 3 Effekte */
  for(k=0;k<4;k++){mset(ln[k],' ',fw*NT);hv[k]=0;}
  for(t=0;t<NT;t++){int x=t*fw,off=mute>>t&1;cellAt(abs,t,c);
    if(!cur)rect(29+t*TWP,y,1,13,DIM);
    mcpy(b+x,"--- -- - ---",12);o=ln[off&&!cur?2:1];hv[off&&!cur?2:1]|=c->note||c->vol;
    if(c->note){mset(b+x,' ',3);note3(c->note,n);mcpy(o+x,n,3);}
    if(c->vol){b[x+7]=' ';o[x+7]=hexd[c->vol-1];}
    if(c->ins){b[x+4]=b[x+5]=' ';txn(FIX,34+t*TWP+24,y,hex2(c->ins),2,cur?DARK:DIM);}
    if(c->fx||c->par){b[x+9]=b[x+10]=b[x+11]=' ';o=ln[off&&!cur?2:3];o[x+9]=hexd[c->fx];o[x+10]=hexd[c->par>>4];o[x+11]=hexd[c->par&15];hv[off&&!cur?2:3]=1;}}
  txn(FIX,34,y,b,fw*NT,cur?DARK:GRID);
  if(hv[1])txn(FIX,34,y,ln[1],fw*NT,cur?DARK:BTX);if(hv[2])txn(FIX,34,y,ln[2],fw*NT,DIM);if(hv[3])txn(FIX,34,y,ln[3],fw*NT,cur?DARK:DIM);
  if(cur){char f[4];int w=fld?1:3,x=34+trk*TWP+fo[fld]*6;cellAt(abs,trk,c);f[0]=f[1]=f[2]='-';if(!fld&&c->note)note3(c->note,f);
      if(fld==1||fld==2){if(c->ins)f[0]=hexd[fld==1?c->ins>>4:c->ins&15];}else if(fld==3){if(c->vol)f[0]=hexd[c->vol-1];}else if(fld&&(c->fx||c->par))f[0]=hexd[fld==4?c->fx:fld==5?c->par>>4:c->par&15];
      rect(x-1,y,w*6+1,13,DARK);txn(FIX,x,y,f,w,ACC);}
}
/* Chipsatz: fertige Zeilen liegen im Fast-RAM und werden nur noch kopiert */
#define PLH 13
static u8*pc_; static u8 pv[ROWS]; static u32 pcsz;
#define PCSZ pcsz
static void patBuf(void){if(pc_)FreeMem(pc_,PCSZ);pc_=0;if(!nat)return;pcsz=(u32)sbpr*PLH*4*(ROWS+1);pc_=(u8*)AllocMem(pcsz,ANY);}
static u8*pcRow(int r,int slot){u8*b=pc_+(u32)slot*sbpr*PLH*4;int i;if(slot<ROWS&&pv[slot])return b;for(i=0;i<4;i++)tpl[i]=b+(u32)i*sbpr*PLH;tmem=1;{int s=row;if(slot<ROWS)row=-1;prow(r,0);row=s;}tmem=0;for(i=0;i<4;i++)tpl[i]=spl[i];if(slot<ROWS)pv[slot]=1;return b;}
static void pcPut(const u8*b,int y){int p,r,i;for(p=0;p<4;p++){u32*d=(u32*)(spl[p]+(u32)y*sbpr);const u32*q=(const u32*)(b+(u32)p*sbpr*PLH);for(r=PLH*(sbpr>>5)+0;r;r--){*d++=*q++;*d++=*q++;*d++=*q++;*d++=*q++;*d++=*q++;*d++=*q++;*d++=*q++;*d++=*q++;}for(i=(PLH*(sbpr&31))>>2;i;i--)*d++=*q++;}}
static int patNat(void){int i,X=0,Y=PTY,L=winLen();if(!pc_||!direct(&X,&Y,VW,PRN*PLH))return 0;
  for(i=0;i<PRN;i++){int r=row-CR+i;if(r>=0&&r<L)pcRow(r,i==CR?ROWS:r);}
  lockL();for(i=0;i<PRN;i++){int r=row-CR+i;if(r>=0&&r<L)pcPut(pc_+(u32)(i==CR?ROWS:r)*sbpr*PLH*4,PTY+i*PLH);}unlockL();
  for(i=0;i<PRN;i++){int r=row-CR+i;if(r<0||r>=L)rect(0,PTY+i*PLH,VW,PLH,PANEL);}
  return 1;}
static int prLast=-1;
static void patHead(void){int t,o=cwin;to(VIEW);rect(0,CY,VW,19,PANEL);rect(0,CY+19,VW,1,DARK);
  for(t=0;t<NT;t++){int x=29+t*TWP,m=uMute>>t&1,s=uSolo>>t&1,k;const char*q;bevel(x,CY,TWP,19,t==trk?LIGHT:PANEL,0);rect(x+1,CY+1,4,17,TC+(t&3));findCell(pos*ROWS+row,t,&k);
    q=k>=0&&song.part[k].name[0]?song.part[k].name:dV(mst(t))?"Drums":song.tins[t]?insName(song.tins[t]):"";
    tx(BOLD,x+8,CY+4,num(t+1),TXT);txw(SMALL,x+18,CY+5,TWP-52,q,TXT);
    bevel(x+TWP-33,CY+2,15,15,m?TC+3:PANEL,m);txc(SMALL,x+TWP-32,CY+4,13,"M",m?DARK:TXT);zone(C_MUTE,t,x+TWP-33,CY+2,15,15,0);
    bevel(x+TWP-17,CY+2,15,15,s?TC+2:PANEL,s);txc(SMALL,x+TWP-16,CY+4,13,"S",s?DARK:TXT);zone(C_SOLO,t,x+TWP-17,CY+2,15,15,0);}
  to(o);}
static void showPattern(void){int i,o=cwin,d=row-prLast;to(VIEW);
  if(patNat());else if(prLast>=0&&d&&d<PRN/2&&d>-PRN/2){int b=PTY+PRN*13-1;
    prow(prLast,PTY+CR*13);                                                                  /* alte Mitte wieder normal (row zeigt schon auf die neue) */
    ScrollRaster(rp,0,d*13,ox,PTY+oy,ox+VW-1,b+oy);
    if(d>0)for(i=PRN-d;i<PRN;i++)prow(row-CR+i,PTY+i*13);else for(i=0;i<-d;i++)prow(row-CR+i,PTY+i*13);
    prow(row,PTY+CR*13);}
  else for(i=0;i<PRN;i++)prow(row-CR+i,PTY+i*13);
  prLast=row;to(o);}
static void showAll(void){prLast=-1;mset(pv,0,sizeof pv);showPattern();}
static void drawPat(void){patHead();showAll();rect(0,PTY+PRN*13,VW,MB-PTY-PRN*13,PANEL);}
static void viewZones(void){int i,k=0;for(i=0;i<nz;i++){int c=zn[i].cmd;if((zn[i].win==MAIN||zn[i].win==VIEW)&&(c==C_MUTE||c==C_SOLO||c==C_DLY||c==C_TINSPOP||c==C_EDINS||c==C_LANEPOP||c==C_ADDTRK||(c>=C_MIX&&c<=C_LED&&zn[i].y>=CY)))continue;zn[k++]=zn[i];}nz=k;}
static void inDraw(void);
static void drawView(void){int o=cwin;if(!wn[MAIN].w)return;phOff();if(view==2&&sel<0)view=1;layout();viewZones();inDraw();to(VIEW);prLast=-1;mset(pv,0,sizeof pv);if(!view)drawPat();else if(view==1)drawArr();else drawRoll();mxDraw();to(o);}
static void drawMain(void){to(MAIN);drawMenuBar(-1);drawTools();drawInfo();drawView();drawTrans();vu(1);}
