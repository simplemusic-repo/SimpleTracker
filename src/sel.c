/* ---------- Auswahl im Noten- und Drum-Editor ----------
   Zwei Arbeitsweisen: Stift (tool 3) setzt Noten, die normale Maus (tool 0) waehlt aus und verschiebt. Taste A schaltet um, 1 und 8 waehlen direkt (wie Cubase). */
static int mQ,mqX,mqY,mqX2,mqY2,mqOn,edT;
static int nDr(void){return tool==3||(drumSel()&&tool);}             /* Stift aktiv? Schere und Kleber gibt es bei Drums nicht */
static Cell*sCell(int r,int v){Cell*c;if(r<0||r>=pLen())return 0;if(!drumSel())return v||!isHit(pCell(r))?0:pCell(r);c=dCell(&song.part[sel],v,r);return isHit(c)?c:0;}
static int selCnt(void){int r,v,n=0;if(sFor!=sel||sel<0||view!=2){mset(sM,0,sizeof sM);sFor=sel;return 0;}
  for(r=0;r<PROWS;r++)for(v=0;v<2;v++)if(sM[r]>>v&1){if(sCell(r,v))n++;else sM[r]&=~(1<<v);}return n;}
static void selShow(void){rollAll();drawVals();to(MAIN);}
static int selClr(void){int n=selCnt();mset(sM,0,sizeof sM);sFor=sel;return n;}
static void selMsg(void){int n=selCnt();char b[90],*p=b;if(!n){status("");return;}p=add(p,num(n));add(p,n==1?TX(" note selected. Right-click for volume, chord and effects"," Note gewählt. Rechtsklick für Lautstärke, Akkord und Effekte"):TX(" notes selected. Right-click for volume, chord and effects"," Noten gewählt. Rechtsklick für Lautstärke, Akkord und Effekte"));status(b);}
static void selAll(void){int r,v;sFor=sel;for(r=0;r<PROWS;r++)for(sM[r]=0,v=0;v<2;v++)if(sCell(r,v))sM[r]|=1<<v;selShow();selMsg();}
/* Rahmen */
static void mqXor(void){int a=mqX<mqX2?mqX:mqX2,b=mqX<mqX2?mqX2:mqX,c=mqY<mqY2?mqY:mqY2,d=mqY<mqY2?mqY2:mqY,L=view==1?TX0:NX,T=view==1?AY:NTY,R=view==1?VW-1:NX+EV*RW-1,B=view==1?AY+NT*LH-1:NTY+RN*RH-1;if(a<L)a=L;if(b>R)b=R;if(c<T)c=T;if(d>B)d=B;if(b-a<2||d-c<2)return;
  to(VIEW);xorr(a,c,b-a+1,1);xorr(a,d,b-a+1,1);xorr(a,c+1,1,d-c-1);xorr(b,c+1,1,d-c-1);}
static void mqHide(void){if(mqOn)mqXor();mqOn=0;}
static void mqStart(int x,int y){mqX=mqX2=x;mqY=mqY2=y;mqOn=0;dragN=7;dnTp=sel;}
static void mqDrag(int x,int y){static int w;int o=rX;
  if(view==1){if((x<TX0-4&&arX)||x>=VW-2){if(++w>4){w=0;o=arX;mqHide();arScroll(arX+(x<TX0?-8:8)*(zoom>2?1:4));mqX-=(arX-o)*zoom;}}x=clampi(x,TX0,VW-1);y=clampi(y,AY,AY+NT*LH-1);}
  else{if((x<NX-4||x>=NX+EV*RW+4)&&pLen()>EV&&++w>4){w=0;mqHide();rScroll(rX+(x<NX?-4:4));mqX-=(rX-o)*RW;}
  if(!drumSel()&&(y<NTY-2||y>=NTY+RN*RH+2)&&++w>3){w=0;o=rollLo;mqHide();rollMove(y<NTY?1:-1);mqY+=(rollLo-o)*RH;}
  x=clampi(x,NX,NX+EV*RW-1);y=clampi(y,NTY,NTY+RN*RH-1);}
  if(mqOn&&x==mqX2&&y==mqY2)return;if(!mqOn&&x-mqX<4&&mqX-x<4&&y-mqY<4&&mqY-y<4)return;mqHide();mqX2=x;mqY2=y;mqXor();mqOn=1;}
