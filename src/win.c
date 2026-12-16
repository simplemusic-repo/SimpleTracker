/* ---------- Listen ---------- */
typedef struct List {int win,x,y,w,rows,n,top,sel;void (*row)(struct List*,int,int);void (*pick)(int dbl);} List;
#define LR 13
static void lsBar(List*l){int H=l->rows*LR,h,y,x=l->x+l->w-13,o=cwin;to(l->win);h=l->n>l->rows?H*l->rows/l->n:H;if(h<14)h=14;y=l->n>l->rows?(H-h)*l->top/(l->n-l->rows):0;rect(x,l->y,13,H,BG2);bevel(x,l->y+y,13,h,LIGHT,0);to(o);}
static void lsRow(List*l,int i){int y=l->y+(i-l->top)*LR,o=cwin;if(i<l->top||i>=l->top+l->rows)return;to(l->win);rect(l->x,y,l->w-14,LR,i==l->sel&&i<l->n?ACC:(i&1?BG2:BG));if(i<l->n)l->row(l,i,y+1);to(o);}
static void lsDraw(List*l){int i,o=cwin;if(!wn[l->win].w)return;to(l->win);frame(l->x-1,l->y-1,l->w+2,l->rows*LR+2,DARK,LIGHT);rect(l->x+l->w-14,l->y,1,l->rows*LR,DARK);for(i=0;i<l->rows;i++)lsRow(l,l->top+i);lsBar(l);to(o);}
static void lsTop(List*l,int t){int d,i,o=cwin;t=clampi(t,0,l->n>l->rows?l->n-l->rows:0);d=t-l->top;if(!d)return;l->top=t;to(l->win);
  if(d<l->rows&&d>-l->rows){ScrollRaster(rp,0,d*LR,l->x+ox,l->y+oy,l->x+ox+l->w-15,l->y+oy+l->rows*LR-1);
    if(d>0)for(i=l->rows-d;i<l->rows;i++)lsRow(l,t+i);else for(i=0;i<-d;i++)lsRow(l,t+i);lsBar(l);}
  else lsDraw(l);to(o);}
static void lsSel(List*l,int s){int o=l->sel;if(!l->n)return;s=clampi(s,0,l->n-1);l->sel=s;if(o!=s)lsRow(l,o);if(s<l->top)lsTop(l,s);else if(s>=l->top+l->rows)lsTop(l,s-l->rows+1);lsRow(l,s);}

/* ---------- Dateien ---------- */
typedef struct {u8 dir;char n[31];} Ent;
#define MAXENT 800
typedef struct {Ent*e;u16*x;int n;char path[170];int songs;} Dir;
static Dir dr[2]; static u8 fibBuf[268]; static u8*fib;          /* 0 Samples, 1 Songs */
static int ci(int c){return c>='a'&&c<='z'?c-32:c;}
static int ecmp(const Ent*a,const Ent*b){int i;if(a->dir!=b->dir)return a->dir?-1:1;for(i=0;;i++){int x=ci((u8)a->n[i]),y=ci((u8)b->n[i]);if(x!=y)return x-y;if(!x)return 0;}}
static int isInfo(const char*s){int n=slen(s);return n>5&&s[n-5]=='.'&&ci(s[n-4])=='I'&&ci(s[n-3])=='N'&&ci(s[n-2])=='F'&&ci(s[n-1])=='O';}
static int isMdat(const char*s){return ci(s[0])=='M'&&ci(s[1])=='D'&&ci(s[2])=='A'&&ci(s[3])=='T'&&s[4]=='.';}
static int isMod(const char*s){int n=slen(s);return (ci(s[0])=='M'&&ci(s[1])=='O'&&ci(s[2])=='D'&&s[3]=='.')||(n>4&&s[n-4]=='.'&&ci(s[n-3])=='M'&&ci(s[n-2])=='O'&&ci(s[n-1])=='D');}
static void join(char*o,const char*d,const char*n){int k=slen(d);mcpy(o,d,k);if(k&&o[k-1]!=':'&&o[k-1]!='/')o[k++]='/';mcpy(o+k,n,slen(n)+1);}
static int readDir(Dir*d){
  u32 l;int g,i,j;d->n=0;
  if(!d->path[0]){                                           /* oberste Ebene: Laufwerke und Zuweisungen */
    u8*p=(u8*)LockDosList(1|8|16);while((p=(u8*)NextDosEntry((u32)p,8|16))&&d->n<MAXENT){const u8*s=(const u8*)(g32(p+40)<<2);int k=s[0];Ent*e=&d->e[d->n];if(k>29)k=29;mcpy(e->n,s+1,k);e->n[k]=':';e->n[k+1]=0;e->dir=1;d->x[d->n]=d->n;d->n++;}UnLockDosList(1|8|16);}
  else{l=Lock((u32)d->path,-2);if(!l)return 0;
    if(Examine(l,(u32)fib))while(d->n<MAXENT&&ExNext(l,(u32)fib)){
      Ent*e=&d->e[d->n];e->dir=(s32)g32(fib+4)>0;mcpy(e->n,fib+8,30);e->n[30]=0;
      if(isInfo(e->n)||(d->songs&&!e->dir&&!isMdat(e->n)&&!isMod(e->n)))continue; d->x[d->n]=d->n;d->n++;}
    UnLock(l);}
  for(g=d->n/2;g>0;g/=2)for(i=g;i<d->n;i++){u16 k=d->x[i];for(j=i;j>=g&&ecmp(&d->e[k],&d->e[d->x[j-g]])<0;j-=g)d->x[j]=d->x[j-g];d->x[j]=k;}
  return 1;
}
static char fn[240];
static u8*loadFile(const char*f,u32*n){
  u32 l=Lock((u32)f,-2),h;u8*b;if(!l)return 0;if(!Examine(l,(u32)fib)){UnLock(l);return 0;}UnLock(l);
  *n=g32(fib+124);if(!*n||*n>0x200000)return 0;b=(u8*)AllocMem(*n,ANY);if(!b)return 0;
  h=Open((u32)f,1005);if(!h||Read(h,b,*n)!=(s32)*n){if(h)Close(h);FreeMem(b,*n);return 0;}Close(h);return b;}
