/* ---------- Zustand und Bearbeitung (ohne Zeichnen) ---------- */
static char nb[12]; static const char hexd[]="0123456789ABCDEF";
static const char*hex2(int v){nb[0]=hexd[v>>4&15];nb[1]=hexd[v&15];nb[2]=0;return nb;}
static const char*dec(int v,int n){char*p=nb+n;int neg=v<0;if(neg)v=-v;*p=0;while(p>nb){*--p='0'+v%10;v/=10;}if(neg)nb[0]='-';return nb;}
static const char*num(int v){static char b[12];char*p=b+11;int neg=v<0;*p=0;if(neg)v=-v;do*--p='0'+v%10;while(v/=10);if(neg)*--p='-';return p;}     /* ohne fuehrende Nullen */
static const char*sgn(int v){static char b[12];const char*s=num(v);if(v<=0)return s;b[0]='+';mcpy(b+1,s,slen(s)+1);return b;}
static char*add(char*o,const char*s){s=tr(s);while(*s)*o++=*s++;*o=0;return o;}
static int mn64(int a,int b){return a<b?a:b;}
static int clampi(int v,int a,int b){return v<a?a:v>b?b:v;}
static int pos,row,trk,fld,oct=1,step=1,edit,curIns=1,view=1,dirty,sel=-1,curAbs,rr,raster=4,tool,rX,quit,hasFile,saveFmt;
static int arX,zoom=2,rollLo=13,rollSel=-1,lane,nUndo,nRedo; static Part pC[NPART]; static int pCn,pCl;   /* Zwischenablage fuer Parts: Anzahl, Laenge */
 static u8 uMute,uSolo;
static void status(const char*s); static void noChip(u32 n); static void drawView(void); static void drawInfo(void); static void drawTrans(void); static void stopPlay(void); static void apply(int t,int u); static void syncWins(void);
static int lastRow(void){int i,e=song.rows;for(i=0;i<song.np;i++)if(song.part[i].st+song.part[i].len>e)e=song.part[i].st+song.part[i].len;return e;}
static int winLen(void){return posLen(pos);}
static void partsChanged(void){if(song.np>NPART)song.np=NPART;grpFix();reindex();}
static int newTp(void);
static void grow(int end){if(end>song.rows){end=(end+ROWS-1)/ROWS*ROWS;song.rows=end>MAXROWS?MAXROWS:end;}}
#define NU 12
typedef struct {Song s;s16 tp,tpb;Cell c[PROWS],cb[PROWS];} Undo;
static Undo undo_[NU]; static u8 uo[NU]={0,1,2,3,4,5,6,7,8,9,10,11};
#define undo(i) undo_[uo[i]]                         /* 0..nUndo-1 zum Zuruecknehmen, dahinter nRedo Schritte zum Wiederherstellen */
/* freier Inhalt, geleert. Was im Song, in der Zwischenablage oder in einem Undo-Schritt steckt, bleibt unangetastet. */
static int newTp(void){static u8 m[NTP+1];int i,k;
  for(;;){mset(m,0,sizeof m);if(tpHold>=0)m[tpHold]=1;
    for(i=0;i<song.np;i++)m[song.part[i].tp]=m[song.part[i].tp2]=1;for(i=0;i<pCn;i++)m[pC[i].tp]=m[pC[i].tp2]=1;
    for(k=0;k<nUndo+nRedo;k++){const Song*u=&undo(k).s;for(i=0;i<u->np;i++)m[u->part[i].tp]=m[u->part[i].tp2]=1;}
    for(i=0;i<NTP&&m[i];)i++;if(i<NTP)break;
    if(nUndo<2){status(TX("255 different part contents are the limit. Delete parts you no longer need","Mehr als 255 verschiedene Part-Inhalte gehen nicht. Bitte nicht mehr gebrauchte Parts löschen"));return NONE;}
    {u8 f=uo[0];for(k=1;k<NU;k++)uo[k-1]=uo[k];uo[NU-1]=f;nUndo--;}}                       /* den aeltesten Undo-Schritt opfern, nie den laufenden */
  mset(cells[i],0,sizeof cells[i]);return i;}
