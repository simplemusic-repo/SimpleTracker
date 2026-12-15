/* ---------- Auswahl im Noten- und Drum-Editor ----------
   Zwei Arbeitsweisen: Stift (tool 3) setzt Noten, die normale Maus (tool 0) waehlt aus und verschiebt. Taste A schaltet um, 1 und 8 waehlen direkt (wie Cubase). */
static int mQ,mqX,mqY,mqX2,mqY2,mqOn,edT=3;
static int nDr(void){return tool==3||(drumSel()&&tool);}             /* Stift aktiv? Schere und Kleber gibt es bei Drums nicht */
static Cell*sCell(int r,int v){Cell*c;if(r<0||r>=pLen())return 0;if(!drumSel())return v||!isHit(pCell(r))?0:pCell(r);c=dCell(&song.part[sel],v,r);return isHit(c)?c:0;}
static int selCnt(void){int r,v,n=0;if(sFor!=sel||sel<0||view!=2){mset(sM,0,sizeof sM);sFor=sel;return 0;}
  for(r=0;r<PROWS;r++)for(v=0;v<2;v++)if(sM[r]>>v&1){if(sCell(r,v))n++;else sM[r]&=~(1<<v);}return n;}
static void selShow(void){rollAll();drawVals();to(MAIN);}
static int selClr(void){int n=selCnt();mset(sM,0,sizeof sM);sFor=sel;return n;}
static void selMsg(void){int n=selCnt();char b[90],*p=b;if(!n){status("");return;}p=add(p,num(n));add(p,n==1?TX(" note selected. Right-click for volume and filter"," Note gewählt. Rechtsklick für Lautstärke und Filter"):TX(" notes selected. Right-click for volume and filter"," Noten gewählt. Rechtsklick für Lautstärke und Filter"));status(b);}
static void selAll(void){int r,v;sFor=sel;for(r=0;r<PROWS;r++)for(sM[r]=0,v=0;v<2;v++)if(sCell(r,v))sM[r]|=1<<v;selShow();selMsg();}
/* Rahmen */
static void mqXor(void){int a=mqX<mqX2?mqX:mqX2,b=mqX<mqX2?mqX2:mqX,c=mqY<mqY2?mqY:mqY2,d=mqY<mqY2?mqY2:mqY,R=NX+EV*RW-1,B=NTY+RN*RH-1;if(a<NX)a=NX;if(b>R)b=R;if(c<NTY)c=NTY;if(d>B)d=B;if(b-a<2||d-c<2)return;
  to(VIEW);xorr(a,c,b-a+1,1);xorr(a,d,b-a+1,1);xorr(a,c+1,1,d-c-1);xorr(b,c+1,1,d-c-1);}
static void mqHide(void){if(mqOn)mqXor();mqOn=0;}
static void mqStart(int x,int y){mqX=mqX2=x;mqY=mqY2=y;mqOn=0;dragN=7;dnTp=sel;}
static void mqDrag(int x,int y){static int w;int o=rX;
  if((x<NX-4||x>=NX+EV*RW+4)&&pLen()>EV&&++w>4){w=0;mqHide();rScroll(rX+(x<NX?-4:4));mqX-=(rX-o)*RW;}
  if(!drumSel()&&(y<NTY-2||y>=NTY+RN*RH+2)&&++w>3){w=0;o=rollLo;mqHide();rollMove(y<NTY?1:-1);mqY+=(rollLo-o)*RH;}
  x=clampi(x,NX,NX+EV*RW-1);y=clampi(y,NTY,NTY+RN*RH-1);
  if(mqOn&&x==mqX2&&y==mqY2)return;if(!mqOn&&x-mqX<4&&mqX-x<4&&y-mqY<4&&mqY-y<4)return;mqHide();mqX2=x;mqY2=y;mqXor();mqOn=1;}