static int fdiv(int a,int b){return a>=0?a/b:-((b-1-a)/b);}
static void mqEnd(void){int a,b,c,d,r,v,on=mqOn;mqHide();if(!on){if(selClr())selShow();rr=clampi(nSnap(rX+fdiv(mqX-NX,RW)),0,pLen()-1);rollCur();drawPos();status(tool==3?"":TX("Double-click sets a note, A switches to the pencil","Doppelklick setzt eine Note, A schaltet auf den Stift"));return;}
  a=rX+fdiv((mqX<mqX2?mqX:mqX2)-NX,RW);b=rX+fdiv((mqX<mqX2?mqX2:mqX)-NX,RW);c=fdiv((mqY<mqY2?mqY:mqY2)-NTY,RH);d=fdiv((mqY<mqY2?mqY2:mqY)-NTY,RH);
  if(!(mQ&3&&tool!=3))selClr();else selCnt();
  for(r=0;r<pLen();r++)for(v=0;v<2;v++){Cell*q=sCell(r,v);int k;if(!q)continue;if(drumSel()){k=padOf(q);if(r<a||r>b)continue;}else{k=rollLo+RN-1-trNote(q->note);if(r>b||noteEnd(r)<=a)continue;}if(k>=c&&k<=d)sM[r]|=1<<v;}
  selShow();selMsg();}
/* verschieben: Noten aus dem Part nehmen und versetzt wieder einsetzen */
typedef struct {s16 r,len,vl,fl;u8 n;Cell c;} SelN;            /* len: Laenge, wenn ein Noten-Ende gesetzt ist; vl: sichtbare Laenge, 0 = bis zum Ende des Parts; fl: dasselbe in Zeilen */
static SelN gL[PROWS*2]; static Cell gB[2][PROWS],gO[2][PROWS]; static int gN,gR,gK,gDr,gDn,gC,gDc,gArm,gPx,gPy,gSk,gSv,gLn,gLd;     /* gB: Part ohne die gezogenen Noten, gO: mit ihnen (zum Kopieren) */
static void gPut(int v){Part*p=&song.part[sel];int t=v?p->tp2:p->tp;if(t!=NONE)mcpy(cells[t],(gC?gO:gB)[v],sizeof gB[0]);}
static void gSave(Cell(*b)[PROWS]){Part*p=&song.part[sel];int v;for(v=0;v<2;v++){int t=v?p->tp2:p->tp;if(t!=NONE)mcpy(b[v],cells[t],sizeof b[0]);}}
static void gSnap(void){gSave(gB);gSave(gO);}
/* Noten-Enden unter einer Note wegnehmen, die darueber hinweg klingt */
static void offClr(int r,int len){int k,L=pLen();for(k=r+1;k<L&&(!len||k<r+len)&&(!pCell(k)->note||pCell(k)->note==NOTEOFF);k++)if(pCell(k)->note)noNote(pCell(k));}
static void gMove(int dr,int dn){int i,k,r,L=pLen(),dm=drumSel();Part*p=&song.part[sel];
  for(i=0;i<gN;i++){if(gL[i].r+dr<0)dr=-gL[i].r;if(gL[i].r+dr>=L)dr=L-1-gL[i].r;if(dm){if(gL[i].n+dn<0)dn=-gL[i].n;if(gL[i].n+dn>=KIT)dn=KIT-1-gL[i].n;}else{if(gL[i].n+dn<1)dn=1-gL[i].n;if(gL[i].n+dn>NOTEMAX)dn=NOTEMAX-gL[i].n;}}
  if(dm)for(i=0;i<gN;i++)if(!song.kit[gL[i].n+dn].ins){dn=gDn;break;}
  if(dr==gDr&&dn==gDn&&gC==gDc)return;gDr=dr;gDn=dn;gDc=gC;Disable();gPut(0);if(dm)gPut(1);mset(sM,0,sizeof sM);
  for(i=0;i<gN;i++){SelN*s=&gL[i];r=s->r+dr;
    if(dm){Cell*a=dCell(p,0,r),*b=dCell(p,1,r),*h=hitAt(p,r,s->n+dn);if(dV(p->trk)<2&&b)mset(b,0,sizeof*b);a=!isHit(a)||!b||dV(p->trk)<2?a:!isHit(b)?b:0;if(h)a=h;if(!a)continue;                  /* derselbe Schlag liegt schon dort: ersetzen */k=s->n+dn;*a=s->c;a->note=song.kit[k].note;if(dn)a->ins=song.kit[k].ins;}
    else{dnM=s->c;dnM.note=unTrn(s->n+dn,pTrn());putNote(pCell(r));}}
  if(dm)drumSpread(p);
  for(i=0;i<gN;i++){SelN*s=&gL[i];int len=gC?s->vl:s->len;r=s->r+dr;if(dm){Cell*q=hitAt(p,r,s->n+dn);if(q)sM[r]|=q==dCell(p,1,r)?2:1;}
    else{sM[r]|=1;offClr(r,len);if(len&&r+len<L){int e=noteEnd(r);Cell*c=pCell(r+len);if(e>r+len&&!c->note){noNote(c);c->note=NOTEOFF;}}}}
  Enable();dirty=1;rollAll();drawVals();}
