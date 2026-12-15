/* ---------- Zustand und Bearbeitung (ohne Zeichnen) ---------- */
static char nb[12]; static const char hexd[]="0123456789ABCDEF";
static const char*hex2(int v){nb[0]=hexd[v>>4&15];nb[1]=hexd[v&15];nb[2]=0;return nb;}
static const char*dec(int v,int n){char*p=nb+n;int neg=v<0;if(neg)v=-v;*p=0;while(p>nb){*--p='0'+v%10;v/=10;}if(neg)nb[0]='-';return nb;}
static const char*num(int v){static char b[12];char*p=b+11;int neg=v<0;*p=0;if(neg)v=-v;do*--p='0'+v%10;while(v/=10);if(neg)*--p='-';return p;}     /* ohne fuehrende Nullen */
static const char*sgn(int v){static char b[12];const char*s=num(v);if(v<=0)return s;b[0]='+';mcpy(b+1,s,slen(s)+1);return b;}
static char*add(char*o,const char*s){while(*s)*o++=*s++;*o=0;return o;}
static int mn64(int a,int b){return a<b?a:b;}
static int clampi(int v,int a,int b){return v<a?a:v>b?b:v;}
static int pos,row,trk,fld,oct=1,step=1,edit,curIns=1,view=1,dirty,sel=-1,curAbs,rr,raster=1,nRas=4,tool,rX,quit,hasFile,saveFmt;
static int arX,zoom=1,rollLo=13,rollSel=-1,lane,clipOk,nUndo; static Part clip1; static u8 uMute,uSolo;
static void status(const char*s); static void drawView(void); static void drawInfo(void); static void drawTrans(void); static void apply(int t,int u); static void syncWins(void);
static int lastRow(void){int i,e=song.rows;for(i=0;i<song.np;i++)if(song.part[i].st+song.part[i].len>e)e=song.part[i].st+song.part[i].len;return e;}
static int winLen(void){return posLen(pos);}
static void partsChanged(void){if(song.np>NPART)song.np=NPART;reindex();}
static int newTp(void){int i=freeTp();if(i!=NONE)return i;nUndo=0;for(i=0;i<NTP;i++)if(!tpUsed(i))mset(cells[i],0,sizeof cells[i]);i=freeTp();if(i==NONE)status("Keine freien Parts mehr");return i;}
static void grow(int end){if(end>song.rows){end=(end+ROWS-1)/ROWS*ROWS;song.rows=end>MAXROWS?MAXROWS:end;}}
#define NU 12
typedef struct {Song s;s16 tp;Cell c[PROWS];} Undo;
static Undo undo_[NU]; static u8 uo[NU]={0,1,2,3,4,5,6,7,8,9,10,11};
#define undo(i) undo_[uo[i]]
static void pushUndo(void){int i;if(nUndo==NU){u8 f=uo[0];for(i=1;i<NU;i++)uo[i-1]=uo[i];uo[NU-1]=f;nUndo--;}undo(nUndo).tp=-1;mcpy(&undo(nUndo).s,&song,sizeof(Song));nUndo++;}
static void pushCol(int k){pushUndo();undo(nUndo-1).tp=k;mcpy(undo(nUndo-1).c,cells[k],sizeof undo_[0].c);}
static int newPartAt(int abs,int t){                                         /* neuer Part, der die Luecke um abs im 64er-Fenster fuellt */
  int lo=abs/ROWS*ROWS,hi=lo+ROWS,i,k,n;
  for(i=0;i<song.np;i++){Part*p=&song.part[i];if(p->trk!=t)continue;if(p->st+p->len<=abs){if(p->st+p->len>lo)lo=p->st+p->len;}else if(p->st>abs&&p->st<hi)hi=p->st;}
  k=newTp();if(k==NONE)return -1;
  Disable();n=addPart(lo,hi-lo,0,t,k,0);partsChanged();Enable();if(n<0)status("Zu viele Parts");return n;}