static int fdiv(int a,int b){return a>=0?a/b:-((b-1-a)/b);}
static void mqEnd(void){int a,b,c,d,r,v,on=mqOn;mqHide();if(!on){if(selClr())selShow();status(tool==3?"":TX("A switches to the pencil for new notes","A schaltet auf den Stift, damit setzt du neue Noten"));return;}
  a=rX+fdiv((mqX<mqX2?mqX:mqX2)-NX,RW);b=rX+fdiv((mqX<mqX2?mqX2:mqX)-NX,RW);c=fdiv((mqY<mqY2?mqY:mqY2)-NTY,RH);d=fdiv((mqY<mqY2?mqY2:mqY)-NTY,RH);
  if(!(mQ&3&&tool!=3))selClr();else selCnt();
  for(r=0;r<pLen();r++)for(v=0;v<2;v++){Cell*q=sCell(r,v);int k;if(!q)continue;if(drumSel()){k=padOf(q);if(r<a||r>b)continue;}else{k=rollLo+RN-1-trNote(q->note);if(r>b||noteEnd(r)<=a)continue;}if(k>=c&&k<=d)sM[r]|=1<<v;}
  selShow();selMsg();}
/* verschieben: Noten aus dem Part nehmen und versetzt wieder einsetzen */
typedef struct {s16 r,len;u8 n;Cell c;} SelN;
static SelN gL[PROWS*2]; static Cell gB[2][PROWS]; static int gN,gR,gK,gDr,gDn;
static void gPut(int v){Part*p=&song.part[sel];int t=v?p->tp2:p->tp;if(t!=NONE)mcpy(cells[t],gB[v],sizeof gB[0]);}
static void gMove(int dr,int dn){int i,k,r,L=pLen(),dm=drumSel();Part*p=&song.part[sel];
  for(i=0;i<gN;i++){if(gL[i].r+dr<0)dr=-gL[i].r;if(gL[i].r+dr>=L)dr=L-1-gL[i].r;if(dm){if(gL[i].n+dn<0)dn=-gL[i].n;if(gL[i].n+dn>=KIT)dn=KIT-1-gL[i].n;}else{if(gL[i].n+dn<1)dn=1-gL[i].n;if(gL[i].n+dn>NOTEMAX)dn=NOTEMAX-gL[i].n;}}
  if(dm)for(i=0;i<gN;i++)if(!song.kit[gL[i].n+dn].ins){dn=gDn;break;}
  if(dr==gDr&&dn==gDn)return;gDr=dr;gDn=dn;Disable();gPut(0);if(dm)gPut(1);mset(sM,0,sizeof sM);
  for(i=0;i<gN;i++){SelN*s=&gL[i];r=s->r+dr;
    if(dm){Cell*a=dCell(p,0,r),*b=dCell(p,1,r),*h=hitAt(p,r,s->n+dn);if(dV(p->trk)<2&&b)mset(b,0,sizeof*b);a=!isHit(a)||!b||dV(p->trk)<2?a:!isHit(b)?b:0;if(h)a=h;if(!a)continue;                  /* derselbe Schlag liegt schon dort: ersetzen */k=s->n+dn;*a=s->c;a->note=song.kit[k].note;if(dn)a->ins=song.kit[k].ins;}
    else{dnM=s->c;dnM.note=unTrn(s->n+dn,pTrn());putNote(pCell(r));}}
  if(dm)drumSpread(p);
  for(i=0;i<gN;i++){SelN*s=&gL[i];r=s->r+dr;if(dm){Cell*q=hitAt(p,r,s->n+dn);if(q)sM[r]|=q==dCell(p,1,r)?2:1;}
    else{sM[r]|=1;if(s->len&&r+s->len<L){int e=noteEnd(r);Cell*c=pCell(r+s->len);if(e>r+s->len&&!c->note){noNote(c);c->note=NOTEOFF;}}}}
  Enable();dirty=1;rollAll();drawVals();}
