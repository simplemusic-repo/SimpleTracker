/* ---------- Bearbeiten wie in Cubase ----------
   Dieselben Befehle in allen drei Ansichten: Parts in der Spuransicht, Noten im Noten- und Drum-Editor, Bloecke im Pattern.
   Strg+X/C/V/D, Entf, Strg+A, Strg+Z und Strg+Shift+Z; Ziehen verschiebt, mit Alt kopiert es, mit Alt+Shift entsteht eine verknuepfte Kopie. */
enum {X_CUT,X_COPY,X_PASTE,X_DUP,X_REP,X_DEL,X_ALL,X_NONE};
static int nextBar(int a){return (a+ROWS-1)/ROWS;}
/* ---- Parts ---- */
static void pShow(int n,int ot){if(n>1||view!=1)apply(-1,0);else apply(ot,trk);}
/* so weit laesst sich die Auswahl verschieben; 0 = keine Auswahl */
static int pLim(int*ds,int*dt,int*len){int i,lo=MAXROWS,hi=0,tl=99,th=-1;for(i=0;i<song.np;i++)if(isSel(i)){Part*p=&song.part[i];int e=p->trk+(dV(p->trk)==2);if(p->trk>=NT)continue;if(p->st<lo)lo=p->st;if(p->st+p->len>hi)hi=p->st+p->len;if(p->trk<tl)tl=p->trk;if(e>th)th=e;}
  if(th<0)return 0;if(lo+*ds<0)*ds=-lo;if(hi+*ds>MAXROWS)*ds=MAXROWS-hi;if(tl+*dt<0)*dt=-tl;if(th+*dt>=NT)*dt=tl==th||*dt<=0?NT-1-tl:NT-1-th;if(len)*len=hi-lo;return 1;}
/* Part i liegt jetzt auf Spur t, kam aber von einer anderen Art Spur: Noten in Schlaege umsetzen oder umgekehrt */
static int kindTo(int i,int was,int ti,int t){Part*p=&song.part[i];int d=song.drum[t]!=0,v,r,e;if(was==d)return 1;v=newTp();if(v==NONE)return 0;mcpy(cells[v],cells[p->tp],sizeof cells[v]);
  if(d){e=p->ins?p->ins:ti;for(r=0;r<PROWS;r++){Cell*c=&cells[v][r];if(c->note==NOTEOFF)c->note=0;if(!c->note)continue;if(e&&(bI(c->ins)!=e||!ins[c->ins].len))c->ins=e;c->note=trBy(c->note,p->trn);}
    p->ins=p->trn=0;p->tp2=NONE;p->tp=v;p->grp=0;
    for(r=0;r<p->len;r++){Cell*c=&cells[v][p->off+r];if(!isHit(c))continue;addPad(c->ins,c->note);if(padOf(c)<0){status(TX("The drum editor has no free row for these sounds. Clear a row first","Im Drum-Editor ist keine Zeile mehr frei für diese Klänge. Bitte erst eine leeren"));return 0;}}}
  else{if(p->tp2!=NONE)for(r=0;r<PROWS;r++)if(!isHit(&cells[v][r])&&isHit(&cells[p->tp2][r]))cells[v][r]=cells[p->tp2][r];p->tp2=NONE;p->tp=v;p->grp=0;}
  return 1;}