/* Beim Durchhoeren bleibt das alte Sample des Instruments aufgehoben, bis uebernommen oder abgebrochen wird */
static Ins bakI; static Sid bakS; static int bakN; static u8 bakM[MSTEPS*4];
static void smpKeep(int ok){int i=bakN;if(!i)return;bakN=0;
  if(ok){if(bakI.data)FreeMem(bakI.data,bakI.len);bakI.data=0;return;}
  insQuiet(i);{s8*d=ins[i].data;u32 n=ins[i].len;Disable();ins[i]=bakI;sid[i]=bakS;mcpy(mrel[i],bakM,sizeof bakM);Enable();setMacro(i);if(d)FreeMem(d,n);}bakI.data=0;}
static int loadSample(const char*dir,const char*name,int i){
  u32 n;u8*b;Ins t;u32 st;s8*c;Ins*q=&ins[i];
  join(fn,dir,name);b=loadFile(fn,&n);if(!b){status(TX("Cannot load sample","Sample nicht ladbar"));return 0;}
  st=parseSample(b,n,&t);c=t.len>=2?(s8*)AllocMem(t.len,CHIP):0;
  if(!c){FreeMem(b,n);if(t.len<2)status(TX("Empty sample","Leeres Sample"));else noChip(t.len);return 0;}
  mcpy(c,b+st,t.len);FreeMem(b,n);
  if(bakN&&bakN!=i)smpKeep(1);
  if(!bakN){insQuiet(i);bakN=i;bakI=*q;bakS=sid[i];mcpy(bakM,mrel[i],sizeof bakM);q->data=0;q->len=0;}        /* Original beiseite legen */
  freeSample(i);vB[i]=vT[i]=0;
  q->len=t.len;q->ls=t.ls;q->ll=t.ll;q->data=c;if(!q->vol)q->vol=64;mset(q->name,0,22);mcpy(q->name,name,slen(name)>21?21:slen(name));
  setMacro(i);dirty=1;return 1;
}
static void songFile(char*o,const char*pre){char t[32];int i,k=slen(pre);mcpy(t,pre,k);for(i=0;song.name[i]&&i<24;i++){int c=song.name[i];t[k+i]=(c==':'||c=='/'||c==' ')?'_':c;}t[k+i]=0;join(o,dr[1].path,t);}
static int yes(const char*txt,const char*gad);
static int mayWrite(const char*pre,int ask){u32 h;songFile(fn,pre);if(!ask||!(h=Lock((u32)fn,-2)))return 1;UnLock(h);return yes(TX("A song with this name already exists.","Einen Song mit diesem Namen gibt es schon."),TX("Replace|Cancel","Ersetzen|Abbrechen"));}
static int saveTfmx(int ask){
  u32 n,h,i;u8*o;int ok=1;static const u32 zero=0;
  if(song.mode==2){status(TX("8 tracks can only be saved as MOD","8 Spuren gehen nur als MOD"));return 0;}
  if(!mayWrite("mdat.",ask))return 0;
  n=exportMdat(0);if(!n){status(TX("Too many different sections for TFMX","Zu viel Verschiedenes für TFMX"));return 0;}
  o=(u8*)AllocMem(n,ANY);if(!o){status(TX("Not enough memory","Zu wenig Speicher"));return 0;}
  status(TX("Saving...","Speichere..."));exportMdat(o);
  h=Open((u32)fn,1006);if(!h||Write(h,o,n)!=(s32)n)ok=0;if(h)Close(h);FreeMem(o,n);
  if(ok){songFile(fn,"smpl.");h=Open((u32)fn,1006);if(!h||Write(h,(P)&zero,4)!=4)ok=0;
    if(ok&&poolLen&&Write(h,pool,poolLen)!=(s32)poolLen)ok=0;for(i=0;ok&&i<NINS;i++)if(ins[i].len&&Write(h,ins[i].data,ins[i].len)!=(s32)ins[i].len)ok=0;if(h)Close(h);}
  status(ok?TX("Saved as TFMX (mdat and smpl)","Gespeichert als TFMX (mdat und smpl)"):TX("ERROR while saving!","FEHLER beim Speichern!"));if(ok){dirty=0;hasFile=1;saveFmt=0;}return ok;
}
static void modProg(int p,int n){char b[40],*q=b;q=add(q,TX("Rendering MOD, position ","Rechne MOD, Position "));q=add(q,num(p+1));q=add(q,TX(" of "," von "));q=add(q,num(n));status(b);}
static int saveMod(int ask){
  u32 h,n,cap,i;u8*o;int ok=1,anh=!poolLen;static const u32 zero=0;char m[60],*q_;
  if(song.mode==1){status(TX("7 tracks can only be saved as TFMX","7 Spuren gehen nur als TFMX"));return 0;}
  if(!mayWrite("mod.",ask))return 0;
  cap=1084+(u32)mn64(npos(),100)*ROWS*4*modNt();o=(u8*)AllocMem(cap,ANY);if(!o){status(TX("Not enough memory","Zu wenig Speicher"));return 0;}
  stopPlay();sim=1;n=exportMod(o,cap,modProg);sim=0;playerReset();
  if(!n){FreeMem(o,cap);status(TX("Too many patterns for MOD","Zu viele Patterns für MOD"));return 0;}
  status(TX("Saving MOD...","Speichere MOD..."));h=Open((u32)fn,1006);if(!h||Write(h,o,n)!=(s32)n)ok=0;FreeMem(o,cap);
  for(i=1;ok&&i<32;i++){MSmp*q=&msI[i];u32 k=0;if(!q->len)continue;if(!q->ll){if(Write(h,(P)&zero,2)!=2)ok=0;k=2;}if(q->len>k&&Write(h,(P)(q->d+k),q->len-k)!=(s32)(q->len-k))ok=0;n+=q->len;}
  if(lastIns()>31)anh=0;
  if(ok&&anh){Out w;u8 e[8];int li=lastIns();w.o=0;w.n=0;eChunk(&w,li);cap=w.n+1;o=(u8*)AllocMem(cap,ANY);
    if(o){w.o=o;w.n=0;eChunk(&w,li);if(w.n&1)eb(&w,"",1);p32(e,0x5354524b);p32(e+4,n);if(Write(h,o,w.n)!=(s32)w.n||Write(h,e,8)!=8)ok=0;FreeMem(o,cap);}else anh=0;}
  if(h)Close(h);
  if(!ok){status(TX("ERROR while saving!","FEHLER beim Speichern!"));return 0;}
  if(anh)dirty=0;hasFile=1;saveFmt=1;
  if(modLost||modFold){q_=add(m,TX("MOD saved, ","MOD gespeichert, "));q_=add(q_,num(modLost+modFold));add(q_,TX(" values adjusted"," Werte angepasst"));status(m);}else status(anh?TX("MOD saved","MOD gespeichert"):TX("MOD saved (notes and samples only)","MOD gespeichert (nur Noten und Samples)"));
  return 1;
}
static s8*od[NINS]; static u32 ol[NINS];
static void oldSmp(int put){int i;for(i=0;i<NINS;i++)if(!put){od[i]=ins[i].data;ol[i]=ins[i].len;}else{if(od[i])FreeMem(od[i],ol[i]);ins[i].data=0;}}
static int loadMod(void){
  u32 n,so=0,at,i,opl=poolLen;u8*b;int r,ok=1;s8*op=pool;
  status(TX("Loading MOD...","Lade MOD..."));b=loadFile(fn,&n);if(!b){status(TX("Cannot load MOD","MOD nicht ladbar"));return 0;}
  stopPlay();oldSmp(0);modLost=0;r=importMod(b,n,&so);if(!r){FreeMem(b,n);status(TX("Unknown MOD format","Unbekanntes MOD-Format"));return 0;}
  oldSmp(1);if(op)FreeMem(op,opl);pool=0;poolLen=0;at=so;
  for(i=0;i<NINS;i++){Ins*q=&ins[i];u32 l=q->len;if(i&&i<32&&l){if(at+l>n){l=at<n?(n-at)&~1:0;q->len=l;if(q->ls+q->ll>l)q->ls=q->ll=0;}
      if(l){q->data=(s8*)AllocMem(l,CHIP);if(q->data)mcpy(q->data,b+at,l);else ok=0;at+=l;}}
    if(!q->data)q->len=q->ls=q->ll=0;setMacro(i);}
  FreeMem(b,n);fresh();saveFmt=1;
  status(!ok?TX("Not enough chip RAM for all samples","Zu wenig Chip-RAM für alle Samples"):r==2?TX("MOD loaded, but shortened","MOD geladen, aber gekürzt"):modLost?TX("MOD loaded, some effects are missing","MOD geladen, einige Effekte fehlen"):TX("MOD loaded","MOD geladen"));
  return 1;
}
static void loadSong(const char*name){
  u32 n,h,i,opl=poolLen,sl=0;u8*b;int r,fremd=0,ok,L;s8*op=pool;char keep[240];
  smpKeep(1);edFree();join(fn,dr[1].path,name);L=slen(fn)+1;mcpy(keep,fn,L);hasFile=0;
  if(isMod(name)){if(!loadMod())return;}
  else{status(TX("Loading song...","Lade Song..."));b=loadFile(fn,&n);if(!b){status(TX("Cannot load song","Song nicht ladbar"));return;}
    {int k=slen(fn)-slen(name);fn[k]+='s'-'m';fn[k+1]+='m'-'d';fn[k+2]+='p'-'a';fn[k+3]+='l'-'t';}
    h=Lock((u32)fn,-2);if(h){if(Examine(h,(u32)fib))sl=g32(fib+124);UnLock(h);}
    stopPlay();oldSmp(0);r=importMdat(b,n);
    if(r<0){if(!sl||sl>0x200000){FreeMem(b,n);status(TX("The matching smpl file is missing","Die zugehörige smpl-Datei fehlt"));return;}status(TX("Converting foreign TFMX...","Setze fremdes TFMX um..."));fremd=1;r=convert(b,n,sl);}
    FreeMem(b,n);if(r<1){status(TX("Not a readable TFMX file","Keine lesbare TFMX-Datei"));return;}
    oldSmp(1);if(op)FreeMem(op,opl);pool=0;
    h=Open((u32)fn,1005);ok=h!=0;if(h&&!fremd)Read(h,&n,4);
    if(poolLen){pool=(s8*)AllocMem(poolLen,CHIP);if(!pool||!h||Read(h,pool,poolLen)!=(s32)poolLen){ok=0;if(pool)FreeMem(pool,poolLen);pool=0;poolLen=0;}else if(poolLen>4)*(u32*)pool=0;}
    for(i=0;i<NINS;i++){Ins*q=&ins[i];if(q->len&&ok){q->data=(s8*)AllocMem(q->len,CHIP);
        if(!q->data||Read(h,q->data,q->len)!=(s32)q->len){ok=0;if(q->data)FreeMem(q->data,q->len);q->data=0;}}
      if(!q->data)q->len=q->ls=q->ll=0;
      if(q->pool&&!pool)q->own=q->pool=0;
      setMacro(i);}
    if(h)Close(h);fresh();saveFmt=0;
    status(!ok?TX("Samples missing or not enough memory","Samples fehlen oder zu wenig Speicher"):r==2?TX("Converted, but shortened","Umgesetzt, aber gekürzt"):fremd?TX("Foreign TFMX converted","Fremdes TFMX umgesetzt"):TX("Song loaded","Song geladen"));}
  songFile(fn,isMod(name)?"mod.":"mdat.");hasFile=!fremd;for(i=0;i<(u32)L;i++)if(ci(fn[i])!=ci(keep[i]))hasFile=0;
}