static void pushUndo(void){int i;nRedo=0;if(nUndo==NU){u8 f=uo[0];for(i=1;i<NU;i++)uo[i-1]=uo[i];uo[NU-1]=f;nUndo--;}undo(nUndo).tp=undo(nUndo).tpb=-1;mcpy(&undo(nUndo).s,&song,sizeof(Song));nUndo++;}
static int linked(int i){int k,g=song.part[i].grp;if(g)for(k=0;k<song.np;k++)if(k!=i&&song.part[k].grp==g)return 1;return 0;}
/* Part i (mit seinen verknuepften Kopien) bekommt einen neuen Inhalt, gleich dem alten */
static int fork(int i){int k,v,w=NONE,tp=song.part[i].tp,t2=song.part[i].tp2,g=song.part[i].grp;v=newTp();if(v==NONE)return 0;mcpy(cells[v],cells[tp],sizeof cells[v]);
  if(t2!=NONE){tpHold=v;w=newTp();tpHold=-1;if(w==NONE)return 0;mcpy(cells[w],cells[t2],sizeof cells[w]);}
  Disable();for(k=0;k<song.np;k++)if(k==i||(g&&song.part[k].grp==g&&song.part[k].tp==tp)){song.part[k].tp=v;song.part[k].tp2=w;}Enable();return 1;}
/* Vor jeder Aenderung am Inhalt von Part i: Undo-Schritt, und der Inhalt gehoert danach nur noch ihm. 0 = geht nicht */
static int edOwn(int i){int k,sh=0,tp=song.part[i].tp,g=song.part[i].grp;Undo*u;pushUndo();
  for(k=0;k<song.np&&!sh;k++)sh=k!=i&&song.part[k].tp==tp&&!(g&&song.part[k].grp==g);for(k=0;k<pCn&&!sh;k++)sh=pC[k].tp==tp;
  if(sh){if(!fork(i)){if(nUndo)nUndo--;return 0;}return 1;}                         /* der alte Inhalt bleibt im Undo-Schritt stehen */
  u=&undo(nUndo-1);u->tp=tp;mcpy(u->c,cells[tp],sizeof u->c);if((k=song.part[i].tp2)!=NONE){u->tpb=k;mcpy(u->cb,cells[k],sizeof u->cb);}return 1;}
/* ---- Auswahl von Parts: sel ist der aktive, dazu alle markierten, solange er selbst markiert ist ---- */
static int isSel(int i){return i==sel||(sel>=0&&song.part[i].mk&&song.part[sel].mk);}
static int pCnt(void){int i,n=0;for(i=0;i<song.np;i++)n+=isSel(i);return n;}
static void pOne(int i){int k;for(k=0;k<song.np;k++)song.part[k].mk=k==i;sel=i;}
static void pFix(void){if(sel<0||!song.part[sel].mk)pOne(sel);}
/* zweite Stimme eines Drum-Parts anlegen; Kopien behalten denselben Inhalt */
static int ensure2(int i){int v,k,tp=song.part[i].tp;if(song.part[i].tp2!=NONE)return 1;v=newTp();if(v==NONE)return 0;for(k=0;k<song.np;k++)if(song.part[k].tp==tp)song.part[k].tp2=v;return 1;}
static int newPartAt(int abs,int t){                                         /* neuer Part, der die Luecke um abs im 64er-Fenster fuellt */
  int lo=abs/ROWS*ROWS,hi=lo+ROWS,i,k,n;
  for(i=0;i<song.np;i++){Part*p=&song.part[i];if(p->trk!=t)continue;if(p->st+p->len<=abs){if(p->st+p->len>lo)lo=p->st+p->len;}else if(p->st>abs&&p->st<hi)hi=p->st;}
  k=newTp();if(k==NONE)return -1;
  Disable();n=addPart(lo,hi-lo,0,t,k,0);partsChanged();Enable();if(n<0)status(TX("Too many parts","Zu viele Parts"));return n;}