static int pLand(int i,int was,int ti){int t=song.part[i].trk;if(!kindTo(i,was,ti,t))return 0;if(dV(t)==2){if(song.part[i].tp2==NONE&&!fork(i))return 0;if(!ensure2(i))return 0;drumSpread(&song.part[i]);}return 1;}
static int grpNew(void){int g,k;for(g=1;g<256;g++){for(k=0;k<song.np&&song.part[k].grp!=g;)k++;if(k==song.np)return g;}return 0;}
static void pFail(void){undoDrop();nRedo=0;partsChanged();Enable();drawView();drawInfo();}
/* Auswahl um ds Zeilen und dt Spuren: how 0 verschieben, 1 kopieren, 2 verknuepft kopieren; rep = Anzahl Kopien hintereinander */
static void pMove(int ds,int dt,int how,int rep){int i,k,c=0,n=song.np,o=song.rows,ot,hi=0,j;Part*p;
  if(rep==1&&!pLim(&ds,&dt,0))return;if(!ds&&!dt)return;pFix();ot=song.part[sel].trk;pushUndo();Disable();
  if(!how){for(i=0;i<n;i++){p=&song.part[i];if(!isSel(i)||p->trk>=NT)continue;p->mk=i==sel?7:3;c++;}
    for(i=k=0;k<n;k++){int was,ti;if(!(song.part[i].mk&2)){i++;continue;}j=topPart(i);p=&song.part[j];was=song.drum[p->trk]!=0;ti=song.tins[p->trk];p->st+=ds;p->trk=mst(p->trk+dt);if(p->mk&4)sel=j;p->mk=1;if(!pLand(j,was,ti)){pFail();return;}if(p->st+p->len>hi)hi=p->st+p->len;}}
  else{int sl=sel;for(j=1;j<=rep;j++)for(i=0;i<n;i++){Part q=song.part[i];if(!(i==sl||(q.mk&1))||q.trk>=NT)continue;
      if(how==2&&!q.grp)song.part[i].grp=q.grp=grpNew();
      k=addPart(q.st+ds*j,q.len,q.off,mst(q.trk+dt),q.tp,q.trn);if(k<0){status(TX("Too many parts, 400 are the limit","Zu viele Parts, mehr als 400 gehen nicht"));pFail();return;}
      likePart(k,&q);if(how==2)song.part[k].grp=q.grp;if(!pLand(k,song.drum[q.trk]!=0,song.tins[q.trk])){pFail();return;}if(i==sl&&j==1)sel=k;c++;if(song.part[k].st+q.len>hi)hi=song.part[k].st+q.len;}
    for(i=0;i<song.np;i++)song.part[i].mk=i>=n;}
  trk=song.part[sel].trk;grow(hi);{char b[60],*q=b;if(c>1){q=add(q,num(c));q=add(q," ");}
    if(how==2)add(q,c>1?TX("linked copies, changes apply to all of them","verknüpfte Kopien, Änderungen gelten für alle"):TX("Linked copy, changes apply to both","Verknüpfte Kopie, Änderungen gelten für beide"));
    else if(how)add(q,c>1?TX("parts copied","Parts kopiert"):TX("Part copied","Part kopiert"));else add(q,c>1?TX("parts moved","Parts verschoben"):TX("Part moved","Part verschoben"));
    if(o!=song.rows)c=2;pShow(c,ot);status(b);}}
static void pDup(int n){int ds=0,dt=0,len;if(sel<0||!pLim(&ds,&dt,&len)){status(TX("Click a part first","Erst einen Part anklicken"));return;}{int i,hi=0;for(i=0;i<song.np;i++)if(isSel(i)&&song.part[i].st+song.part[i].len>hi)hi=song.part[i].st+song.part[i].len;if(hi+len*n>MAXROWS){status(TX("That would exceed the maximum song length","Das wäre länger, als ein Song sein kann"));return;}}
  pMove(len,0,1,n);{int a=arX;if(view==1&&sel>=0){arShow(song.part[sel].st);if(a!=arX)drawView();}}}
static int pCopy(void){int i,lo=MAXROWS,hi=0;if(sel<0){status(TX("Click a part first","Erst einen Part anklicken"));return 0;}pCn=0;
  for(i=0;i<song.np;i++)if(isSel(i)&&song.part[i].trk<NT){Part*p=&pC[pCn++];*p=song.part[i];p->mk=song.drum[p->trk]!=0;p->grp=song.tins[p->trk];if(p->st<lo)lo=p->st;if(p->st+p->len>hi)hi=p->st+p->len;}      /* in der Ablage: mk = von einer Drumspur, grp = Instrument der Spur */
  for(i=0;i<pCn;i++)pC[i].st-=lo;pCl=hi-lo;{char b[90],*p=b;if(pCn>1){p=add(p,num(pCn));p=add(p,TX(" parts copied"," Parts kopiert"));}else p=add(p,TX("Part copied","Part kopiert"));add(p,TX(". A click in the ruler sets the cursor for pasting",". Ein Klick ins Lineal setzt den Cursor zum Einfügen"));status(b);}return 1;}