static s8 edTrn; static int edPart;
static int insAt(int k,int t){if(k>=0&&song.part[k].ins)return song.part[k].ins;return song.tins[t];}        /* festes Instrument oder 0 */
static int partHere(void){int k;if(view&&sel>=0)return sel;findCell(pos*ROWS+row,trk,&k);return k;}
static int insNow(void){int k=sel;if(view!=2)findCell(pos*ROWS+row,trk,&k);k=insAt(k,trk);return k?k:curIns;}
static Cell*editCell(int abs,int t){int k;Cell*c=findCell(abs,t,&k);if(!c&&k<0){pushUndo();k=newPartAt(abs,t);}if(k<0)return 0;
  {Part*p=&song.part[k];edPart=k;edTrn=p->trn;return &cells[p->tp][p->off+abs-p->st];}}
static int unTrn(int n,int tr){n-=tr;while(n<1)n+=12;while(n>NOTEMAX)n-=12;return n;}
static void setNote1(Cell*c,int n,int tr){c->note=unTrn(n,tr);}
static const char nn[]="C-C#D-D#E-F-F#G-G#A-A#B-";
static void note3(int n,char*o){ if(!n){o[0]=o[1]=o[2]='-';} else if(n==NOTEOFF){o[0]='=';o[1]='=';o[2]='=';}
  else{n--;o[0]=nn[n%12*2];o[1]=nn[n%12*2+1];o[2]='0'+n/12;} o[3]=0;}
static Cell*pCell(int r){Part*p=&song.part[sel];return &cells[p->tp][p->off+r];}
static int pLen(void){return sel<0?0:song.part[sel].len;}
static int pTrn(void){return sel<0?0:song.part[sel].trn;}
static int trBy(int n,int d){if(!n||n==NOTEOFF)return n;n+=d;while(n<1)n+=12;while(n>NOTEMAX)n-=12;return n;}
static int trNote(int n){return trBy(n,pTrn());}
static int noteEnd(int r){int L=pLen();for(r++;r<L;r++)if(pCell(r)->note)break;return r;}

/* ---------- Werte je Zeile ---------- */
typedef struct {const char*l;u8 fx;s8 lo,hi;u8 note;} Lane;      /* note: nur auf Zeilen mit Note */
#define NL 9
static const Lane lanes[NL]={{"Lautstärke",0,1,16,1},{"Tonhöhe",0,1,NOTEMAX,1},{"Instrument",0,1,31,1},{"Feinstimmung (E)",14,-64,63,1},{"Gleiten (3)",3,1,64,1},
 {"Vibrato-Tempo (4)",4,1,15,0},{"Vibrato-Tiefe (4)",4,1,15,0},{"Ein/Ausblenden (A)",10,-15,15,0},{"Lautst.-Effekt (C)",12,0,64,0}};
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