static s8 edTrn; static int edPart; static int recOn,recTp=-1,nCn; static int bkOn,bkP,bkR,bkR2,bkT,bkT2; static int modQ;      /* recTp: bei laufender Aufnahme schon gesicherter Inhalt */
static int insAt(int k,int t){if(k>=0&&song.part[k].ins)return song.part[k].ins;return song.tins[t];}        /* festes Instrument oder 0 */
static int partHere(void){int k;if(view&&sel>=0)return sel;findCell(pos*ROWS+row,trk,&k);return k;}
static int insNow(void){int k=sel;if(view!=2)findCell(pos*ROWS+row,trk,&k);k=insAt(k,trk);return k?k:curIns;}
static Cell*editCell(int abs,int t){int k;Cell*c=findCell(abs,t,&k);if(!c&&k<0){pushUndo();k=newPartAt(abs,mst(t));}else if(k>=0&&!(recOn&&song.part[k].tp==recTp)&&!edOwn(k))return 0;if(k<0||(slave(t)&&!ensure2(k)))return 0;
  {Part*p=&song.part[k];edPart=k;edTrn=p->trn;return &cells[slave(t)?p->tp2:p->tp][p->off+abs-p->st];}}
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
static int tTn(int n){return song.drum[mst(trk)]?n:trBy(n,song.ttrn[mst(trk)]);}                 /* so klingt die Note auf der gewaehlten Spur */
static int noteEnd(int r){int L=pLen();for(r++;r<L;r++)if(pCell(r)->note)break;return r;}


#define stdV cfg[12]                               /* Lautstaerke neuer Noten, 1..16 (16 = voll) */
static u8 sM[PROWS]; static int sFor=-1;          /* ausgewaehlte Noten je Zeile, Bit 1 = zweite Stimme */
/* ---------- Drumspuren ---------- */
static int selPad;
static int drumSel(void){return sel>=0&&song.drum[song.part[sel].trk];}
static int padOf(const Cell*c){int i,in=bI(c->ins);for(i=0;i<KIT;i++)if(song.kit[i].ins&&song.kit[i].ins==in&&song.kit[i].note==c->note)return i;
  for(i=0;i<KIT;i++)if(song.kit[i].ins&&song.kit[i].ins==in)return i;return -1;}
static int isHit(const Cell*c){return c&&c->note&&c->note!=NOTEOFF;}
static Cell*dCell(const Part*p,int v,int r){int t=v?p->tp2:p->tp;return t==NONE?0:&cells[t][p->off+r];}
static Cell*hitAt(const Part*p,int r,int pad){int v;for(v=0;v<2;v++){Cell*c=dCell(p,v,r);if(isHit(c)&&padOf(c)==pad)return c;}return 0;}
static void addPad(int in,int note){int i;in=bI(in);if(!in||in>=NINS)return;for(i=0;i<KIT;i++)if(song.kit[i].ins==in)return;for(i=0;i<KIT;i++)if(!song.kit[i].ins){song.kit[i].ins=in;song.kit[i].note=note;return;}}
/* Schlaege auf beide Stimmen verteilen: das haeufigste Sample (meist die HiHat) bekommt die zweite, damit es den Rest nicht abschneidet */
static void drumSpread(const Part*p){static u16 n[NINS];Cell*a=cells[p->tp],*b;int r,i,f=0,m=0;if(p->tp2==NONE||dV(p->trk)<2)return;b=cells[p->tp2];mset(n,0,sizeof n);
  for(r=0;r<PROWS;r++){if(isHit(a+r))n[bI(a[r].ins)]++;if(isHit(b+r))n[bI(b[r].ins)]++;}
  for(i=1;i<NINS;i++)if(n[i]){m++;if(!f||n[i]>n[f])f=i;}if(m<2)f=0;
  for(r=0;r<PROWS;r++){int x=isHit(a+r),y=isHit(b+r);if((x&&bI(a[r].ins)==f&&!(y&&bI(b[r].ins)==f))||(!x&&y&&bI(b[r].ins)!=f)){Cell c=a[r];a[r]=b[r];b[r]=c;}}}
/* Schlag setzen oder loeschen; 0 = kein Platz */
static int drumPut(int i,int r,int pad,int on){Part*p=&song.part[i];Cell*c=hitAt(p,r,pad),*a,*b;int v=dV(p->trk);
  if(!on){if(c){c->note=c->ins=c->vol=0;if(c->fx==14||c->fx==3)c->fx=c->par=0;}drumSpread(p);return 1;}
  if(c||!song.kit[pad].ins)return 1;a=dCell(p,0,r);b=dCell(p,1,r);
  if(v==1){if(isHit(b))mset(b,0,sizeof*b);c=a;}                  /* eine Stimme: der neue Schlag loest den alten ab */
  else c=!isHit(a)?a:!isHit(b)?b:0;
  if(!c)return 0;c->note=song.kit[pad].note;c->ins=song.kit[pad].ins;c->vol=stdV>=16?0:stdV;drumSpread(p);return 1;}