static void pDel(void){int i,n=0,t=trk;if(sel<0){status(TX("Click a part first","Erst einen Part anklicken"));return;}pFix();pushUndo();Disable();for(i=song.np-1;i>=0;i--)if(song.part[i].mk){t=song.part[i].trk;delPart(i);n++;}sel=-1;if(n>1)apply(-1,0);else apply(t,t);
  if(n>1){char b[40];add(add(b,num(n)),TX(" parts deleted"," Parts gelöscht"));status(b);}else status(TX("Part deleted","Part gelöscht"));}
static void pPaste(void){int i,k,n=song.np,o=song.rows,dt=0,one=1,a=arX;if(!pCn){status(TX("Copy something first","Erst etwas kopieren"));return;}
  if(curAbs+pCl>MAXROWS){status(TX("That would exceed the maximum song length","Das wäre länger, als ein Song sein kann"));return;}
  for(i=1;i<pCn;i++)if(pC[i].trk!=pC[0].trk)one=0;if(one)dt=mst(trk)-pC[0].trk;                        /* von einer Spur: auf die gewaehlte, sonst auf die urspruenglichen */
  pushUndo();Disable();for(i=0;i<n;i++)song.part[i].mk=0;
  for(i=0;i<pCn;i++){Part*q=&pC[i];int t=q->trk+dt;if(t>=NT)continue;k=addPart(curAbs+q->st,q->len,q->off,mst(t),q->tp,q->trn);if(k<0){status(TX("Too many parts, 400 are the limit","Zu viele Parts, mehr als 400 gehen nicht"));pFail();return;}likePart(k,q);song.part[k].mk=1;sel=k;if(!pLand(k,q->mk,q->grp)){pFail();return;}}
  if(song.np==n){pFail();return;}curAbs+=pCl;grow(curAbs);arShow(curAbs-pCl);if(o!=song.rows||!one||a!=arX||song.np>n+1)apply(-1,0);else apply(trk,trk);status(TX("Pasted at the cursor","Am Cursor eingefügt"));}
/* rechte Kante ziehen: alle gewaehlten Parts um dieselbe Laenge */
static void pSize(int d){int i,hi=0;pFix();pushUndo();Disable();for(i=0;i<song.np;i++)if(isSel(i)){Part*p=&song.part[i];p->len=clampi(p->len+d,1,mn64(PROWS-p->off,MAXROWS-p->st));if(p->st+p->len>hi)hi=p->st+p->len;}grow(hi);apply(-1,0);status(TX("Part lengths changed","Part-Längen geändert"));}
static void pTrnAll(int d){int i,n=0;if(view==2){setTrn(song.part[sel].trn+d);return;}pushUndo();Disable();for(i=0;i<song.np;i++)if(isSel(i)&&!song.drum[song.part[i].trk]){song.part[i].trn=clampi(song.part[i].trn+d,-36,36);n++;}apply(n>1?-1:trk,trk);}
static void pAll(int on){int i;sel=-1;for(i=0;i<song.np;i++){song.part[i].mk=on&&song.part[i].trk<NT;if(sel<0&&song.part[i].mk)sel=i;}drawView();drawInfo();if(on){char b[40];add(add(b,num(pCnt())),TX(" parts selected"," Parts ausgewählt"));status(b);}else status("");}
static void pLanes(void){int t;for(t=0;t<NT;t++)if(!slave(t))drawLane(t);heads();drawVals();drawInfo();}
/* Rahmen in der Spuransicht */
static void pmEnd(void){int a,b,c,d,i,on=mqOn;mqHide();if(!on)return;a=arX+fdiv((mqX<mqX2?mqX:mqX2)-TX0,zoom);b=arX+fdiv((mqX<mqX2?mqX2:mqX)-TX0,zoom);c=((mqY<mqY2?mqY:mqY2)-AY)/LH;d=((mqY<mqY2?mqY2:mqY)-AY)/LH;
  if(!(mQ&3)){sel=-1;for(i=0;i<song.np;i++)song.part[i].mk=0;}else pFix();
  for(i=0;i<song.np;i++){Part*p=&song.part[i];int t=p->trk,e=t+(dV(t)==2);if(t>=NT||t>d||e<c||p->st>b||p->st+p->len<=a)continue;p->mk=1;if(sel<0){sel=i;trk=t;}}
  pLanes();{int n=pCnt();char q[70];if(n){add(add(q,num(n)),n==1?TX(" part selected"," Part ausgewählt"):TX(" parts selected"," Parts ausgewählt"));status(q);}else status("");}}