/* ---------- Player-Steuerung ---------- */
static const u16 mixP[4]={322,202,161,124}; static u8 cfg[12]={'S','V',0,1,0,0,3,32,2,88,0,0};   /* Farbschema, Mischrate, 1 = Chipsatz statt RTG, Spaltenbreite/2, Breite, Hoehe (800x600), Spurhoehe (0 = passend) */
static void setMacro(int i){static u8 m[MSTEPS*4];mset(m,0,sizeof m);genMacro(i,(u32)ins[i].data,(u32)pool,m);Disable();mcpy(macros[i],m,sizeof m);Enable();}
static void stopPlay(void){Disable();playing=0;playerReset();Enable();drawTrans();}
static void startPlay(int m,int r){int a=pos*ROWS+r;if(a>=song.rows)a=0;Disable();playing=0;playerReset();plLo=0;plHi=song.rows;if(m==2){plLo=pos*ROWS;plHi=mn64(plLo+ROWS,song.rows);}plAbs=a;plTick=0;playing=m;Enable();drawTrans();}
static void audition(const Cell*c){u8 b[16];int n=rowCmds(c,trk,b,0),k;Disable();for(k=0;k<n;k++)patCmd(b+k*4);Enable();}
static void hear(int n,int i){Cell a;mset(&a,0,sizeof a);a.note=n;a.ins=i;audition(&a);}
static void insQuiet(int i){Ins*q=&ins[i];int v;Disable();for(v=0;v<NT;v++)if(vo[v].mac==macros[i]||q->own){vo[v].state=0;vo[v].dmaW=-1;vo[v].vol=0;vo[v].eFlag=0;vo[v].abC=0;hwOff(1<<v);hwStart(v,emptySample);hwLen(v,1);}offLater=0;Enable();}
static void freeSample(int i){Ins*q=&ins[i];s8*d=q->data;u32 n=q->len;insQuiet(i);q->data=0;q->len=q->ls=q->ll=0;if(q->pool)q->own=q->pool=0;setMacro(i);if(d)FreeMem(d,n);}
static void freePool(void){if(pool)FreeMem(pool,poolLen);pool=0;poolLen=0;}
static void setMute(void){int t,m=uSolo?~uSolo&((1<<NT)-1):uMute,neu=m&~mute;mute=m;Disable();for(t=0;t<NT;t++)if(neu&(1<<t)){vo[t].state=0;vo[t].dmaW=-1;vo[t].vol=0;vo[t].eFlag=0;}Enable();}
static void fresh(void){Disable();mixMode();Enable();mute=uMute=uSolo=0;nUndo=0;pos=row=trk=fld=arX=curAbs=rr=0;sel=-1;curIns=1;dirty=0;}
static void smpKeep(int ok);
static void edFree(void);
static void newSong(void){int i;smpKeep(1);edFree();stopPlay();for(i=0;i<NINS;i++)if(ins[i].data){FreeMem(ins[i].data,ins[i].len);ins[i].data=0;}
  freePool();insClear();Disable();songClear();Enable();fresh();for(i=0;i<NINS;i++)setMacro(i);hasFile=0;}
static void useRate(void){int i;Disable();mper=mixP[cfg[3]];for(i=0;i<5;i++)if(mv[i].per)mv[i].inc=((u32)mper<<16)/(u32)mv[i].per;if(MIX)CUSTOM[0xd6/2]=mper;Enable();}

/* ---------- Parts ---------- */
static void popUndo(void){char nm[24];int m=song.mode,st=-1,sk=0,sa=0,i,b=0,w;if(sel>=0){st=song.part[sel].tp;sk=song.part[sel].trk;sa=song.part[sel].st;}if(!nUndo){status("Nichts zum Zurückholen");return;}
  mcpy(nm,song.name,24);Disable();nUndo--;mcpy(&song,&undo(nUndo).s,sizeof(Song));song.mode=m;if(undo(nUndo).tp>=0)mcpy(cells[undo(nUndo).tp],undo(nUndo).c,sizeof undo_[0].c);mcpy(song.name,nm,24);partsChanged();
  if(playing==1)plHi=song.rows;if(plAbs>=plHi)plAbs=plLo;Enable();
  sel=-1;if(st>=0)for(i=0;i<song.np;i++){Part*p=&song.part[i];w=p->tp==st?1+(p->trk==sk)+2*(p->st==sa):0;if(w>b){b=w;sel=i;}}if(sel>=0)trk=song.part[sel].trk;
  if(view==2&&sel<0)view=1;if(pos>=npos())pos=npos()-1;if(row>=winLen())row=0;if(rr>=pLen())rr=0;dirty=1;drawView();drawInfo();drawTrans();status("Zurückgeholt");}