/* Zelle fuer die Werteleiste */
static Cell*lCell(int r){static Cell z;Part*p=&song.part[sel];Cell*c;if(!song.drum[p->trk])return pCell(r);
  if(view==2)c=hitAt(p,r,selPad);else{c=dCell(p,0,r);if(!isHit(c))c=dCell(p,1,r);}if(isHit(c))return c;mset(&z,0,sizeof z);return &z;}
static int trkFree(int t){int i;if(t<0||t>=NT||song.drum[t]||slave(t))return 0;for(i=0;i<song.np;i++)if(song.part[i].trk==t)return 0;return 1;}
static int pairFree(int t){int i;if(t+1>=NT){status(TX("There is no room for a second track after the last one","Hinter der letzten Spur ist kein Platz für eine zweite"));return 0;}if(trkFree(t+1))return 1;if(song.drum[t+1]){status(TX("The next track is already a drum track","Dahinter liegt schon eine Drumspur"));return 0;}
  for(i=0;i<NT;i++)if(i!=t&&trkFree(i))return 1;status(TX("No free track left for this","Dafür ist keine Spur mehr frei"));return 0;}
/* n = 0 normale Spur, 1 oder 2 Stimmen. Noten bleiben erhalten. */
static void setDrum(int t,int n){int o=song.drum[t],i,k,r,np=song.np;
  if(o==n||slave(t))return;if(n==2&&!pairFree(t))return;stopPlay();Disable();
  if(n==2&&!trkFree(t+1)){for(k=0;k==t||!trkFree(k);)k++;for(i=0;i<np;i++)if(song.part[i].trk==t+1)song.part[i].trk=k;song.tins[k]=song.tins[t+1];song.dly[k]=song.dly[t+1];song.mix[k]=song.mix[t+1];song.tflt[k]=song.tflt[t+1];song.pump[k]=song.pump[t+1];song.ttrn[k]=song.ttrn[t+1];song.toff[k]=song.toff[t+1];song.tfx[k]=song.tfx[t+1];}
  if(n==2){song.tins[t+1]=0;song.dly[t+1].on=0;}
  if(!o){                                                        /* Noten behalten ihr Instrument, der Inhalt wird dafuer eigenstaendig */
    for(i=0;i<np;i++){Part*p=&song.part[i];int e;if(p->trk!=t)continue;
      for(k=0;k<np;k++)if(song.part[k].tp==p->tp&&(song.part[k].trk!=t||song.part[k].ins!=p->ins||song.part[k].trn!=p->trn))break;
      if(k<np){int v=newTp();if(v==NONE){Enable();return;}mcpy(cells[v],cells[p->tp],sizeof cells[v]);p->tp=v;}
      e=insAt(i,t);k=p->tp;for(r=0;r<PROWS;r++){Cell*c=&cells[k][r];if(c->note==NOTEOFF){c->note=0;continue;}if(c->note){if(e&&(bI(c->ins)!=e||!ins[c->ins].len))c->ins=e;c->note=trBy(c->note,p->trn);}}
      for(k=0;k<np;k++)if(k!=i&&song.part[k].tp==p->tp&&song.part[k].trk==t){song.part[k].ins=song.part[k].trn=0;}
      p->ins=p->trn=0;}
    if(o==0)song.tins[t]=0;}
  song.drum[t]=n;partsChanged();
  if(!o){for(i=0;i<np;i++){Part*p=&song.part[i];if(p->trk==t)for(r=0;r<PROWS;r++)if(isHit(&cells[p->tp][r]))addPad(cells[p->tp][r].ins,cells[p->tp][r].note);}
    for(i=0;i<KIT&&!song.kit[i].ins;)i++;if(i==KIT)for(i=1;i<NINS;i++)if(ins[i].len)addPad(i,25);}
  if(n==2)for(i=0;i<np;i++)if(song.part[i].trk==t&&ensure2(i))drumSpread(&song.part[i]);
  if(!n)for(i=0;i<np;i++){Part*p=&song.part[i];if(p->trk!=t||p->tp2==NONE)continue;       /* zweite Stimme als eigene Parts ablegen bzw. einmischen */
      if(o==2&&t+1<TRACKS){k=addPart(p->st,p->len,p->off,t+1,p->tp2,p->trn);if(k>=0)mcpy(song.part[k].name,p->name,PNAME);}
      else for(r=0;r<PROWS;r++)if(!isHit(&cells[p->tp][r])&&isHit(&cells[p->tp2][r]))cells[p->tp][r]=cells[p->tp2][r];
      p->tp2=NONE;}
  nUndo=nRedo=0;apply(-1,0);status(n==2?TX("Drum track using two tracks","Drumspur mit zwei Spuren"):n?TX("Drum track using one track","Drumspur mit einer Spur"):TX("Normal track again","Wieder eine normale Spur"));}