static void pMenu(int on){popShut();
  if(on){item(TX("Edit notes","Noten bearbeiten"),C_EDITPART,0,0);it[itN-1].k=TX("Double-click","Doppelklick");item(TX("Rename...","Umbenennen..."),C_RENAME,0,0);item(0,0,0,0);item(TX("Cut","Ausschneiden"),C_ED,X_CUT,0);it[itN-1].k=TX("Ctrl X","Strg X");item(TX("Copy","Kopieren"),C_ED,X_COPY,0);it[itN-1].k=TX("Ctrl C","Strg C");}
  item(TX("Paste at cursor","Am Cursor einfügen"),C_ED,X_PASTE,0);it[itN-1].k=TX("Ctrl V","Strg V");
  if(on){item(TX("Duplicate","Duplizieren"),C_ED,X_DUP,0);it[itN-1].k=TX("Ctrl D","Strg D");item(TX("Repeat...","Wiederholen..."),C_ED,X_REP,0);item(TX("Delete","Löschen"),C_ED,X_DEL,0);it[itN-1].k=TX("Del","Entf");item(0,0,0,0);item(TX("Split at cursor","Am Cursor teilen"),C_PART,B_SPLIT,0);it[itN-1].k="Alt X";
    {int i,l=0;for(i=0;i<song.np;i++)l|=isSel(i)&&linked(i);if(l)item(TX("Convert to independent copy","In eigenständige Kopie umwandeln"),C_PART,B_ALONE,0);}}
  else{item(TX("New part","Neuer Part"),C_PART,B_NEW,0);it[itN-1].k=TX("Double-click","Doppelklick");}
  item(0,0,0,0);item(TX("Select all","Alles auswählen"),C_ED,X_ALL,0);it[itN-1].k=TX("Ctrl A","Strg A");popOpen(scrX(),scrY(),180);}
/* ---- Noten ---- */
static SelN nC[PROWS*2]; static int nCd,nCs;                     /* Ablage: Anzahl nCn, aus dem Drum-Editor?, Abstand bis hinter die Auswahl */
/* Liste auf die erste Note beziehen; Rueckgabe: Laenge bis zum naechsten Rasterpunkt hinter der letzten */
static int nRel(SelN*l,int n,int*lo){int i,e=0,prev=-1,a=l[0].r;for(i=0;i<n;i++){int len=l[i].vl;if(!len||drumSel()){int g=prev>=0?l[i].r-prev:raster,m=l[i].fl;len=g<m||drumSel()?g:m;}if(l[i].r+len>e)e=l[i].r+len;if(i+1<n&&l[i+1].r!=l[i].r)prev=l[i].r;}
  for(i=0;i<n;i++)l[i].r-=a;if(lo)*lo=a;e-=a;e=(e+raster-1)/raster*raster;return e<1?1:e;}
/* Noten ab Zeile at einsetzen. Reicht der Part nicht, wird er laenger, solange dahinter Platz ist */
static int nPut(const SelN*l,int n,int at,int span){int i,L=pLen(),need=0,lost=0,o=song.rows,gro=0;Part*p=&song.part[sel];
  for(i=0;i<n;i++)if(at+l[i].r+(l[i].len?l[i].len:1)>need)need=at+l[i].r+(l[i].len?l[i].len:1);if(at+span>need)need=at+span;
  if(need>L){int m=mn64(PROWS-p->off,MAXROWS-p->st);for(i=0;i<song.np;i++){Part*q=&song.part[i];if(i!=sel&&q->trk==p->trk&&q->st>p->st&&q->st-p->st<m)m=q->st-p->st<L?L:q->st-p->st;}need=(need+15)&~15;if(need>m)need=m;gro=need>L;}
  for(i=0;i<n;i++)lost+=at+l[i].r>=(gro?need:L);if(lost==n){status(TX("There is no room behind this: the part ends here and another one follows","Dahinter ist kein Platz: Der Part endet hier, und danach kommt schon der nächste"));return 0;}
  if(!edOwn(sel))return 0;p=&song.part[sel];if(gro){Disable();p->len=need;grow(p->st+need);partsChanged();if(playing==1)plHi=song.rows;Enable();}
  gN=0;for(i=0;i<n;i++){SelN s=l[i];s.r+=at;if(s.r>=pLen())continue;if(drumSel()){if(!song.kit[s.n].ins)continue;}else if(s.c.ins>=NINS||(!ins[s.c.ins].len&&!ins[s.c.ins].own))s.c.ins=insNow();gL[gN++]=s;}
  gSnap();gDr=999;gDn=0;gC=0;gDc=-1;sFor=sel;gMove(0,0);if(gro){drawInfo();loopBar();if(o!=song.rows)drawTrans();drawRoll();}
  if(at<rX||at>=rX+EV||(at+span>rX+EV&&span<=EV))rScroll(at<rX?at-EV/4:at+span-EV+(span<EV*3/4?EV/4:0));
  {char b[90],*q=b;if(lost){q=add(q,num(lost));add(q,TX(" notes did not fit, the next part starts there"," Noten passten nicht mehr, dort beginnt der nächste Part"));status(b);}else if(gro)status(TX("Copied, the part is longer now","Kopiert, der Part ist jetzt länger"));else selMsg();}return 1;}