static void dropPart(int i,int st,int t,int copy){
  Part*p=&song.part[i];int ot=p->trk,or_=song.rows;
  if(st<0)st=0;if(st+p->len>MAXROWS)st=MAXROWS-p->len; if(st==p->st&&t==p->trk&&!copy)return;
  pushUndo();Disable();
  if(copy){Part q=*p;i=addPart(st,q.len,q.off,t,q.tp,q.trn);if(i<0){Enable();status("Zu viele Parts");return;}likePart(i,&q);}
  else{p->st=st;p->trk=t;i=topPart(i);}
  sel=i;trk=t;grow(st+song.part[i].len);curAbs=st;apply(or_!=song.rows?-1:ot,t);status(copy?"Part kopiert":"Part verschoben");
}
/* Platz am Anfang: so viele Zeilen lassen sich vor den Inhalt eines Parts schieben */
static int headRoom(const Part*p){int i,e=tpLen(p->tp);for(i=0;i<song.np;i++){Part*q=&song.part[i];if(q->tp==p->tp&&q->off+q->len>e)e=q->off+q->len;}return PROWS-e;}
static void sizePart(int i,int st,int len){Part*p=&song.part[i];int o=song.rows,k,d;if(st==p->st&&len==p->len)return;pushCol(p->tp);Disable();
  d=p->st-st-p->off;if(d>0){Cell*c=cells[p->tp];for(k=PROWS-1;k>=d;k--)c[k]=c[k-d];mset(c,0,d*sizeof(Cell));for(k=0;k<song.np;k++)if(song.part[k].tp==p->tp)song.part[k].off+=d;}   /* nach links verlaengern: Inhalt nach hinten */
  p->off+=st-p->st;p->st=st;p->len=len;grow(st+len);apply(o!=song.rows?-1:p->trk,p->trk);status("Part-Länge geändert");}
static void freshPart(int abs,int t){int i,k,hi=abs+ROWS,o=song.rows;
  for(i=0;i<song.np;i++){Part*p=&song.part[i];if(p->trk==t&&p->st>abs&&p->st<hi)hi=p->st;}
  if(hi>MAXROWS)hi=MAXROWS;if(hi<=abs)return;pushUndo();k=newTp();if(k==NONE)return;Disable();i=addPart(abs,hi-abs,0,t,k,0);if(i<0){Enable();status("Zu viele Parts");return;}
  sel=i;grow(hi);apply(o!=song.rows?-1:t,t);}
static void setTrn(int v){Part*p=&song.part[sel];v=clampi(v,-36,36);if(v==p->trn)return;pushUndo();Disable();p->trn=v;apply(p->trk,p->trk);}
static void splitAt(int i,int a){Part*p=&song.part[i];int v=a-p->st,k,t=p->trk;if(v<=0||v>=p->len||song.np>=NPART)return;pushUndo();Disable();{Part q=*p;p->len=v;k=addPart(a,q.len-v,q.off+v,q.trk,q.tp,q.trn);likePart(k,&q);sel=k;}trk=t;curAbs=a;apply(t,t);status("Part geschnitten");}
/* Kleber: Part mit dem naechsten auf derselben Spur verbinden, Luecken bleiben leer */
static void gluePart(int i){Part a=song.part[i],b;int k,j=-1,n,r,v;
  for(k=0;k<song.np;k++)if(k!=i&&song.part[k].trk==a.trk&&song.part[k].st>=a.st&&(j<0||song.part[k].st<song.part[j].st))j=k;
  if(j<0){status("Dahinter liegt kein Part mehr auf dieser Spur");return;}
  b=song.part[j];n=b.st+b.len-a.st;if(n<a.len)n=a.len;if(n>PROWS){status("Zusammen wären das mehr als 256 Zeilen");return;}
  pushUndo();v=newTp();if(v==NONE)return;
  Disable();for(r=0;r<a.len;r++){cells[v][r]=cells[a.tp][a.off+r];cells[v][r].note=trBy(cells[v][r].note,a.trn);}
  for(r=0;r<b.len;r++){Cell c=cells[b.tp][b.off+r];int at=b.st-a.st+r;if(at<PROWS&&cellFull(&c)){c.note=trBy(c.note,b.trn);cells[v][at]=c;}}
  if(i>j){delPart(i);delPart(j);}else{delPart(j);delPart(i);}
  k=addPart(a.st,n,0,a.trk,v,0);likePart(k,&a);if(!a.name[0])mcpy(song.part[k].name,b.name,PNAME);sel=k;trk=a.trk;grow(a.st+n);apply(-1,0);
  status(a.ins!=b.ins?"Verbunden, es gilt das Instrument des ersten Parts":"Parts verbunden");}