static int padDup(int i,int in,int note){int k;for(k=0;k<KIT;k++)if(k!=i&&song.kit[k].ins==in&&song.kit[k].note==note)return 1;return 0;}
/* alle Schlaege einer Zeile des Drum-Editors auf ein anderes Sample umstellen; in=0 loescht sie */
static void setPad(int i,int in,int note){int k,r,v,oi=song.kit[i].ins,on=song.kit[i].note;if(oi==in&&on==note)return;
  Disable();if(oi)for(k=0;k<song.np;k++){Part*p=&song.part[k];if(song.drum[p->trk])for(v=0;v<2;v++){int t=v?p->tp2:p->tp;if(t!=NONE)for(r=0;r<PROWS;r++){Cell*c=&cells[t][r];
      if(isHit(c)&&bI(c->ins)==oi&&c->note==on){if(in){c->ins=(in==oi?c->ins:in)|128;c->note=note;}else c->note=c->ins=c->vol=0;}}}}
  for(k=0;k<song.np;k++){Part*p=&song.part[k];if(song.drum[p->trk])for(v=0;v<2;v++){int t=v?p->tp2:p->tp;if(t!=NONE)for(r=0;r<PROWS;r++)cells[t][r].ins&=127;}}
  song.kit[i].ins=in;song.kit[i].note=note;nUndo=nRedo=0;Enable();dirty=1;}

/* ---------- Werte je Zeile ---------- */
typedef struct {const char*l;u8 fx;s8 lo,hi;u8 note;} Lane;      /* note: nur auf Zeilen mit Note */
#define NL 9
static const Lane lanes[NL]={{T2("Volume","Lautstärke"),0,1,16,1},{T2("Pitch","Tonhöhe"),0,1,NOTEMAX,1},{"Instrument",0,1,31,1},{T2("Fine tune (E)","Feinstimmung (E)"),14,-64,63,1},{T2("Slide (3)","Gleiten (3)"),3,1,64,1},
 {T2("Vibrato speed (4)","Vibrato-Tempo (4)"),4,1,15,0},{T2("Vibrato depth (4)","Vibrato-Tiefe (4)"),4,1,15,0},{T2("Fade in/out (A)","Ein/Ausblenden (A)"),10,-15,15,0},{T2("Volume effect (C)","Lautst.-Effekt (C)"),12,0,64,0}};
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
static const u16 mixP[4]={322,202,161,124}; static u8 cfg[16]={'S','V',0,1,0,0,3,32,2,88,0,0,11,0};   /* Farbschema, Mischrate, 1 = Chipsatz statt RTG, Spaltenbreite/2, Breite, Hoehe (800x600), Spurhoehe (0 = passend) */
static void setMacro(int i){static u8 m[MSTEPS*4];insCh[i]=1;mset(m,0,sizeof m);genMacro(i,(u32)ins[i].data,(u32)pool,m);Disable();mcpy(macros[i],m,sizeof m);Enable();}
static void stopPlay(void){Disable();playing=0;playerReset();Enable();drawTrans();}
static void startPlay(int m,int r){int a=pos*ROWS+r;if(a>=song.rows)a=0;Disable();playing=0;playerReset();plLo=0;plHi=song.rows;if(m==2){plLo=pos*ROWS;plHi=mn64(plLo+ROWS,song.rows);}plAbs=a;plTick=0;playing=m;Enable();drawTrans();}
static void audition(const Cell*c){u8 b[16];int n=rowCmds(c,trk,b,0),k;Disable();for(k=0;k<n;k++)patCmd(b+k*4);Enable();}
#include "hear.c"
static void insQuiet(int i){Ins*q=&ins[i];int v;Disable();for(v=0;v<NT;v++)if(vo[v].mac==macros[i]||q->own){vo[v].state=0;vo[v].dmaW=-1;vo[v].vol=0;vo[v].eFlag=0;vo[v].abC=0;hwOff(1<<v);hwStart(v,emptySample);hwLen(v,1);}offLater=0;Enable();}
static void freeSample(int i){Ins*q=&ins[i];s8*d=q->data;u32 n=q->len;insQuiet(i);sid[i].on=0;q->data=0;q->len=q->ls=q->ll=0;if(q->pool)q->own=q->pool=0;setMacro(i);if(d)FreeMem(d,n);}
static void freePool(void){if(pool)FreeMem(pool,poolLen);pool=0;poolLen=0;}
static void setMute(void){int t,m=uSolo?~uSolo&((1<<NT)-1):uMute,neu=m&~mute;mute=m;Disable();for(t=0;t<NT;t++)if(neu&(1<<t)){vo[t].state=0;vo[t].dmaW=-1;vo[t].vol=0;vo[t].eFlag=0;}Enable();}
static void fresh(void){Disable();mixMode();Enable();ledSet();mute=uMute=uSolo=0;nUndo=nRedo=0;lpOn=lpA=lpB=0;pCn=nCn=bkOn=0;recTp=-1;pos=row=trk=fld=arX=curAbs=rr=0;sel=-1;curIns=1;dirty=0;}
static void smpKeep(int ok);
static void edFree(void);
static void newSong(void){int i;smpKeep(1);edFree();stopPlay();for(i=0;i<NINS;i++)if(ins[i].data){FreeMem(ins[i].data,ins[i].len);ins[i].data=0;}
  freePool();insClear();Disable();songClear();song.bpm=120;song.pend=1;Enable();fresh();for(i=0;i<NINS;i++)setMacro(i);hasFile=0;}