/* gewaehlte Noten in eine Liste, mit cut werden sie dabei aus dem Part genommen */
static int gGet(SelN*o,int cut){int k,v,e,n=0;selCnt();for(k=0;k<pLen();k++)for(v=0;v<2;v++)if(sM[k]>>v&1){Cell*c=sCell(k,v);SelN*s=&o[n];int q;if(!c)continue;q=drumSel()?padOf(c):trNote(c->note);if(q<0)continue;n++;s->r=k;s->c=*c;s->n=q;s->len=s->vl=0;s->fl=pLen()-k;
      if(!drumSel()){e=noteEnd(k);s->fl=e-k;if(e<pLen()){s->vl=e-k;if(pCell(e)->note==NOTEOFF)s->len=e-k;}}}
  if(cut)for(k=0;k<pLen();k++)for(v=0;v<2;v++)if(sM[k]>>v&1){Cell*c=sCell(k,v);if(!c||(drumSel()&&padOf(c)<0))continue;if(!drumSel()){e=noteEnd(k);if(e<pLen()&&pCell(e)->note==NOTEOFF)noNote(pCell(e));}noNote(c);}
  return n;}
static int gBegin(void){if(!edOwn(sel))return 0;gSave(gO);Disable();gN=gGet(gL,1);gSave(gB);Enable();gDr=999;gDn=0;gDc=-1;return gN;}
/* erst bei der ersten Bewegung greift es wirklich zu, ein einfacher Klick aendert nichts. ln = rechte Kante (Laenge) */
static void gStart(int r,int n,int x,int y,int ln){gArm=1;gR=r;gK=n;gPx=x;gPy=y;gLn=ln;gLd=-999;dragN=8;dnTp=sel;}
static void selDel(void){int r,v;Part*p=&song.part[sel];if(!selCnt()||!edOwn(sel))return;Disable();
  for(r=0;r<pLen();r++)for(v=0;v<2;v++)if(sM[r]>>v&1){Cell*c=sCell(r,v);if(!c)continue;if(!drumSel()){int e=noteEnd(r);if(e<pLen()&&pCell(e)->note==NOTEOFF)noNote(pCell(e));}noNote(c);}
  if(drumSel())drumSpread(p);Enable();selClr();dirty=1;selShow();status(TX("Notes deleted","Noten gelöscht"));}
/* Lautstaerke: intern 16 Stufen wie TFMX, gezeigt auf der Skala bis 127 */
static int vNum(int c){return !c||c>=16?127:(c-1)*8;}
static int vCode(int v){v=(clampi(v,0,127)+4)/8;return v>=15?0:v+1;}
static int nV(void){return stdV>=16?0:stdV;}
static void selVol(int set,int v){int r,k,n=0;if(!selCnt())return;if(!edOwn(sel))return;Disable();
  for(r=0;r<pLen();r++)for(k=0;k<2;k++)if(sM[r]>>k&1){Cell*c=sCell(r,k);int x;if(!c)continue;x=set?v:clampi((c->vol?c->vol:16)+v,1,16);c->vol=x>=16?0:x;n=c->vol;}
  Enable();dirty=1;lane=0;selShow();{char b[40],*p=b;p=add(p,TX("Volume ","Lautstärke "));if(set)add(p,num(vNum(n)));else add(p,v>0?TX("raised","erhöht"):TX("lowered","verringert"));status(b);}}