static void gStart(int r,int n){int k,v,e;Part*p=&song.part[sel];selCnt();pushCol(p->tp);gN=0;Disable();
  for(k=0;k<pLen();k++)for(v=0;v<2;v++)if(sM[k]>>v&1){Cell*c=sCell(k,v);SelN*s=&gL[gN];int q;if(!c)continue;q=drumSel()?padOf(c):trNote(c->note);if(q<0)continue;gN++;s->r=k;s->c=*c;s->n=q;s->len=0;
      if(!drumSel()){e=noteEnd(k);if(e<pLen()&&pCell(e)->note==NOTEOFF){s->len=e-k;noNote(pCell(e));}}noNote(c);}
  for(v=0;v<2;v++){int t=v?p->tp2:p->tp;if(t!=NONE)mcpy(gB[v],cells[t],sizeof gB[0]);}
  gDr=999;gDn=0;Enable();gR=r;gK=n;gMove(0,0);dragN=8;dnTp=sel;}
static void selDel(void){int r,v;Part*p=&song.part[sel];if(!selCnt())return;pushCol(p->tp);Disable();
  for(r=0;r<pLen();r++)for(v=0;v<2;v++)if(sM[r]>>v&1){Cell*c=sCell(r,v);if(!c)continue;if(!drumSel()){int e=noteEnd(r);if(e<pLen()&&pCell(e)->note==NOTEOFF)noNote(pCell(e));}noNote(c);}
  if(drumSel())drumSpread(p);Enable();selClr();dirty=1;selShow();status(TX("Notes deleted","Noten gelöscht"));}
/* Lautstaerke: intern 16 Stufen wie TFMX, gezeigt auf der Skala bis 127 */
static int vNum(int c){return !c||c>=16?127:(c-1)*8;}
static int vCode(int v){v=(clampi(v,0,127)+4)/8;return v>=15?0:v+1;}
static int nV(void){return stdV>=16?0:stdV;}
static void selVol(int set,int v){int r,k,n=0;if(!selCnt())return;pushCol(song.part[sel].tp);Disable();
  for(r=0;r<pLen();r++)for(k=0;k<2;k++)if(sM[r]>>k&1){Cell*c=sCell(r,k);int x;if(!c)continue;x=set?v:clampi((c->vol?c->vol:16)+v,1,16);c->vol=x>=16?0:x;n=c->vol;}
  Enable();dirty=1;lane=0;selShow();{char b[40],*p=b;p=add(p,TX("Volume ","Lautstärke "));if(set)add(p,num(vNum(n)));else add(p,v>0?TX("raised","erhöht"):TX("lowered","verringert"));status(b);}}
static int baseIns(const Cell*c){int e=drumSel()?0:insAt(sel,song.part[sel].trk);return e?e:bI(c->ins);}
static void selFilt(int t){int r,k,s;if(!selCnt())return;pushCol(song.part[sel].tp);
  for(r=0;r<pLen();r++)for(k=0;k<2;k++)if(sM[r]>>k&1){Cell*c=sCell(r,k);if(!c)continue;s=baseIns(c);if(t){s=varMake(s,t);if(!s)goto end;}c->ins=s;}
  status(tr(ftN[t]));
end:dirty=1;selShow();if(wn[LST].w)drawLst();to(MAIN);}
static void selMenu(void){static const u8 q[5]={127,104,80,56,32};static char l[5][16];int r,k,i,v=-2,f=-2;if(!selCnt())return;popShut();
  for(r=0;r<pLen();r++)for(k=0;k<2;k++)if(sM[r]>>k&1){Cell*c=sCell(r,k);int a,b;if(!c)continue;a=vNum(c->vol);b=bI(c->ins)!=c->ins&&bI(c->ins)==baseIns(c)?vT[c->ins]:0;v=v==-2||v==a?a:-1;f=f==-2||f==b?b:-1;}
  item(TX("Enter volume...","Lautstärke eingeben..."),C_SVASK,1,0);it[itN-1].k="F";
  for(i=0;i<5;i++){add(add(l[i],TX("Volume ","Lautstärke ")),num(q[i]));item(l[i],C_SVSET,vCode(q[i]),v==q[i]);}
  item(TX("Louder","Lauter"),C_SVADD,1,0);item(TX("Quieter","Leiser"),C_SVADD,-1,0);item(0,0,0,0);
  for(i=0;i<NFT;i++)item(tr(ftN[i]),C_SFILT,i,f==i);item(0,0,0,0);
  item(TX("Select all","Alles auswählen"),C_SALL,0,0);it[itN-1].k="Amiga A";item(TX("Delete","Löschen"),C_SDEL,0,0);it[itN-1].k=TX("Del","Entf");popOpen(scrX(),scrY(),170);}