static void useRate(void){int i;Disable();mper=mixP[cfg[3]];for(i=0;i<5;i++)if(mv[i].per)mv[i].inc=((u32)mper<<16)/(u32)mv[i].per;if(MIX)CUSTOM[0xd6/2]=mper;Enable();}

/* ---------- Parts ---------- */
static void chQuiet(void);
static void swapB(void*a,void*b,int n){u32*x=(u32*)a,*y=(u32*)b;for(n>>=2;n>0;n--){u32 t=*x;*x++=*y;*y++=t;}}
static void undoSwap(int k){Undo*u=&undo(k);int i;char*a=(char*)&song,*b=(char*)&u->s;swapB(a,b,sizeof(Song)&~3);for(i=sizeof(Song)&~3;i<(int)sizeof(Song);i++){char t=a[i];a[i]=b[i];b[i]=t;}
  if(u->tp>=0)swapB(cells[u->tp],u->c,sizeof u->c);if(u->tpb>=0)swapB(cells[u->tpb],u->cb,sizeof u->cb);}
/* einen Schritt zurueck (redo=0) oder wieder vor: Song und Undo-Schritt tauschen die Plaetze */
static void popUndo(int redo){u8 oc[4];char nm[24];int k,m=song.mode,st=-1,sk=0,sa=0,i,b=0,w;if(sel>=0){st=song.part[sel].tp;sk=song.part[sel].trk;sa=song.part[sel].st;}
  if(redo?!nRedo:!nUndo){status(redo?TX("Nothing to redo","Nichts zum Wiederherstellen"):TX("Nothing to undo","Nichts zum Zurückholen"));return;}
  mcpy(oc,song.ch,4);mcpy(nm,song.name,24);Disable();if(redo){undoSwap(nUndo);nUndo++;nRedo--;}else{nUndo--;nRedo++;undoSwap(nUndo);}song.mode=m;mcpy(song.name,nm,24);partsChanged();for(i=0;i<4;i++)if(song.ch[i]!=oc[i])break;if(i<4)chQuiet();ledSet();
  if(playing==1)plHi=song.rows;if(plAbs>=plHi)plAbs=plLo;Enable();
  sel=-1;                                        /* die Auswahl von damals, sonst der Part, der dem jetzigen am naechsten kommt */
  for(k=1;k>=0&&sel<0;k--)for(b=i=0;i<song.np;i++){Part*p=&song.part[i];if(k&&!p->mk)continue;w=k+4*(p->tp==st)+2*(p->trk==sk)+(p->st==sa);if((k||(st>=0&&w>2))&&w>b){b=w;sel=i;}}if(sel<0||!song.part[sel].mk)pOne(sel);if(sel>=0)trk=song.part[sel].trk;
  if(view==2&&sel<0)view=1;if(pos>=npos())pos=npos()-1;if(row>=winLen())row=0;if(rr>=pLen())rr=0;dirty=1;drawView();drawInfo();drawTrans();status(redo?TX("Redone","Wiederhergestellt"):TX("Undone","Zurückgeholt"));}