/* ---------- Eingabefeld ---------- */
static char*edB; static int edMax,edX,edY,edW,edWin=-1;
static void fieldDraw(void){int o=cwin,n,s=0;if(edWin<0||!wn[edWin].w)return;to(edWin);frame(edX,edY,edW,18,DARK,LIGHT);rect(edX+1,edY+1,edW-2,16,FLD);while(tw(UI,edB+s)>edW-14)s++;n=tw(UI,edB+s);tx(UI,edX+5,edY+3,edB+s,LCD);rect(edX+6+n,edY+3,1,12,ACC);to(o);}
static void field(int w,char*b,int max,int x,int y,int wd){edWin=w;edB=b;edMax=max;edX=x;edY=y;edW=wd;fieldDraw();}

/* ---------- Werkzeugfenster ---------- */
static List lSmp,lSng,lIns,lMac; static int sngSave,fmt; static void pickSmp(int); static void pickSng(int); static void pickIns(int); static void pickMac(int);
static void rowFound(List*l,int i,int y);
static void rowFile(List*l,int i,int y){Dir*d=&dr[l==&lSng];Ent*e=&d->e[d->x[i]];int c=i==l->sel?DARK:BTX;if(e->dir){rect(l->x+5,y+2,9,7,c==DARK?DARK:TC+2);rect(l->x+5,y+1,4,1,c==DARK?DARK:TC+2);}txw(UI,l->x+19,y,l->w-40,e->n,c);}
static void rowIns(List*l,int i,int y){int k=i+1,c=i==l->sel?DARK:BTX;tx(UI,l->x+6,y,hex2(k),i==l->sel?DARK:DIM);if(ins[k].len||ins[k].own){txw(UI,l->x+30,y,l->w-110,insName(k),c);if(ins[k].len){const char*s=num(ins[k].len);tx(SMALL,l->x+l->w-20-tw(SMALL,s),y+1,s,i==l->sel?DARK:DIM);}}}
static void wave(int i,int x,int y,int w,int h){Ins*q=&ins[i];int k;rect(x,y,w,h,FLD);rect(x,y+h/2,w,1,DIM);
  if(q->data&&q->len)for(k=0;k<w;k++){u32 a=q->len>0x100000?q->len/w*k:q->len*k/w,n=q->len/w+1,j,st=n>32?n/32:1;int lo=127,hi=-128;if(a>=q->len)break;for(j=0;j<n&&a+j<q->len;j+=st){int s=q->data[a+j];if(s<lo)lo=s;if(s>hi)hi=s;}
      rect(x+k,y+h/2-hi*(h/2-1)/128,1,(hi-lo)*(h/2-1)/128+1,LCD);}
  if(q->ll&&q->len){int a=q->ls/(q->len/w+1),b=(q->ls+q->ll)/(q->len/w+1);rect(x+a,y,1,h,ACC);rect(x+(b<w?b:w-1),y,1,h,ACC);}}