static int baseIns(const Cell*c){int e=drumSel()?0:insAt(sel,song.part[sel].trk);return e?e:bI(c->ins);}
/* Filter (0), Effekt (1) oder Akkord (2) der gewaehlten Noten; die anderen beiden bleiben, wie sie sind */
static void selVar(int what,int v){int r,k,s=0,id;if(!selCnt())return;if(what==2&&drumSel()){status(TX("Chords are for notes, not for drums","Akkorde gibt es für Noten, nicht für Drums"));return;}if(!edOwn(sel))return;if(v)status(TX("Calculating the sound...","Rechne den Klang..."));
  for(r=0;r<pLen();r++)for(k=0;k<2;k++)if(sM[r]>>k&1){Cell*c=sCell(r,k);Rec q;int b;if(!c)continue;b=baseIns(c);q=rec[c->ins<NINS&&vB[c->ins]==b?vT[c->ins]:0];if(what==0)q.f=v;else if(what==1)q.x=v;else q.c=v;
      id=recGet(q.f,q.x,q.c,1);if(id<0){status(TX("Too many different sound variants in this song","Zu viele verschiedene Klangvarianten in diesem Song"));goto end;}if(id){s=varMake(b,id);if(!s)goto end;c->ins=s;}else c->ins=b;}
  {const char*t=v?what==0?ftN[v]:what==1?fxN[v]:v>=32?TX("Own chord","Eigener Akkord"):chN[v]:what==0?ftN[0]:what==1?fxN[0]:chN[0];if(s&&v)varMsg(t,s);else status(t);}
  if(!playing)for(r=0;r<pLen();r++)if(sM[r]){Cell*c=sCell(r,sM[r]&1?0:1);if(c)hear(drumSel()?c->note:tTn(trNote(c->note)),c->ins);break;}
end:dirty=1;selShow();if(wn[LST].w)drawLst();to(MAIN);}
static void selFilt(int t){selVar(0,t);}
/* ---- eigener Akkord: Tasten auf der Klaviatur halten, beim Loslassen gilt er ---- */
static int chCap; static u8 chHeld[8]; static u32 chSet; static int chLow;
static void chStart(void){if(!selCnt()){status(TX("Select notes first","Erst Noten auswählen"));return;}if(playing)stopPlay();chCap=1;chSet=0;chLow=0;mset(chHeld,0,sizeof chHeld);status(TX("Hold the chord on the keyboard, release to use it. Esc cancels","Akkord auf der Klaviatur halten, beim Loslassen gilt er. Esc bricht ab"));}
static void chDone(void){u32 m=chSet;int i,n=0,c=-1,u;chCap=0;for(i=0;i<25;i++)n+=m>>i&1;if(n<2){status(TX("A chord needs at least two notes","Ein Akkord braucht mindestens zwei Töne"));return;}
  for(i=1;i<NCHD;i++)if(chM[i]==m)c=i;for(i=0;i<NOWN&&c<0;i++)if(chMask(32+i)==m)c=32+i;
  for(i=0;i<NOWN&&c<0;i++){for(u=1;u<NINS;u++)if(vB[u]&&rec[vT[u]].c==32+i)break;if(u==NINS)c=32+i;}              /* freier Platz: nirgends mehr benutzt */
  if(c<0){status(TX("All 12 places for own chords are in use. Remove one from its notes first","Alle 12 Plätze für eigene Akkorde sind belegt. Erst einen von seinen Noten entfernen"));return;}
  if(c>=32){m>>=1;song.chd[c-32][0]=m>>16;song.chd[c-32][1]=m>>8;song.chd[c-32][2]=m;}selVar(2,c);}