/* etwas ging mittendrin nicht: still auf den Stand vor pushUndo zurueck */
static void undoDrop(void){if(nUndo){nUndo--;undoSwap(nUndo);}}
/* Platz am Anfang: so viele Zeilen lassen sich vor den Inhalt eines Parts schieben */
static int headRoom(const Part*p){int i,e=tpLen(p->tp);if(p->tp2!=NONE&&tpLen(p->tp2)>e)e=tpLen(p->tp2);for(i=0;i<song.np;i++){Part*q=&song.part[i];if(q->tp==p->tp&&(q==p||(q->grp&&q->grp==p->grp))&&q->off+q->len>e)e=q->off+q->len;}return PROWS-e;}
static void sizePart(int i,int st,int len){Part*p=&song.part[i];int o=song.rows,k,d;if(st==p->st&&len==p->len)return;d=p->st-st-p->off;if(d>0){if(!edOwn(i))return;}else pushUndo();Disable();
  if(d>0){int v;for(v=0;v<2;v++)if(!v||p->tp2!=NONE){Cell*c=cells[v?p->tp2:p->tp];for(k=PROWS-1;k>=d;k--)c[k]=c[k-d];mset(c,0,d*sizeof(Cell));}for(k=0;k<song.np;k++)if(song.part[k].tp==p->tp)song.part[k].off+=d;}   /* nach links verlaengern: Inhalt nach hinten */
  p->off+=st-p->st;p->st=st;p->len=len;grow(st+len);apply(o!=song.rows?-1:p->trk,p->trk);status(TX("Part length changed","Part-Länge geändert"));}
static void freshPart(int abs,int t){int i,k,hi=abs+ROWS,o=song.rows;t=mst(t);
  for(i=0;i<song.np;i++){Part*p=&song.part[i];if(p->trk==t&&p->st>abs&&p->st<hi)hi=p->st;}
  if(hi>MAXROWS)hi=MAXROWS;if(hi<=abs)return;pushUndo();k=newTp();if(k==NONE)return;Disable();i=addPart(abs,hi-abs,0,t,k,0);if(i<0){Enable();status(TX("Too many parts","Zu viele Parts"));return;}
  sel=i;grow(hi);apply(o!=song.rows?-1:t,t);}
static void setTrn(int v){Part*p=&song.part[sel];v=clampi(v,-36,36);if(v==p->trn)return;pushUndo();Disable();p->trn=v;apply(p->trk,p->trk);}
static void splitAt(int i,int a){Part*p=&song.part[i];int v=a-p->st,k,t=p->trk;if(v<=0||v>=p->len||song.np>=NPART)return;pushUndo();Disable();{Part q=*p;p->len=v;k=addPart(a,q.len-v,q.off+v,q.trk,q.tp,q.trn);likePart(k,&q);pOne(k);}trk=t;apply(t,t);status(TX("Part cut","Part geschnitten"));}
/* Kleber: Part mit dem naechsten auf derselben Spur verbinden, Luecken bleiben leer */
static void gluePart(int i){Part a=song.part[i],b;int k,j=-1,n,r,v,v2=NONE;
  for(k=0;k<song.np;k++)if(k!=i&&song.part[k].trk==a.trk&&song.part[k].st>=a.st&&(j<0||song.part[k].st<song.part[j].st))j=k;
  if(j<0){status(TX("There is no later part on this track","Dahinter liegt kein Part mehr auf dieser Spur"));return;}
  b=song.part[j];n=b.st+b.len-a.st;if(n<a.len)n=a.len;if(n>PROWS){status(TX("Together they would exceed 256 rows","Zusammen wären das mehr als 256 Zeilen"));return;}
  pushUndo();v=newTp();if(v==NONE)return;
  if(a.tp2!=NONE||b.tp2!=NONE){tpHold=v;v2=newTp();tpHold=-1;if(v2==NONE)return;}
  Disable();for(r=0;v2!=NONE&&r<a.len+b.len;r++){if(r<a.len){if(a.tp2!=NONE)cells[v2][r]=cells[a.tp2][a.off+r];}else if(b.tp2!=NONE){Cell c=cells[b.tp2][b.off+r-a.len];int at=b.st-a.st+r-a.len;if(at<PROWS&&cellFull(&c))cells[v2][at]=c;}}
  for(r=0;r<a.len;r++){cells[v][r]=cells[a.tp][a.off+r];cells[v][r].note=trBy(cells[v][r].note,a.trn);}
  for(r=0;r<b.len;r++){Cell c=cells[b.tp][b.off+r];int at=b.st-a.st+r;if(at<PROWS&&cellFull(&c)){c.note=trBy(c.note,b.trn);cells[v][at]=c;}}
  if(i>j){delPart(i);delPart(j);}else{delPart(j);delPart(i);}
  k=addPart(a.st,n,0,a.trk,v,0);likePart(k,&a);song.part[k].tp2=v2;if(!a.name[0])mcpy(song.part[k].name,b.name,PNAME);sel=k;trk=a.trk;grow(a.st+n);apply(-1,0);
  status(a.ins!=b.ins?TX("Joined, the first part's instrument is used","Verbunden, es gilt das Instrument des ersten Parts"):TX("Parts joined","Parts verbunden"));}