#define SML 380                  /* Breite der linken Haelfte, rechts daneben die Suche */
static int srOn; static char srRoot[170]; static void srPanel(void);
static void smpInfo(void){char b[60],*p=b;int o=cwin;if(!wn[SMP].w)return;to(SMP);wave(curIns,8,wn[SMP].ih-92,SML-16,50);rect(8,wn[SMP].ih-40,SML-16,12,PANEL);
  p=add(p,insName(curIns));if(ins[curIns].len){p=add(p,"   ");p=add(p,num(ins[curIns].len));p=add(p," Bytes");if(ins[curIns].ll)p=add(p,TX(", with loop",", mit Schleife"));}tx(UI,8,wn[SMP].ih-40,b,TXT);to(o);}
static void smpHead(void){int o=cwin,w=SML;to(SMP);rect(0,0,w-2,46,PANEL);btn(C_PARENT,0,8,5,62,18,TX("Back","Zurück"),0);btn(C_DISK,-1,74,5,72,18,TX("< Folder","< Ordner"),0);btn(C_DISK,1,150,5,72,18,TX("Folder >","Ordner >"),0);
  tx(SMALL,w-128,10,TX("to instrument","in Instrument"),TXT);spin(C_INS,w-62,6,54,hex2(curIns));{const char*s=srOn?srRoot:dr[0].path;if(srOn)tx(UI,8,30,TX("Search in","Suche in"),TXT);while(tw(UI,s)>w-76)s++;tx(UI,srOn?62:8,30,*s?s:TX("Drives","Laufwerke"),TXT);}to(o);}