static int chKey(int k){int i,n;if(!chCap)return 0;if(k==0x45){chCap=0;status(TX("Chord cancelled","Akkord abgebrochen"));return 1;}
  if(k&0x80){int u=0;for(i=0;i<8;i++){if(chHeld[i]==(k&127)+1)chHeld[i]=0;u|=chHeld[i];}if(!u&&chSet)chDone();return 0;}
  n=pianoKey(k);if(!n)return 1;for(i=0;i<8;i++)if(chHeld[i]==k+1)return 1;for(i=0;i<8&&chHeld[i];)i++;if(i==8)return 1;
  if(!chSet){chLow=n;chSet=1;}else if(n<chLow){if(chLow-n>24)return 1;chSet=(chSet<<(chLow-n)|1)&0x1ffffff;chLow=n;}else if(n-chLow<25)chSet|=1<<(n-chLow);
  {int j,c=0;for(j=0;j<25;j++)c+=chSet>>j&1;if(c>6){status(TX("At most 6 notes","Höchstens 6 Töne"));chSet&=~(n>chLow?1<<(n-chLow):0);return 1;}}
  chHeld[i]=k+1;{Cell*c=0;for(i=0;i<pLen()&&!c;i++)if(sM[i]&1)c=sCell(i,0);hearK(k,n,c?baseIns(c):curIns,0);}return 1;}
static void selMenu(void){static const u8 q[5]={127,104,80,56,32};static char l[5][16];int r,k,i,v=-2,f=-2,ch=0,fx=0;popShut();if(!selCnt()){item(TX("Paste at cursor","Am Cursor einfügen"),C_ED,2,0);it[itN-1].k=TX("Ctrl V","Strg V");item(TX("Select all","Alles auswählen"),C_ED,6,0);it[itN-1].k=TX("Ctrl A","Strg A");popOpen(scrX(),scrY(),170);return;}
  for(r=0;r<pLen();r++)for(k=0;k<2;k++)if(sM[r]>>k&1){Cell*c=sCell(r,k);int a,b;if(!c)continue;a=vNum(c->vol);b=bI(c->ins)!=c->ins&&bI(c->ins)==baseIns(c)?vT[c->ins]:0;ch|=rec[b].c;fx|=rec[b].x;b=rec[b].f;v=v==-2||v==a?a:-1;f=f==-2||f==b?b:-1;}
  item(TX("Enter volume...","Lautstärke eingeben..."),C_SVASK,1,0);it[itN-1].k="F";
  for(i=0;i<5;i++){add(add(l[i],TX("Volume ","Lautstärke ")),num(q[i]));item(l[i],C_SVSET,vCode(q[i]),v==q[i]);}
  item(TX("Louder","Lauter"),C_SVADD,1,0);item(TX("Quieter","Leiser"),C_SVADD,-1,0);item(0,0,0,0);
  for(i=0;i<NFT;i++)item(tr(ftN[i]),C_SFILT,i,f==i);item(0,0,0,0);if(!drumSel())item(TX("Chord...","Akkord..."),C_CHPOP,0,ch>0);if(ch&&!drumSel())item(TX("Arpeggio from the chord...","Arpeggio aus dem Akkord..."),C_ARPPOP,0,0);item(TX("Effect...","Effekt..."),C_FXPOP,0,fx>0);item(0,0,0,0);
  item(TX("Cut","Ausschneiden"),C_ED,0,0);it[itN-1].k=TX("Ctrl X","Strg X");item(TX("Copy","Kopieren"),C_ED,1,0);it[itN-1].k=TX("Ctrl C","Strg C");item(TX("Paste at cursor","Am Cursor einfügen"),C_ED,2,0);it[itN-1].k=TX("Ctrl V","Strg V");item(TX("Duplicate","Duplizieren"),C_ED,3,0);it[itN-1].k=TX("Ctrl D","Strg D");item(TX("Repeat...","Wiederholen..."),C_ED,4,0);
  item(TX("Delete","Löschen"),C_ED,5,0);it[itN-1].k=TX("Del","Entf");popOpen(scrX(),scrY(),170);}
static void setTool(int t){if(view==2&&drumSel()&&(t==1||t==2)){status(TX("Scissors and glue are for notes, not for drums","Schere und Kleber gibt es nur für Noten, nicht für Drums"));return;}
  if(view!=2&&t==3){status(TX("The pencil is for the note and drum editor","Der Stift gehört zum Noten- und Drum-Editor"));return;}
  tool=t;if(view==2&&(t==0||t==3))edT=t;drawTools();if(view==2){int o=cwin;to(VIEW);drawLaneStrip();if(drumSel())drumAll();to(o);}
  status(t==1?TX("Scissors: click where to cut","Schere: auf die Stelle klicken, an der geschnitten werden soll"):t==2?TX("Glue: click to join with the next one","Kleber: anklicken verbindet mit dem nächsten dahinter"):t==3?TX("Pencil: sets notes. A switches to the mouse","Stift: setzt Noten. A schaltet auf die Maus"):view==2?TX("Mouse: select and move notes, drag a frame. A switches to the pencil","Maus: Noten wählen und verschieben, Rahmen ziehen. A schaltet auf den Stift"):"");}