static void setTool(int t){if(view==2&&drumSel()&&(t==1||t==2)){status(TX("Scissors and glue are for notes, not for drums","Schere und Kleber gibt es nur für Noten, nicht für Drums"));return;}
  if(view!=2&&t==3){status(TX("The pencil is for the note and drum editor","Der Stift gehört zum Noten- und Drum-Editor"));return;}
  tool=t;if(view==2&&(t==0||t==3))edT=t;drawTools();if(view==2){int o=cwin;to(VIEW);drawLaneStrip();if(drumSel())drumAll();to(o);}
  status(t==1?TX("Scissors: click where to cut","Schere: auf die Stelle klicken, an der geschnitten werden soll"):t==2?TX("Glue: click to join with the next one","Kleber: anklicken verbindet mit dem nächsten dahinter"):t==3?TX("Pencil: sets notes. A switches to the mouse","Stift: setzt Noten. A schaltet auf die Maus"):view==2?TX("Mouse: select and move notes, drag a frame. A switches to the pencil","Maus: Noten wählen und verschieben, Rahmen ziehen. A schaltet auf den Stift"):"");}
/* Klick mit der normalen Maus, oder Rahmen mit Shift beim Stift. 1 = erledigt */
static int selDown(int x,int y,int right){int r=rX+(x-NX)/RW,n,v=0,k=-1,h=0,d=drumSel(),s;if(x<NX||r>=pLen()||r>=rX+EV)return 0;selCnt();
  if(right&&selCnt()&&tool!=1&&tool!=2){selMenu();return 1;}
  if(tool==1||(tool==2))if(!d)return 0;
  if(nDr()){if(!right&&mQ&3){mqStart(x,y);return 1;}if(!right&&selClr())selShow();return 0;}
  if(d){Cell*c;n=(y-NTY)/RH;if(n>=KIT)return 1;k=r;c=hitAt(&song.part[sel],r,n);if(c){h=1;v=c==dCell(&song.part[sel],1,r);}if(n!=selPad){selPad=n;drumAll();drawVals();}}
  else{n=rollN(y);h=noteHit(x,y,&k);}
  if(!h){if(right){status(TX("Select notes first, then right-click for volume and filter","Erst Noten auswählen, dann Rechtsklick für Lautstärke und Filter"));return 1;}mqStart(x,y);return 1;}
  s=sM[k]>>v&1;if(!right&&mQ&3){sM[k]^=1<<v;selShow();selMsg();return 1;}
  if(!s){selClr();sM[k]=1<<v;}
  if(right){selShow();selMenu();return 1;}
  if(!playing){Cell*c=sCell(k,v);if(c)hear(d?c->note:tTn(n),d?c->ins:bI(c->ins)==baseIns(c)?c->ins:baseIns(c));}
  if(h==2&&selCnt()==1)return 0;                           /* rechtes Ende: Laenge ziehen */
  rr=k;gStart(r,n);drawPos();return 1;}
static void selDrag(int x,int y){static int w;int r,n,d;
  if((x<NX-8||x>=NX+EV*RW+4)&&pLen()>EV&&++w>4){w=0;rScroll(rX+(x<NX?-4:4));}
  if(!drumSel()&&(y<NTY-2||y>=NTY+RN*RH+2)&&++w>3){w=0;rollMove(y<NTY?1:-1);}
  y=clampi(y,NTY,NTY+RN*RH-1);r=rX+fdiv(x-NX,RW);n=drumSel()?(y-NTY)/RH:rollN(y);
  d=r-gR;d=d>0?(d+raster/2)/raster*raster:-((-d+raster/2)/raster*raster);gMove(d,n-gK);}