static void rereadSmp(void){status(TX("Reading directory...","Lese Verzeichnis..."));if(!readDir(&dr[0]))status(TX("Directory not found","Verzeichnis nicht gefunden"));else status("");lSmp.n=dr[0].n;lSmp.top=lSmp.sel=0;smpHead();lsDraw(&lSmp);}
static void drawSmp(void){int w=SML,h=wn[SMP].ih;to(SMP);zclr(SMP);rect(0,0,wn[SMP].iw,h,PANEL);smpHead();lSmp.win=SMP;lSmp.x=9;lSmp.y=47;lSmp.w=w-18;lSmp.rows=(h-47-98)/LR;lSmp.row=rowFound;lSmp.pick=pickSmp;lsDraw(&lSmp);srPanel();frame(7,h-93,w-14,52,DARK,LIGHT);smpInfo();
  btn(C_OK,SMP,w-196,h-23,92,19,TX("Apply","Übernehmen"),0);btn(C_CANCEL,SMP,w-100,h-23,92,19,TX("Cancel","Abbrechen"),0);tx(SMALL,8,h-18,TX("Arrow keys: audition","Pfeiltasten: durchhören"),TXT);to(MAIN);}
static void sngHead(void){int o=cwin,w=wn[SNG].iw;to(SNG);rect(0,0,w,28,PANEL);btn(C_PARENT,1,8,5,62,18,TX("Back","Zurück"),0);{const char*s=dr[1].path;while(tw(UI,s)>w-90)s++;tx(UI,78,9,*s?s:TX("Drives","Laufwerke"),TXT);}to(o);}
static void rereadSng(void){if(!readDir(&dr[1]))status(TX("Directory not found","Verzeichnis nicht gefunden"));lSng.n=dr[1].n;lSng.top=lSng.sel=0;sngHead();lsDraw(&lSng);}
static void fmtBtns(void){int o=cwin,h=wn[SNG].ih;to(SNG);tx(UI,8,h-21,"Format",TXT);btn(C_FMT,0,52,h-24,56,19,"TFMX",fmt==0);btn(C_FMT,1,112,h-24,56,19,"MOD",fmt==1);to(o);}
static void drawSng(void){int w=wn[SNG].iw,h=wn[SNG].ih,b=sngSave?54:30;to(SNG);zclr(SNG);rect(0,0,w,h,PANEL);sngHead();lSng.win=SNG;lSng.x=9;lSng.y=29;lSng.w=w-18;lSng.rows=(h-29-b)/LR;lSng.row=rowFile;lSng.pick=pickSng;lsDraw(&lSng);
  if(sngSave){tx(UI,8,h-46,"Name",TXT);field(SNG,song.name,20,52,h-49,w-60);fmtBtns();}
  btn(C_OK,SNG,w-180,h-24,84,19,sngSave?TX("Save","Speichern"):TX("Load","Laden"),0);btn(C_CANCEL,SNG,w-92,h-24,84,19,TX("Cancel","Abbrechen"),0);to(MAIN);}