static int nCopy(void){if(!selCnt()){status(TX("Select notes first","Erst Noten auswählen"));return 0;}nCn=gGet(nC,0);nCd=drumSel();if(!nCn)return 0;{int i;for(i=0;i<nCn;i++)nC[i].len=nCd?0:nC[i].vl;}nCs=nRel(nC,nCn,0);{char b[90];add(add(b,num(nCn)),nCn==1?TX(" note copied. Ctrl V pastes it at the cursor"," Note kopiert. Strg V fügt sie am Cursor ein"):TX(" notes copied. Ctrl V pastes them at the cursor"," Noten kopiert. Strg V fügt sie am Cursor ein"));status(b);}return 1;}
static void nPaste(void){int o=rr;if(sel<0)return;if(!nCn){status(TX("Copy notes first","Erst Noten kopieren"));return;}if(nCd!=drumSel()){status(TX("Drum hits and notes cannot be mixed in one part","Drum-Schläge und Noten passen nicht in denselben Part"));return;}
  if(nPut(nC,nCn,rr,nCs)){rr=mn64(o+nCs,pLen()-1);rollCur();drawPos();}}
static void nDup(int n){static SelN l[PROWS*2];int c,s,lo,i;if(!selCnt()){status(TX("Select notes first","Erst Noten auswählen"));return;}c=gGet(l,0);if(!c)return;for(i=0;i<c;i++)l[i].len=drumSel()?0:l[i].vl;s=nRel(l,c,&lo);
  if(n>1){for(i=1;i<n;i++){int k;if((i+1)*c>PROWS*2)break;for(k=0;k<c;k++){l[i*c+k]=l[k];l[i*c+k].r+=s*i;}}c*=i;s*=i;nPut(l,c,lo+s/i,s);return;}nPut(l,c,lo+s,s);}