enum {B_NEW,B_SPLIT,B_ALONE,B_DUP,B_INSPOS,B_DELPOS};
static void partOp(int i){
  Part*p=sel>=0?&song.part[sel]:0;int v,k,t,o=song.rows;
  if(!p&&(i==B_SPLIT||i==B_ALONE)){status(TX("Click a part first","Erst einen Part anklicken"));return;}
  switch(i){
  case B_NEW:freshPart(curAbs,trk);return;
  case B_SPLIT:{int n=song.np,c=0,at=curAbs;for(k=0;k<n;k++)if(isSel(k)&&song.part[k].st<at&&song.part[k].st+song.part[k].len>at)c++;if(!c){status(TX("The cursor is not inside a selected part. Click the ruler to place it","Der Cursor steht nicht in einem ausgewählten Part. Ein Klick ins Lineal setzt ihn"));return;}if(n+c>NPART)return;
    pFix();pushUndo();Disable();for(k=0;k<n;k++){Part*z=&song.part[k],q=*z;if(!isSel(k)||q.st>=at||q.st+q.len<=at)continue;z->len=at-q.st;v=addPart(at,q.len-z->len,q.off+z->len,q.trk,q.tp,q.trn);likePart(v,&q);song.part[v].mk=1;}apply(-1,0);status(TX("Cut at the cursor","Am Cursor geteilt"));}return;
  case B_ALONE:pushUndo();for(k=0;k<song.np;k++)if(isSel(k))song.part[k].grp=0;Disable();apply(-1,0);status(TX("These are independent parts now","Das sind jetzt eigenständige Parts"));return;
  case B_DUP:case B_INSPOS:if(song.rows+ROWS>MAXROWS){status(TX("Maximum length reached","Maximale Länge erreicht"));return;}
    {int at=(pos+(i==B_DUP))*ROWS,n=song.np;pushUndo();Disable();for(k=0;k<n;k++)if(song.part[k].st>=at)song.part[k].st=mn64(song.part[k].st+ROWS,MAXROWS-song.part[k].len);
      if(i==B_DUP)for(k=0;k<n;k++){Part q=song.part[k];if(q.st>=pos*ROWS&&q.st<at){int z=addPart(q.st+ROWS,q.len,q.off,q.trk,q.tp,q.trn);if(z>=0)likePart(z,&q);}}
      song.rows=mn64(song.rows+ROWS,MAXROWS);apply(-1,0);status(i==B_DUP?TX("Position duplicated","Position verdoppelt"):TX("Empty position inserted","Leere Position eingefügt"));}return;
  case B_DELPOS:if(npos()<2)return;pushUndo();Disable();for(k=song.np-1;k>=0;k--){Part*q=&song.part[k];if(q->st>=(pos+1)*ROWS)q->st-=ROWS;else if(q->st>=pos*ROWS)delPart(k);}
    song.rows-=ROWS;if(song.rows<ROWS)song.rows=ROWS;sel=-1;if(pos>=npos())pos=npos()-1;if(plAbs>=song.rows)plAbs=0;apply(-1,0);status(TX("Position deleted","Position gelöscht"));return;
  }
}