static void drawLst(void){int w=wn[LST].iw,h=wn[LST].ih;to(LST);zclr(LST);rect(0,0,w,h,PANEL);lIns.win=LST;lIns.x=7;lIns.y=7;lIns.w=w-14;lIns.rows=(h-7-32)/LR;lIns.row=rowIns;lIns.pick=pickIns;lIns.n=NINS-1;lIns.sel=curIns-1;lIns.top=clampi(lIns.top,curIns-lIns.rows,curIns-1);if(lIns.top<0)lIns.top=0;lsDraw(&lIns);
  btn(C_SMP,0,7,h-24,76,19,"Sample...",0);btn(C_SND,0,87,h-24,66,19,"Editor...",0);btn(C_MAC,0,157,h-24,66,19,TX("Macro...","Makro..."),0);btn(C_DELINS,0,227,h-24,w-234,19,TX("Clear","Leeren"),0);to(MAIN);}
static void drawSnd(void);
static const char*const mn[0x32]={"DMAoff+Reset","DMAon","SetBegin","SetLen","Wait","Loop","Cont","STOP","AddNote","SetNote","Reset","Portamento","Vibrato","AddVolume","SetVolume","Envelope",
 "Loop KeyUp","AddBegin","AddLen","DMAoff","Wait KeyUp","GoSub","Return","SetPeriod","SampleLoop","OneShot","Wait DMA","RandomPlay","SplitKey","SplitVol","RandomMask","PrevNote",
 0,"PlayMacro","SID setbeg","SID setlen","SID 3 ofs","SID 3 frq","SID 2 ofs","SID 2 frq","SID 1","SID stop",0,0,0,0,0,0,"Same Branch","Key up"};
static const char*const mh[0x20]={T2("aa: 1 = later  ..bbbb volume","aa: 1 = später  ..bbbb Lautstärke"),T2("start sound","Ton starten"),T2("aaaaaa start in sample","aaaaaa Anfang im Sample"),T2("..aaaa length in words","..aaaa Länge in Worten"),T2("..aaaa ticks to wait","..aaaa Ticks warten"),T2("aa times to step bbbb","aa mal nach Schritt bbbb"),T2("aa macro, bbbb step","aa Makro, bbbb Schritt"),T2("end of macro","Makro-Ende"),
 T2("aa semitones, bbbb fine","aa Halbtöne, bbbb fein"),T2("aa fixed note, bbbb fine","aa feste Note, bbbb fein"),T2("effects off","Effekte aus"),T2("aa speed, bbbb step size","aa Tempo, bbbb Schrittweite"),T2("aa speed, ....bb depth","aa Tempo, ....bb Tiefe"),T2("....aa + note volume","....aa + Notenlautstärke"),T2("....aa volume","....aa Lautstärke"),T2("aa step bb ticks cc target","aa Schritt bb Takt cc Ziel"),
 T2("like Loop, until key up","wie Loop, bis Note aus"),T2("aa times, bbbb bytes on","aa mal, bbbb Bytes weiter"),T2("..aaaa more words","..aaaa Worte mehr"),T2("sound off","Ton aus"),T2("wait for key up","warten bis Note aus"),T2("aa macro, bbbb step","aa Makro, bbbb Schritt"),T2("return from GoSub","zurück aus GoSub"),T2("..aaaa period","..aaaa Periode"),T2("aaaaaa bytes on","aaaaaa Bytes weiter"),T2("play sample once","Sample nur einmal"),T2("..aaaa passes","..aaaa Durchläufe"),T2("no effect","ohne Wirkung"),T2("from note aa: step bbbb","ab Note aa: Schritt bbbb"),T2("from volume aa: step","ab Lautstärke aa: Schritt"),T2("no effect","ohne Wirkung"),T2("previous note","vorige Note")};
static int mkCol; static u8 mkT[MSTEPS*4];
static u8*mkGet(void){if(ins[curIns].own)return mrel[curIns];mset(mkT,0,sizeof mkT);genMacro(curIns,0,0,mkT);return mkT;}
static int mkLen(const u8*m){int n=MSTEPS;while(n>1&&!g32(m+n*4-4))n--;return n;}
static void rowMac(List*l,int i,int y){const u8*c=mkGet()+i*4;int op=c[0]&0x3f,on=i==l->sel,k,cl=on?DARK:BTX,x=l->x+6;char a[8];y--;tx(FIX,x,y,hex2(i),on?DARK:DIM);tx(FIX,x+24,y,hex2(c[0]),cl);txw(UI,x+46,y+1,110,op<0x32&&mn[op]?mn[op]:"?",cl);
  for(k=0;k<6;k++)a[k]=hexd[(c[1+k/2]>>(k&1?0:4))&15];a[6]=0;tx(FIX,x+160,y,a,cl);
  if(on){char q=mkCol<2?hexd[(c[0]>>(mkCol?0:4))&15]:a[mkCol-2];int cx=x+(mkCol<2?24+mkCol*6:160+(mkCol-2)*6);rect(cx-1,y,8,13,DARK);txn(FIX,cx,y,&q,1,ACC);}}