/* Klick mit der normalen Maus, oder Rahmen mit Shift beim Stift. 1 = erledigt */
static int selDown(int x,int y,int right){static int lc,lr,ln;int r=rX+(x-NX)/RW,n,v=0,k=-1,h=0,d=drumSel(),s;if(x<NX||r>=pLen()||r>=rX+EV)return 0;selCnt();
  if(right&&selCnt()&&tool!=1&&tool!=2){selMenu();return 1;}
  if(tool==1||(tool==2))if(!d)return 0;
  if(nDr()){if(!right&&mQ&3){mqStart(x,y);return 1;}if(!right&&selClr())selShow();return 0;}
  if(d){Cell*c;n=(y-NTY)/RH;if(n>=KIT)return 1;k=r;c=hitAt(&song.part[sel],r,n);if(c){h=1;v=c==dCell(&song.part[sel],1,r);}if(n!=selPad){selPad=n;drumAll();drawVals();}}
  else{n=rollN(y);h=noteHit(x,y,&k);}
  if(!h){int dbl=!right&&frames-lc<25&&lr==r&&ln==n;lc=dbl?0:frames;lr=r;ln=n;if(right){selMenu();return 1;}if(dbl){if(selClr())selShow();return 0;}mqStart(x,y);return 1;}        /* Doppelklick auf eine leere Stelle: neue Note */
  s=sM[k]>>v&1;gSk=-1;if(!right&&mQ&3&&!(mQ&0x30)){sM[k]^=1<<v;selShow();selMsg();if(!(sM[k]>>v&1))return 1;rr=k;gStart(r,n,x,y,0);return 1;}
  if(!s){selClr();sM[k]=1<<v;}else if(selCnt()>1){gSk=k;gSv=v;}
  if(right){selShow();selMenu();return 1;}
  if(!playing){Cell*c=sCell(k,v);if(c)hear(d?c->note:tTn(n),d?c->ins:bI(c->ins)==baseIns(c)?c->ins:baseIns(c));}
  if(h>=2&&selCnt()==1)return 0;                           /* Kanten: Laenge und Anfang ziehen */
  rr=k;if(!s)selShow();gStart(r,n,x,y,h==2);drawPos();return 1;}
static void selDrag(int x,int y){static int w;int r,n,d,dn;
  if((x<NX-8||x>=NX+EV*RW+4)&&pLen()>EV&&++w>4){w=0;rScroll(rX+(x<NX?-4:4));}
  if(!drumSel()&&!gLn&&(y<NTY-2||y>=NTY+RN*RH+2)&&++w>3){w=0;rollMove(y<NTY?1:-1);}
  y=clampi(y,NTY,NTY+RN*RH-1);r=rX+fdiv(x-NX,RW);n=drumSel()?(y-NTY)/RH:rollN(y);
  d=r-gR;d=d>0?(d+raster/2)/raster*raster:-((-d+raster/2)/raster*raster);dn=n-gK;
  if(modQ&8&&!gLn){int a=x-gPx,b=y-gPy;if(a<0)a=-a;if(b<0)b=-b;if(a>b)dn=0;else d=0;}                     /* Strg: nur waagerecht oder nur senkrecht */
  if(gArm){if(gLn?!d:!d&&!dn)return;if(!gBegin()){dragN=0;return;}gArm=0;}
  if(gLn){int i;if(d==gLd)return;gLd=d;gC=0;for(i=0;i<gN;i++){int l=gL[i].fl+d;gL[i].len=l<1?1:l;}gDr=999;gMove(0,0);status(TX("Note lengths changed","Notenlängen geändert"));return;}
  gC=(modQ&0x30)!=0;gMove(d,dn);}
/* losgelassen; ohne Bewegung auf eine Note der Auswahl geklickt: nur noch diese */
static void selUp(void){if(gArm){gArm=0;if(gSk>=0){selClr();sM[gSk]=1<<gSv;selShow();}selMsg();return;}selCnt();if(!gLn)status(gC?TX("Notes copied","Noten kopiert"):TX("Notes moved","Noten verschoben"));}