enum {B_NEW,B_COPY,B_PASTE,B_DEL,B_SPLIT,B_ALONE,B_DUP,B_INSPOS,B_DELPOS};
static void partOp(int i){
  Part*p=sel>=0?&song.part[sel]:0;int v,k,t,o=song.rows;
  if(!p&&(i==B_COPY||i==B_DEL||i==B_SPLIT||i==B_ALONE)){status("Erst einen Part anklicken");return;}
  switch(i){
  case B_NEW:freshPart(curAbs,trk);return;
  case B_COPY:clip1=*p;clipOk=1;curAbs=p->st+p->len;apply(trk,trk);status("Kopiert, Einfügemarke steht dahinter");return;
  case B_PASTE:if(!clipOk){status("Erst einen Part kopieren");return;}if(curAbs+clip1.len>MAXROWS)return;pushUndo();Disable();k=addPart(curAbs,clip1.len,clip1.off,trk,clip1.tp,clip1.trn);if(k<0){Enable();status("Zu viele Parts");return;}
    likePart(k,&clip1);sel=k;curAbs+=clip1.len;grow(curAbs);apply(o!=song.rows?-1:trk,trk);return;
  case B_DEL:pushUndo();t=p->trk;Disable();delPart(sel);sel=-1;apply(t,t);status("Part gelöscht");return;
  case B_SPLIT:if(curAbs<=p->st||curAbs>=p->st+p->len){status("Erst mit einem Klick die Schnittstelle wählen");return;}splitAt(sel,curAbs);return;
  case B_ALONE:pushUndo();v=newTp();if(v==NONE)return;mcpy(cells[v],cells[p->tp],sizeof cells[v]);Disable();p->tp=v;apply(p->trk,p->trk);status("Part ist jetzt unabhängig");return;
  case B_DUP:case B_INSPOS:if(song.rows+ROWS>MAXROWS){status("Maximale Länge erreicht");return;}
    {int at=(pos+(i==B_DUP))*ROWS,n=song.np;pushUndo();Disable();for(k=0;k<n;k++)if(song.part[k].st>=at)song.part[k].st=mn64(song.part[k].st+ROWS,MAXROWS-song.part[k].len);
      if(i==B_DUP)for(k=0;k<n;k++){Part q=song.part[k];if(q.st>=pos*ROWS&&q.st<at){int z=addPart(q.st+ROWS,q.len,q.off,q.trk,q.tp,q.trn);if(z>=0)likePart(z,&q);}}
      song.rows=mn64(song.rows+ROWS,MAXROWS);apply(-1,0);status(i==B_DUP?"Position verdoppelt":"Leere Position eingefügt");}return;
  case B_DELPOS:if(npos()<2)return;pushUndo();Disable();for(k=song.np-1;k>=0;k--){Part*q=&song.part[k];if(q->st>=(pos+1)*ROWS)q->st-=ROWS;else if(q->st>=pos*ROWS)delPart(k);}
    song.rows-=ROWS;if(song.rows<ROWS)song.rows=ROWS;sel=-1;if(pos>=npos())pos=npos()-1;if(plAbs>=song.rows)plAbs=0;apply(-1,0);status("Position gelöscht");return;
  }
}