static void macHelp(void){int op=mkGet()[lMac.sel*4]&0x3f,o=cwin;to(MAC);rect(8,wn[MAC].ih-40,wn[MAC].iw-16,12,PANEL);tx(UI,8,wn[MAC].ih-40,op<0x20?mh[op]:"",TXT);to(o);}
static void drawMac(void){int w=wn[MAC].iw,h=wn[MAC].ih;char b[40],*p=b;to(MAC);zclr(MAC);rect(0,0,w,h,PANEL);p=add(p,hex2(curIns));p=add(p,"  ");add(p,insName(curIns));tx(BOLD,8,6,b,TXT);
  lMac.win=MAC;lMac.x=9;lMac.y=23;lMac.w=w-18;lMac.rows=(h-23-46)/LR;lMac.row=rowMac;lMac.pick=pickMac;lMac.n=mkLen(mkGet());lMac.sel=clampi(lMac.sel,0,lMac.n-1);lMac.top=clampi(lMac.top,0,lMac.n>lMac.rows?lMac.n-lMac.rows:0);lsDraw(&lMac);macHelp();
  btn(C_AUTO,0,8,h-23,130,19,ins[curIns].own?TX("Custom macro","Eigenes Makro"):TX("Automatic","Automatisch"),ins[curIns].own);tx(SMALL,146,h-18,TX("Return add  Del remove","Return neu  Entf weg"),TXT);to(MAIN);}
static const char*modeName(void){int i;for(i=0;i<nMd;i++)if(md[i][0]==SW&&md[i][1]==SH)return mdN[i];return TX("custom","eigene");}
static void drawSet(void){int w=wn[SET].iw,h=wn[SET].ih,i;static const char*const r[4]={"11 kHz","17 kHz","22 kHz","28 kHz"};char b[60],*p=b;
  to(SET);zclr(SET);rect(0,0,w,h,PANEL);tx(BOLD,8,8,TX("Color scheme","Farbschema"),TXT);for(i=0;i<NTH;i++)btn(C_THEME,i,8+i%4*82,24+i/4*23,78,20,theme[i].n,cfg[2]==i);
  tx(BOLD,8,78,TX("Sound with 7 and 8 tracks","Klang bei 7 und 8 Spuren"),TXT);for(i=0;i<4;i++)btn(C_RATE,i,8+i*82,94,78,20,r[i],cfg[3]==i);tx(SMALL,8,118,TX("Higher sounds clearer and needs more CPU time.","Höher klingt klarer und kostet mehr Rechenzeit."),TXT);
  tx(BOLD,8,136,TX("Resolution","Auflösung"),TXT);drop(C_SIZE,0,8,152,180,rtg?modeName():TX("Amiga chipset 640 x 512","Amiga-Chipsatz 640 x 512"),1);
  p=add(p,TX("Now: ","Jetzt: "));p=add(p,num(SW));p=add(p," x ");p=add(p,num(SH));p=add(p,rtg?TX(", graphics card, 256 colors",", Grafikkarte, 256 Farben"):TX(", Amiga chipset, 16 colors",", Amiga-Chipsatz, 16 Farben"));tx(SMALL,8,176,b,TXT);
  tx(BOLD,8,194,TX("Language","Sprache"),TXT);btn(C_LANG,0,8,210,78,20,"English",!cfg[11]);btn(C_LANG,1,90,210,78,20,"Deutsch",cfg[11]);to(MAIN);}
static void openSyn(void); static void drawSyn(void); static void synRight(void);
/* Delay einer Spur */
static int dlyT;
static const char*frac(int n){static char b[12];char*p=b;int d=16;while(d>1&&!(n&1)){n>>=1;d>>=1;}p=add(p,num(n));p=add(p,"/");add(p,num(d));return b;}
static void drawDly(void){int w=wn[DLY].iw,h=wn[DLY].ih,o=cwin;Dly*d=&song.dly[dlyT];char b[40],*p=b;if(!wn[DLY].w)return;to(DLY);zclr(DLY);rect(0,0,w,h,PANEL);
  p=add(p,TX("Track ","Spur "));p=add(p,num(dlyT+1));tx(BOLD,10,12,b,TXT);btn(C_DLY,dlyT|64,w-100,8,90,20,d->on?TX("Switched on","Eingeschaltet"):TX("Switched off","Ausgeschaltet"),d->on);
  tx(UI,10,42,TX("Time (note value)","Zeit (Notenwert)"),TXT);spin(C_DTIME,w-66,39,56,frac(d->time));
  tx(UI,10,66,TX("Volume per echo %","Lautstärke je Echo %"),TXT);spin(C_DVOL,w-66,63,56,num(d->vol));
  tx(UI,10,90,TX("Repeats","Wiederholungen"),TXT);spin(C_DREP,w-66,87,56,num(d->rep));if(!song.drum[dlyT])btn(C_PING,dlyT,10,113,w-20,19,TX("Ping-pong with a second track","Ping-Pong mit einer zweiten Spur"),0);to(o);}