/* Auswahl mit den Tasten verschieben */
static void nNudge(int dr,int dn){if(!selCnt()||!gBegin())return;gC=gDc=0;gMove(dr,drumSel()?-dn:dn);{int r;for(r=0;r<pLen()&&!sM[r];)r++;if(r<pLen()){Cell*c=sCell(r,sM[r]&1?0:1);if(dr&&(r<rX||r>=rX+EV))rScroll(r-EV/4);if(dn&&c&&!playing)hear(drumSel()?c->note:tTn(trNote(c->note)),c->ins);}}}
/* Pfeil links und rechts: zur vorigen oder naechsten Note */
static void nStep(int d,int add_){int r,v,a=-1;for(r=0;r<pLen();r++)if(sM[r]){a=r;if(d<0)break;}for(r=a+d;r>=0&&r<pLen();r+=d)for(v=0;v<2;v++){Cell*c=sCell(r,v);if(!c)continue;if(!add_)selClr();sM[r]|=1<<v;rr=r;if(r<rX||r>=rX+EV)rScroll(r-EV/4);if(!playing)hear(drumSel()?c->note:tTn(trNote(c->note)),c->ins);selShow();drawPos();return;}}
/* ---- Bloecke im Pattern: Zeilen und Spuren der gezeigten Position ---- */
static Cell bC[ROWS*TRACKS]; static int bCr,bCt;
static int bkGet(int*r0,int*r1,int*t0,int*t1){if(!bkOn||bkP!=pos){*r0=*r1=row;*t0=*t1=trk;return 0;}*r0=bkR<bkR2?bkR:bkR2;*r1=bkR<bkR2?bkR2:bkR;*t0=bkT<bkT2?bkT:bkT2;*t1=bkT<bkT2?bkT2:bkT;return 1;}
static void bkClr(void){if(bkOn){bkOn=0;if(!view)showAll();}}
static void bRead(int abs,int t,Cell*o){int k;Cell*c=findCell(abs,t,&k);mset(o,0,sizeof*o);if(!c||k<0)return;*o=*c;o->note=trBy(o->note,song.part[k].trn);if(isHit(o)&&!o->ins)o->ins=insAt(k,t);}
static u8 bF[NPART];                                     /* Parts mit schon eigenem Inhalt */
static int bErr;
static Cell*bWr(int abs,int t,int mk){int k;findCell(abs,t,&k);if(k<0){if(!mk)return 0;k=newPartAt(abs,mst(t));if(k<0){bErr=1;return 0;}bF[k]=1;}
  if(!bF[k]){int i,g=song.part[k].grp;if(!fork(k)){bErr=1;return 0;}bF[k]=1;if(g)for(i=0;i<song.np;i++)if(song.part[i].grp==g)bF[i]=1;}
  if(slave(t)&&song.part[k].tp2==NONE){if(!mk)return 0;if(!ensure2(k)){bErr=1;return 0;}}{Part*p=&song.part[k];edTrn=p->trn;return &cells[slave(t)?p->tp2:p->tp][p->off+abs-p->st];}}
/* Block schreiben (src=0: loeschen). Reicht der Platz nicht, bleibt alles beim Alten und die Meldung stehen */
static int bPut(const Cell*src,int n,int w,int abs,int t){int r,i;pushUndo();mset(bF,0,sizeof bF);bErr=0;
  for(i=0;i<w&&t+i<NT&&!bErr;i++)for(r=0;r<n&&abs+r<song.rows&&!bErr;r++){const Cell*s=src?&src[r*w+i]:0;Cell*c=bWr(abs+r,t+i,s&&cellFull(s));if(!c)continue;
      Disable();if(s)*c=*s;else mset(c,0,sizeof*c);if(isHit(c)){c->note=unTrn(c->note,edTrn);if(song.drum[mst(t+i)])addPad(c->ins,c->note);}Enable();}
  if(bErr){Disable();pFail();return 0;}dirty=1;return 1;}
static void bCopy(void){int a,b,c,d,r,t;bkGet(&a,&b,&c,&d);bCr=b-a+1;bCt=d-c+1;for(r=0;r<bCr;r++)for(t=0;t<bCt;t++)bRead(pos*ROWS+a+r,c+t,&bC[r*bCt+t]);{char q[60],*p=q;p=add(p,num(bCr));p=add(p,TX(" rows, "," Zeilen, "));p=add(p,num(bCt));add(p,TX(" tracks copied"," Spuren kopiert"));status(q);}}
static void bDel(void){int a,b,c,d;bkGet(&a,&b,&c,&d);if(!bPut(0,b-a+1,d-c+1,pos*ROWS+a,c))return;patHead();showAll();status(TX("Block deleted","Block gelöscht"));}
static void bPaste(void){if(!bCr){status(TX("Copy a block first","Erst einen Block kopieren"));return;}if(!bPut(bC,bCr,bCt,pos*ROWS+row,trk))return;bkOn=0;if(!playing&&row+bCr<winLen())row+=bCr;patHead();showAll();drawPos();status(TX("Block pasted","Block eingefügt"));}
static void bDup(void){static Cell s[ROWS*TRACKS];int a,b,c,d,r,t,n,w,on=bkGet(&a,&b,&c,&d),to_;n=b-a+1;w=d-c+1;to_=pos*ROWS+b+1;if(to_>=song.rows){status(TX("The song ends here","Hier endet der Song"));return;}for(r=0;r<n;r++)for(t=0;t<w;t++)bRead(pos*ROWS+a+r,c+t,&s[r*w+t]);
  if(!bPut(s,n,w,to_,c))return;a=b+1;b+=n;if(a>=winLen()){a-=ROWS;b-=ROWS;if(!playing){pos++;row=a;}}else if(!playing)row=a;if(b>=winLen())b=winLen()-1;if(on){bkP=pos;bkR=a;bkR2=b;}patHead();showAll();drawInfo();drawPos();status(TX("Block duplicated","Block dupliziert"));}
static void bTrn(int dn){int a,b,c,d,r,t;static Cell s[ROWS*TRACKS];bkGet(&a,&b,&c,&d);for(r=a;r<=b;r++)for(t=c;t<=d;t++){Cell*z=&s[(r-a)*(d-c+1)+t-c];bRead(pos*ROWS+r,t,z);if(!song.drum[mst(t)])z->note=trBy(z->note,dn);}if(bPut(s,b-a+1,d-c+1,pos*ROWS+a,c))showAll();}
/* Block von der Cursorstelle aus erweitern: dr Zeilen, dt Spuren */
static void bExt(int dr,int dt){if(!bkOn||bkP!=pos){bkOn=1;bkP=pos;bkR=bkR2=row;bkT=bkT2=trk;}bkR2=clampi(bkR2+dr,0,winLen()-1);bkT2=clampi(bkT2+dt,0,NT-1);if(!playing)row=bkR2;if(trk!=bkT2){trk=bkT2;patHead();drawInfo();}showAll();drawPos();}
static void bMenu(void){popShut();item(TX("Cut","Ausschneiden"),C_ED,X_CUT,0);it[itN-1].k=TX("Ctrl X","Strg X");item(TX("Copy","Kopieren"),C_ED,X_COPY,0);it[itN-1].k=TX("Ctrl C","Strg C");item(TX("Paste at cursor","Am Cursor einfügen"),C_ED,X_PASTE,0);it[itN-1].k=TX("Ctrl V","Strg V");item(TX("Duplicate","Duplizieren"),C_ED,X_DUP,0);it[itN-1].k=TX("Ctrl D","Strg D");item(TX("Delete","Löschen"),C_ED,X_DEL,0);it[itN-1].k=TX("Del","Entf");
  item(0,0,0,0);item(TX("Semitone up","Halbton höher"),C_TRN,1,0);item(TX("Semitone down","Halbton tiefer"),C_TRN,-1,0);item(TX("Octave up","Oktave höher"),C_TRN,12,0);item(TX("Octave down","Oktave tiefer"),C_TRN,-12,0);item(0,0,0,0);item(TX("Select all","Alles auswählen"),C_ED,X_ALL,0);it[itN-1].k=TX("Ctrl A","Strg A");popOpen(scrX(),scrY(),170);}
/* ---- Verteiler ---- */
static void doEd(int x){
  if(x==X_REP){if(!view){status(TX("Repeat works in the track view and the note editor","Wiederholen geht in der Spuransicht und im Noten-Editor"));return;}if(view==1?sel<0:!selCnt()){status(TX("Select something first","Erst etwas auswählen"));return;}if(wn[ASK].w)shutTool(ASK);askWhat=6;mcpy(askB,"4",2);openTool(ASK);return;}
  if(view==1)switch(x){case X_CUT:if(pCopy())pDel();break;case X_COPY:pCopy();break;case X_PASTE:pPaste();break;case X_DUP:pDup(1);break;case X_DEL:pDel();break;case X_ALL:pAll(1);break;case X_NONE:pAll(0);break;}
  else if(view==2)switch(x){case X_CUT:if(nCopy())selDel();break;case X_COPY:nCopy();break;case X_PASTE:nPaste();break;case X_DUP:nDup(1);break;case X_DEL:if(selCnt())selDel();else status(TX("Select notes first","Erst Noten auswählen"));break;case X_ALL:selAll();break;case X_NONE:selClr();selShow();status("");break;}
  else switch(x){case X_CUT:bCopy();bDel();break;case X_COPY:bCopy();break;case X_PASTE:bPaste();break;case X_DUP:bDup();break;case X_DEL:bDel();break;case X_ALL:bkOn=1;bkP=pos;bkR=bkT=0;bkR2=winLen()-1;bkT2=NT-1;showAll();break;case X_NONE:bkClr();break;}}
static void doRep(int n){if(view==1)pDup(n);else if(view==2)nDup(n);}