/* kleines Fenster fuer einen Namen */
static char askB[24]; static int askWhat;
static void drawAsk(void){int w=wn[ASK].iw,h=wn[ASK].ih;to(ASK);zclr(ASK);rect(0,0,w,h,PANEL);
  if(askWhat==2){tx(UI,10,12,TX("Does the picture look right?","Ist das Bild in Ordnung?"),TXT);tx(SMALL,10,28,TX("Without an answer it reverts after 10 seconds.","Ohne Antwort geht es nach 10 Sekunden zurück."),TXT);btn(C_KEEP,2,10,h-25,82,19,TX("Save","Speichern"),0);btn(C_KEEP,1,98,h-25,82,19,TX("Use","Benutzen"),0);btn(C_KEEP,0,w-92,h-25,82,19,TX("Back","Zurück"),0);to(MAIN);return;}
  field(ASK,askB,askWhat>=3?3:askWhat?20:PNAME-1,10,12,w-20);btn(C_OK,ASK,w-176,h-25,80,19,"OK",0);btn(C_CANCEL,ASK,w-92,h-25,82,19,TX("Cancel","Abbrechen"),0);to(MAIN);}
static const char*const toolT[NW]={0,"Samples",T2("Open song","Song öffnen"),T2("Instruments","Instrumente"),T2("Sample Editor","Sample-Editor"),T2("TFMX Macro","TFMX-Makro"),T2("Settings","Einstellungen"),"Delay",T2("SID Synthesizer","SID-Synthesizer"),T2("Mixer","Mischpult"),"Name",0};
static void openTool(int i){static const s16 g[NW][4]={{0},{-1,60,570,400},{-1,70,360,330},{-1,60,300,380},{-1,50,584,372},{-1,60,290,380},{-1,80,344,238},{-1,150,250,142},{-1,60,584,372},{-1,200,0,0},{-1,180,280,72},{0}};
  int w=g[i][2],h=g[i][3],x=(SW-w)/2;
  if(wn[i].w){WindowToFront(wn[i].w);ActivateWindow(wn[i].w);return;}
  if(i==MXW){w=NT*(NT==4?100:76)+90;h=SH>=580?196:170;x=(SW-w)/2;}if(i==LST||i==MAC)x=SW-w-30;
  if(!openWin(i,x,g[i][1],w,h,i==SNG&&sngSave?TX("Save song","Song speichern"):i==ASK?(askWhat==2?TX("Resolution","Auflösung"):askWhat==3?TX("BPM (32 to 255)","BPM (32 bis 255)"):askWhat==4?TX("Volume of new notes (0 to 127)","Lautstärke neuer Noten (0-127)"):askWhat==5?TX("Volume (0 to 127)","Lautstärke (0 bis 127)"):askWhat==6?TX("How many copies?","Wie viele Kopien?"):askWhat?TX("Song name","Songname"):TX("Part name","Name des Parts")):tr(toolT[i]))){status(TX("Cannot open window (memory?)","Fenster geht nicht auf (Speicher?)"));return;}
  if(i==SMP){drawSmp();if(!dr[0].n&&!srOn)rereadSmp();}else if(i==SNG){drawSng();rereadSng();}else if(i==LST)drawLst();else if(i==SND)drawSnd();else if(i==MAC)drawMac();else if(i==SET)drawSet();else if(i==DLY)drawDly();else if(i==SID)openSyn();else if(i==MXW)mxDraw();else drawAsk();
  drawTools();}
static void shutTool(int i){if(!wn[i].w)return;if(i==SMP){ttT=-1;smpKeep(1);insQuiet(curIns);}if(edWin==i)edWin=-1;zclr(i);closeWin(i);if(i==SNG)drawTools();ActivateWindow(wn[MAIN].w);drawTools();}
/* nach einem Wechsel von Instrument/Song alle offenen Fenster nachziehen */
static void syncWins(void){if(wn[SMP].w){smpHead();smpInfo();}if(wn[LST].w)drawLst();if(wn[SND].w)drawSnd();if(wn[MAC].w){drawMac();}if(wn[DLY].w){if(dlyT>=NT)dlyT=0;drawDly();}if(wn[SID].w)synRight();if(wn[MXW].w)mxDraw();to(MAIN);}
#define yesN yes                  /* liefert bei mehreren Knoepfen deren Nummer, 0 = der letzte */
static int yes(const char*txt,const char*gad){static u32 es[5];es[0]=20;es[1]=0;es[2]=(u32)"Simple Tracker";es[3]=(u32)txt;es[4]=(u32)gad;return EasyRequestArgs(wn[cwin].w?wn[cwin].w:wn[MAIN].w,es,0,0);}
