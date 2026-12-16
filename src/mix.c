/* ---------- Mischpult ----------
   Unten angedockt (cfg[14] Bit 0, Hoehe cfg[13]*2) oder als Fenster (Bit 1). Der Amiga regelt die Lautstaerke in der Hardware,
   deshalb kostet das Mischpult beim Abspielen fast nichts. */
enum {MB_M,MB_S,MB_D,MB_F,MB_LR,MB_P,MB_SEL};
static int mxX,mxY,mxWd,mxHt,mxSw;                 /* Flaeche der Kanalzuege im Ziel, Breite eines Zugs */
static int mxK=-1,mxGr; static u8 mxO[TRACKS+1],mxBad[TRACKS];
static int mxOpen(void){return wn[MXW].w?MXW:MXH?MAIN:-1;}
static int mxGeo(void){int w=mxOpen();if(w<0||!wn[w].w)return 0;to(w);mxX=0;if(w==MAIN){mxY=MB+18;mxWd=SW;mxHt=MXH-18;}else{mxY=24;mxWd=wn[w].iw;mxHt=wn[w].ih-24;}mxSw=clampi((mxWd-84)/NT,56,118);return 1;}
static int mxVal(int t){return t==TRACKS?song.mast:song.mix[t];}
#define FDY (mxY+20)
#define FDH (mxHt-34)
#define KNH 11
static int mxPx(int t){return mxX+(t==TRACKS?NT*mxSw+6:t*mxSw);}
/* Instrumente, die auf der Spur wirklich vorkommen */
static int mxIns(int t,u8*l){int i,r,v,k,n=0;for(i=0;i<song.np;i++){const Part*p=&song.part[i];int e=song.drum[t]?0:insAt(i,t);if(p->trk!=t)continue;
    for(v=0;v<(p->tp2==NONE?1:2);v++)for(r=0;r<p->len;r++){const Cell*c=&cells[v?p->tp2:p->tp][p->off+r];int x;if(!c->note||c->note==NOTEOFF)continue;x=e?e:bI(c->ins);if(!x||x>=NINS)continue;for(k=0;k<n&&l[k]!=x;)k++;if(k==n)l[n++]=x;}}
  return n;}
static void mxName(int t){int x=mxPx(t),w=mxSw-1;u8 l;const char*s;rect(x,mxY,w,19,t==trk?LIGHT:PANEL);rect(x,mxY,w,3,TC+(t&3));tx(BOLD,x+4,mxY+6,num(t+1),TXT);
  s=song.drum[t]?"Drums":trkIns(t,&l,1)?insName(l):"-";txw(SMALL,x+15,mxY+8,w-17,s,TXT);zone(C_MXB,MB_SEL<<4|t,x,mxY,w,19,0);}
static void mxNames(void){int t,o=cwin;if(!mxGeo())return;for(t=0;t<NT;t++)if(!slave(t))mxName(t);to(o);}
static void mxKnob(int t){int x=mxPx(t),y=FDY,H=FDH,v=mxVal(t),k=y+(H-KNH)*(64-v)/64,bg=t==trk?LIGHT:PANEL,i;rect(x+2,y,26,H,bg);rect(x+2,y+H,28,13,bg);
  for(i=0;i<5;i++)rect(x+4,y+KNH/2+(H-KNH)*i/4,22,1,DIM);rect(x+13,y+2,3,H-4,DARK);bevel(x+4,k,21,KNH,v==64?LIGHT:ACC,0);rect(x+6,k+KNH/2,17,1,DARK);txc(SMALL,x+1,y+H+2,28,num((v*100+32)/64),TXT);}
static void mxBtn(int b,int t,int c,int r,const char*s,int on,int col){int x=mxPx(t)+41,w=clampi((mxSw-44)/2,13,26),h=clampi(FDH/3-2,12,18);x+=c*(w+1);{int y=FDY+r*(h+2);bevel(x,y,w,h,on?col:PANEL,on);txc(h>14?BOLD:SMALL,x+1,y+(h-(h>14?11:8))/2,w-2,s,on?DARK:TXT);zone(C_MXB,b<<4|t,x,y,w,h,0);}}
static int sideOf(int t){int c=NT==4?song.ch[t]:t>2?3:t;return c==1||c==2;}
static void mxBtns(int t){mxBtn(MB_M,t,0,0,"M",uMute>>t&1,TC+3);mxBtn(MB_S,t,1,0,"S",uSolo>>t&1,TC+2);mxBtn(MB_D,t,0,1,"D",song.dly[t].on,TC+1);mxBtn(MB_F,t,1,1,"F",song.tflt[t]||song.tfx[t],TC);
  mxBtn(MB_LR,t,0,2,sideOf(t)?"R":"L",0,TC);mxBtn(MB_P,t,1,2,"P",song.pump[t].src!=0,ACC);}
static void mxStrip(int t){int x=mxPx(t),w=t==TRACKS?78:mxSw-1;if(t<TRACKS&&slave(t)){rect(x,mxY,w,mxHt,PANEL);rect(x+w,mxY,1,mxHt,DARK);txw(SMALL,x+5,mxY+8,w-8,TX("with track","mit Spur"),DIM);tx(SMALL,x+5,mxY+19,num(t),DIM);return;}
  rect(x,mxY,w,mxHt,t==trk?LIGHT:PANEL);rect(x+w,mxY,1,mxHt,DARK);if(t<TRACKS)mxName(t);else{rect(x,mxY,w,3,ACC);tx(BOLD,x+4,mxY+6,TX("Master","Gesamt"),TXT);}
  mxKnob(t);zone(C_MXF,t,x+2,FDY-1,28,FDH+14,0);frame(x+31,FDY,8,FDH,DARK,LIGHT);rect(x+32,FDY+1,6,FDH-2,FLD);mxO[t]=0;if(t<TRACKS)mxBtns(t);else{int h=clampi(FDH/3-2,12,18);bevel(x+42,FDY,33,h,ledNow()?TC+3:PANEL,ledNow());txc(h>14?BOLD:SMALL,x+43,FDY+(h-(h>14?11:8))/2,31,"LED",ledNow()?DARK:TXT);zone(C_LED,0,x+42,FDY,33,h,0);}}
/* Pegel: Anschlag klingt ab, gehaltene Toene mit Schleife bleiben stehen */
static int mxLev(int t){int l=0,v;for(v=t;v<=t+(dV(t)==2);v++){const Voice*q=&vo[v];int k=vuPeak[v],a=q->vol>64?64:q->vol;if(q->ln>1&&a&&k<44)k=44;k=k*a/64*gain(v)/64;if(k>l)l=k;}return l;}
static int mxT;
static void mxVu(void){int t,o=cwin,m=0;if(!mxGeo())return;if(trk!=mxT){t=mxT;mxT=trk;if(t<NT)mxStrip(t);mxStrip(trk);}for(t=0;t<=TRACKS;t++){int h,l,H=FDH-2,x=mxPx(t)+32,y=FDY+1,red,d;if(t>=NT&&t<TRACKS)continue;if(t<TRACKS){if(slave(t))continue;l=mxLev(t);if(l>m)m=l;}else l=m;
    h=l*H/64;if(h>H)h=H;if(h==mxO[t])continue;d=mxO[t];mxO[t]=h;red=H*7/8;if(h<d)rect(x,y+H-d,6,d-h,FLD);else{int a=d;if(a<red){int e=h<red?h:red;rect(x,y+H-e,6,e-a,TC+1);a=e;}if(h>a)rect(x,y+H-h,6,h-a,TC+3);}}to(o);}
static void mxDraw(void){int t,o=cwin,w=mxOpen(),x;if(!mxGeo())return;mxT=trk;zcmd(C_MXB);zcmd(C_MXF);zcmd(C_LED);zcmd(C_MIX);zcmd(C_MXDOCK);
  if(w==MAIN){rect(0,MB,SW,18,PANEL);rect(0,MB,SW,1,DARK);rect(0,MB+1,SW,1,LIGHT);for(t=0;t<2;t++){rect(SW/2-20,MB+4+t*3,40,1,DARK);rect(SW/2-20,MB+5+t*3,40,1,LIGHT);}rect(0,MB+17,SW,1,DARK);tx(BOLD,6,MB+4,TX("Mixer","Mischpult"),TXT);
    btn(C_MXDOCK,0,SW-124,MB+2,88,15,TX("As window","Als Fenster"),0);btn(C_MIX,0,SW-32,MB+2,28,15,"x",0);}
  else{rect(0,0,mxWd,24,PANEL);btn(C_MXDOCK,0,mxWd-134,3,128,18,TX("Dock at the bottom","Unten einblenden"),0);tx(SMALL,6,8,TX("F10 opens and closes","F10 öffnet und schließt"),TXT);}
  for(t=0;t<NT;t++)mxStrip(t);mxStrip(TRACKS);x=mxPx(TRACKS)+79;rect(x-85,mxY,6,mxHt,PANEL);rect(x,mxY,mxWd-x,mxHt,PANEL);
  if(mxWd-x>150){static const char*const h[6]={T2("M  mute,  S  solo","M  stumm,  S  solo"),T2("D  delay,  F  filter, effects","D  Delay,  F  Filter, Effekte"),T2("L R  side of the track","L R  Seite der Spur"),T2("P  pump with the bass drum","P  Pumpen zur Bassdrum"),T2("Right-click a fader: 100 %","Rechtsklick auf Regler: 100 %"),T2("LED  Amiga filter for all","LED  Amiga-Filter für alle")};for(t=0;t<6&&(t+1)*13+6<mxHt;t++)tx(SMALL,x+12,mxY+7+t*13,h[t],DIM);}
  to(o);}
static void drawPos(void);
static void mxShow(int dock,int on){if(wn[MXW].w)shutTool(MXW);cfg[14]=(cfg[14]&4)|(dock?on:2);to(MAIN);drawView();drawInfo();drawPos();if(!dock&&on)openTool(MXW);cfgD=frames|1;drawTools();}
static void mxSet(int t,int v){int o=cwin;char b[40],*p=b;v=clampi(v,0,64);if(v==mxVal(t))return;if(t==TRACKS)song.mast=v;else song.mix[t]=v;dirty=1;if(mxGeo())mxKnob(t);
  if(t==TRACKS)p=add(p,TX("Master","Gesamt"));else{p=add(p,TX("Track ","Spur "));p=add(p,num(t+1));}p=add(p,"  ");p=add(p,num((v*100+32)/64));add(p," %");status(b);to(o);}
static int mxMy(int w){return w==MAIN?scrY():scrY()-(s16)g16((u8*)wn[w].w+6)-wn[w].oy;}
static int mxAt(void){return 64-(mxMy(mxOpen())-mxGr-FDY)*64/(FDH-KNH);}
static void mxGrab(int t,int right){int y,k;if(!mxGeo())return;pushUndo();if(right){mxSet(t,64);return;}y=mxMy(mxOpen());k=FDY+(FDH-KNH)*(64-mxVal(t))/64;mxGr=y>=k-1&&y<=k+KNH?y-k:KNH/2;mxK=t;mxSet(t,mxAt());}
static void mxTick(void){if(mxK<0)return;if(!lmb){mxK=-1;to(MAIN);return;}if(mxGeo())mxSet(mxK,mxAt());to(MAIN);}
/* ---- Filter und Effekt der ganzen Spur: wirken beim Lesen der Noten (cellRaw), die gerechneten Samples entstehen hier ---- */
/* wie mxIns, aber Varianten einzelner Noten (z. B. Akkorde) getrennt */
static int mxRaw(int t,u8*l){int i,r,v,k,n=0;for(i=0;i<song.np;i++){const Part*p=&song.part[i];int e=song.drum[t]?0:insAt(i,t);if(p->trk!=t)continue;
    for(v=0;v<(p->tp2==NONE?1:2);v++)for(r=0;r<p->len;r++){const Cell*c=&cells[v?p->tp2:p->tp][p->off+r];int x;if(!c->note||c->note==NOTEOFF)continue;x=c->ins<NINS?c->ins:0;if(e&&(bI(x)!=e||!ins[x].len))x=e;if(!x)continue;for(k=0;k<n&&l[k]!=x;)k++;if(k==n)l[n++]=x;}}
  return n;}
static int mxFlt(int t,int quiet,int*last){static u8 l[NINS];int i,n=mxRaw(t,l),bad=0;if(last)*last=0;for(i=0;i<n;i++)if(ins[l[i]].len){int b=bI(l[i]),k=trkRec(l[i],t,1),s;if(k<=0||(s=vFind(b,k))){if(last&&k>0)*last=s;continue;}if(ins[b].pool){bad++;continue;}if(!quiet)status(TX("Calculating the sounds of this track...","Rechne die Klänge dieser Spur..."));s=varMake(b,k);if(!s)bad++;else if(last)*last=s;}return bad;}
static void mxApply(int t,const char*nm,int on){int bad,s;mxBad[t]=0;dirty=1;if(!on){status(nm);return;}bad=mxFlt(t,0,&s);
  if(bad){char b[240],*p=b;mxBad[t]=1;p=add(p,stB);p=add(p,"  (");p=add(p,num(bad));add(p,TX(" sounds unchanged)"," Klänge unverändert)"));status(b);}else if(s)varMsg(tr(nm),s);else status(nm);}
static void mxSetFlt(int t,int f){pushUndo();song.tflt[t]=f;mxApply(t,ftN[f],f);}
static void mxSetFx(int t,int x){pushUndo();song.tfx[t]=x;mxApply(t,fxN[x],x);}
/* ---- Einrechnen: die gerechneten Klaenge werden eigene Instrumente, Filter und Effekt der Spur sind danach wieder frei ---- */
static void mxBake(int t){static u8 l[NINS],to_[NINS];int i,k,n,r,v,m=0,many;Part*p;
  if(!song.tflt[t]&&!song.tfx[t]){status(TX("There is no filter or effect on this track","Auf dieser Spur liegt kein Filter und kein Effekt"));return;}
  if(song.drum[t])for(i=0;i<NT;i++)if(i!=t&&song.drum[i]){status(TX("Two drum tracks share their samples, so this cannot be rendered for one of them","Zwei Drumspuren teilen sich die Samples, deshalb geht Einrechnen hier nicht für eine allein"));return;}
  if(mxFlt(t,0,0)){status(TX("Not all sounds could be calculated, nothing was changed","Nicht alle Klänge ließen sich rechnen, nichts geändert"));return;}
  if(!yes(TX("Render filter and effect into the samples?\nThe original sounds stay in the instrument list,\nand you can add another effect on top.\nThis cannot be undone.","Filter und Effekt fest in die Samples rechnen?\nDie Originale bleiben in der Instrumentenliste,\nund du kannst danach noch einen Effekt darauflegen.\nDas lässt sich nicht zurücknehmen."),TX("Render|Cancel","Einrechnen|Abbrechen")))return;
  n=mxRaw(t,l);mset(to_,0,sizeof to_);for(i=0;i<n;i++){int s=trkVar(l[i],t);to_[l[i]]=s;if(s!=l[i])m++;}many=n>1;
  for(i=0;i<song.np;i++){p=&song.part[i];if(p->trk!=t)continue;for(k=0;k<song.np;k++)if(k!=i&&song.part[k].tp==p->tp&&(song.part[k].trk!=t||song.part[k].ins!=p->ins))break;       /* Inhalt auch anderswo benutzt: eigene Kopie */
    if(k<song.np){int w=newTp();if(w==NONE)return;mcpy(cells[w],cells[p->tp],sizeof cells[w]);for(k=0;k<song.np;k++)if(k!=i&&song.part[k].trk==t&&song.part[k].ins==p->ins&&song.part[k].tp==p->tp)song.part[k].tp=w;p->tp=w;}}
  stopPlay();Disable();{static u8 done[NTP/8+1];mset(done,0,sizeof done);for(i=0;i<song.np;i++){int e;p=&song.part[i];if(p->trk!=t)continue;e=song.drum[t]?0:insAt(i,t);
      for(v=0;v<(p->tp2==NONE?1:2);v++){int q=v?p->tp2:p->tp;if(done[q>>3]>>(q&7)&1)continue;done[q>>3]|=1<<(q&7);for(r=0;r<PROWS;r++){Cell*c=&cells[q][r];int x;if(!c->note||c->note==NOTEOFF)continue;x=c->ins<NINS?c->ins:0;if(e&&(bI(x)!=e||!ins[x].len))x=e;if(x&&to_[x])c->ins=to_[x];}}}}
  for(i=0;i<song.np;i++)if(song.part[i].trk==t&&song.part[i].ins)song.part[i].ins=many?0:to_[song.part[i].ins]?to_[song.part[i].ins]:song.part[i].ins;
  if(song.tins[t])song.tins[t]=many?0:to_[song.tins[t]]?to_[song.tins[t]]:song.tins[t];
  if(song.drum[t])for(i=0;i<KIT;i++)if(song.kit[i].ins&&to_[song.kit[i].ins])song.kit[i].ins=to_[song.kit[i].ins];
  for(i=0;i<n;i++)if(to_[l[i]]!=l[i])vB[to_[l[i]]]=vT[to_[l[i]]]=0;
  song.tflt[t]=song.tfx[t]=0;nUndo=nRedo=0;Enable();dirty=1;drawView();syncWins();{char b[70],*q=b;q=add(q,num(m));add(q,TX(" sounds rendered. Track effects are free again"," Klänge eingerechnet. Die Spureffekte sind wieder frei"));status(b);}}
/* Menue fuer Filter und Effekt einer Spur */
static void mxFxMenu(int t,int what){int i;popShut();if(what&1)for(i=0;i<NFT;i++)item(ftN[i],C_MXFLT,t<<4|i,song.tflt[t]==i);if(what==3)item(0,0,0,0);if(what&2)for(i=0;i<NFX;i++)item(fxN[i],C_MXFX,t<<4|i,song.tfx[t]==i);
  if(song.tflt[t]||song.tfx[t]){item(0,0,0,0);item(TX("Render into the samples...","In die Samples einrechnen..."),C_MXBAKE,t,0);}if(what&2&&!song.drum[t]){item(0,0,0,0);item(TX("Wide stereo on a second track","Breites Stereo auf zweiter Spur"),C_WIDE,t,0);item(TX("Ping-pong delay on a second track","Ping-Pong-Delay auf zweiter Spur"),C_PING,t,0);}popOpen(scrX()-20,scrY()-40,170);}
/* neue Klaenge auf einer gefilterten Spur nachziehen: reihum eine Spur je halber Sekunde */
static void mxSync(void){static int t;t=(t+1)%NT;if((song.tflt[t]||song.tfx[t])&&!slave(t)&&!mxBad[t]&&mxFlt(t,1,0))mxBad[t]=1;}
/* ---- links/rechts: der Amiga hat zwei Kanaele je Seite, also muss eine andere Spur tauschen ---- */
static void chQuiet(void){int v;hwOff(15);offLater=onNow=0;for(v=0;v<4;v++){vo[v].state=0;vo[v].dmaW=-1;vo[v].vol=0;vo[v].eFlag=0;}}
static void mxPan(int t){int u,b=-1,bs=-1;char c[90],*p=c;if(NT!=4){status(TX("Sides can only be swapped with 4 tracks: here tracks 4 and up share one Amiga channel","Seitentausch geht nur mit 4 Spuren: Ab Spur 4 teilen sich hier alle einen Amiga-Kanal"));return;}
  for(u=0;u<4;u++)if(sideOf(u)!=sideOf(t)){int s=(trkFree(u)?10:0)+(slave(u)||dV(u)==2?0:4)+(u==t+1)*2+(u==t-1);if(s>bs){bs=s;b=u;}}
  pushUndo();Disable();chQuiet();{u8 x=song.ch[t];song.ch[t]=song.ch[b];song.ch[b]=x;}Enable();dirty=1;p=add(p,TX("Track ","Spur "));p=add(p,num(t+1));p=add(p,sideOf(t)?TX(" right, in return track "," rechts, dafür Spur "):TX(" left, in return track "," links, dafür Spur "));p=add(p,num(b+1));add(p,sideOf(b)?TX(" right. The Amiga has two channels per side"," rechts. Der Amiga hat zwei Kanäle je Seite"):TX(" left. The Amiga has two channels per side"," links. Der Amiga hat zwei Kanäle je Seite"));status(c);}
/* ---- Pumpen ---- */
static int has(const char*s,const char*w){for(;*s;s++){int i=0;while(w[i]&&ci((u8)s[i])==ci((u8)w[i]))i++;if(!w[i])return 1;}return 0;}
static int isKick(int i){const char*n=ins[i].name;return has(n,"kick")||has(n,"bassdr")||has(n,"bass dr")||has(n,"bd")||has(n,"basedr");}
static int mxTrig(int t,u8*l){static u8 q[NINS];int u,i,k,n=0,m;for(u=0;u<NT;u++)if(u!=t&&!slave(u)){m=mxIns(u,q);for(i=0;i<m;i++){for(k=0;k<n&&l[k]!=q[i];)k++;if(k==n)l[n++]=q[i];}}return n;}
static int mxKick(int t){u8 l[NINS];int i,n=mxTrig(t,l);for(i=0;i<n;i++)if(isKick(l[i]))return l[i];return 0;}
static void mxPumpMenu(int t,int x,int y){static u8 l[NINS];Pump*p=&song.pump[t];int i,n=mxTrig(t,l),b=t<<10;static const char*const s[3]={T2("Weak","Schwach"),T2("Medium","Mittel"),T2("Strong","Stark")},*const q[4]={T2("Back after 1/16","Zurück nach 1/16"),T2("Back after 1/8","Zurück nach 1/8"),T2("Back after 3/16","Zurück nach 3/16"),T2("Back after 1/4","Zurück nach 1/4")};
  if(!n){status(TX("Pumping needs a sound on another track, such as a bass drum","Pumpen braucht einen Klang auf einer anderen Spur, zum Beispiel eine Bassdrum"));return;}
  popShut();item(TX("Pumping off","Pumpen aus"),C_MXP,b,!p->src);item(0,0,0,0);for(i=0;i<3;i++)item(s[i],C_MXP,b|1<<7|(22+i*20),p->src&&p->dep==22+i*20);item(0,0,0,0);for(i=0;i<4;i++)item(q[i],C_MXP,b|2<<7|(i+1),p->src&&p->len==i+1);item(0,0,0,0);
  for(i=0;i<n&&i<40;i++){item(insName(l[i]),C_MXP,b|3<<7|l[i],p->src==l[i]);it[itN-1].k=TX("Trigger","Auslöser");}popOpen(x,y,170);}
static void mxPump(int a){int t=a>>10&7,k=a>>7&7,v=a&127;Pump*p=&song.pump[t];pushUndo();if(!k)p->src=0;else{if(k==1)p->dep=v;else if(k==2)p->len=v;else p->src=v;
    if(!p->src){v=mxKick(t);if(!v){status(TX("No bass drum found on another track. Choose the trigger in the menu","Keine Bassdrum auf einer anderen Spur gefunden. Bitte im Menü den Auslöser wählen"));return;}p->src=v;}}
  dirty=1;if(!p->src)status(TX("Pumping off","Pumpen aus"));else{char b[70],*q=b;q=add(q,TX("Track ","Spur "));q=add(q,num(t+1));q=add(q,TX(" gets quieter with "," wird leiser bei "));add(q,insName(p->src));status(b);}}
static void mxCmd(int a,int right){int b=a>>4,t=a&15;if(t>=NT)return;switch(b){
  case MB_M:cmd(C_MUTE,t,0);return;case MB_S:cmd(C_SOLO,t,0);return;case MB_D:cmd(C_DLY,t|64,right);mxDraw();return;
  case MB_F:if(right){if(song.tfx[t])mxSetFx(t,0);mxSetFlt(t,0);break;}mxFxMenu(t,3);return;
  case MB_LR:mxPan(t);break;case MB_P:if(right&&song.pump[t].src){mxPump(t<<10);break;}mxPumpMenu(t,scrX()-20,scrY()-120);return;
  case MB_SEL:trk=t;if(view==1)heads();else if(!view){patHead();showAll();drawInfo();}break;}
  mxDraw();}
/* ---------- Spuren zu Akkorden zusammenfassen: gleichzeitige Noten mit demselben Klang werden eine Note mit gerechnetem Akkord ---------- */
static void noNote(Cell*c);
static void chOne(int i){int k,w;Part*p=&song.part[i];for(k=0;k<song.np;k++)if(k!=i&&song.part[k].tp==p->tp)break;if(k==song.np)return;w=newTp();if(w==NONE)return;mcpy(cells[w],cells[p->tp],sizeof cells[w]);p->tp=w;}
/* go = 0 nur zaehlen; liefert die Zahl der Akkorde, *df = gleichzeitig, aber anderer Klang, *wd = zu weit auseinander */
static int chHas;                                                /* Noten, die schon ein Akkord sind */
static int chRun(int go,int*df,int*wd){chHas=0;Part*p=&song.part[sel];int r,t,n=0,T=p->trk;for(r=0;r<p->len;r++){Cell a,b,*c=&cells[p->tp][p->off+r];int lo,hi,k,id,s,i0,ab=p->st+r,use=0;u32 m;static u8 nt[TRACKS];if(!isHit(c))continue;if(findCell(ab,T,&k)!=c)continue;cellRaw(ab,T,&a);i0=bI(a.ins);lo=hi=a.note;
    for(t=0;t<NT;t++){nt[t]=0;if(t==T||song.drum[mst(t)])continue;cellRaw(ab,t,&b);if(!isHit(&b))continue;if(bI(b.ins)!=i0){++*df;continue;}if(rec[vB[b.ins]?vT[b.ins]:0].c)continue;nt[t]=b.note;use++;if(b.note<lo)lo=b.note;if(b.note>hi)hi=b.note;}
    if(rec[vB[a.ins]?vT[a.ins]:0].c){chHas++;continue;}if(!use)continue;if(hi-lo>24){++*wd;continue;}n++;if(!go)continue;
    m=1|1<<(a.note-lo);for(t=0;t<NT;t++)if(nt[t])m|=1<<(nt[t]-lo);if(m==1)id=0;else{int i,f=-1,u;for(i=1;i<NCHD;i++)if(chM[i]==m)f=i;for(i=0;i<NOWN&&f<0;i++)if(chMask(32+i)==m)f=32+i;for(i=0;i<NOWN&&f<0;i++){for(u=1;u<NINS;u++)if(vB[u]&&rec[vT[u]].c==32+i)break;if(u==NINS)f=32+i;}
      if(f<0){status(TX("Stopped: only 12 own chords fit into a song","Angehalten: Nur 12 eigene Akkorde passen in einen Song"));return n-1;}if(f>=32){u32 q=m>>1;song.chd[f-32][0]=q>>16;song.chd[f-32][1]=q>>8;song.chd[f-32][2]=q;}
      {const Rec*q=&rec[c->ins<NINS&&vB[c->ins]==i0?vT[c->ins]:0];id=recGet(q->f,q->x,f,1);}if(id<0)return n-1;}
    s=id?varMake(i0,id):i0;if(!s)return n-1;Disable();c->ins=s;c->note=unTrn(lo-song.ttrn[T],p->trn);for(t=0;t<NT;t++)if(nt[t]){Cell*q=findCell(ab,t,&k);if(q)noNote(q);}Enable();}
  return n;}
static void chJoin(void){int i,r,n,df=0,wd=0,t,f=0;char b[110],*p=b;u8 had[TRACKS];if(sel<0){status(TX("Click a part first","Erst einen Part anklicken"));return;}if(song.drum[song.part[sel].trk]){status(TX("Chords are for notes, not for drums","Akkorde gibt es für Noten, nicht für Drums"));return;}
  n=chRun(0,&df,&wd);if(!n){status(chHas?TX("These notes already are chords","Diese Noten sind schon Akkorde"):df?TX("The notes at the same time use a different sound. Chords need the same instrument","Die gleichzeitigen Noten haben einen anderen Klang. Für Akkorde muss es dasselbe Instrument sein"):wd?TX("The notes are more than two octaves apart","Die Noten liegen mehr als zwei Oktaven auseinander"):TX("No other track has notes at the same time as this part","Keine andere Spur hat gleichzeitig mit diesem Part Noten"));return;}
  p=add(p,num(n));add(p,TX(" notes become chords on one track.\nThis cannot be undone."," Noten werden zu Akkorden auf einer Spur.\nDas lässt sich nicht zurücknehmen."));if(!yes(b,TX("Join|Cancel","Zusammenfassen|Abbrechen")))return;
  stopPlay();status(TX("Calculating the chords...","Rechne die Akkorde..."));for(t=0;t<NT;t++)had[t]=!trkFree(t);{Part*q=&song.part[sel];chOne(sel);q=&song.part[sel];for(i=0;i<song.np;i++)if(i!=sel&&!song.drum[song.part[i].trk]&&song.part[i].st<q->st+q->len&&song.part[i].st+song.part[i].len>q->st)chOne(i);}
  stB[0]=0;n=chRun(1,&df,&wd);{char e[2];e[0]=stB[0];e[1]=0;nUndo=nRedo=0;Disable();for(i=song.np-1;i>=0;i--)if(i!=sel&&song.part[i].trk!=song.part[sel].trk&&!song.drum[song.part[i].trk]){const Part*q=&song.part[i];for(r=0;r<q->len;r++){const Cell*c=&cells[q->tp][q->off+r];if(isHit(c)||c->fx)break;}if(r==q->len&&q->st<song.part[sel].st+song.part[sel].len&&q->st+q->len>song.part[sel].st){delPart(i);if(i<sel)sel--;}}partsChanged();Enable();
    dirty=1;drawView();drawInfo();p=b;p=add(p,num(n));p=add(p,TX(" chords"," Akkorde"));for(t=0;t<NT;t++)if(had[t]&&trkFree(t)){p=add(p,f++?", ":TX(". Free now: track ",". Wieder frei: Spur "));p=add(p,num(t+1));}if(e[0]&&e[0]!='R'&&e[0]!='C'){p=add(p,". ");}status(b);}}
/* ---------- Spur hinzufuegen: freie Spur zeigen oder genau sagen, warum es nicht geht und was hilft ---------- */
static int trkApart(int a,int b){int i,j,x=0,y=0;if(song.drum[a]||song.drum[b]||slave(a)||slave(b))return 0;for(i=0;i<song.np;i++)if(song.part[i].trk==a){const Part*p=&song.part[i];x=1;for(j=0;j<song.np;j++)if(song.part[j].trk==b){const Part*q=&song.part[j];y=1;if(p->st<q->st+q->len&&q->st<p->st+p->len)return 0;}}return x&&y;}
static void addTrack(void){static char b[420];char*p=b;int t,a,c=0,d=0,v;for(t=0;t<NT&&!trkFree(t);)t++;
  if(t<NT){trk=t;if(view!=1)setView(1);heads();{char s[70],*q=s;q=add(q,TX("Track ","Spur "));q=add(q,num(t+1));add(q,TX(" is free and selected now"," ist frei und jetzt gewählt"));status(s);}return;}
  for(a=0;a<NT&&!d;a++)for(t=a+1;t<NT;t++)if(trkApart(a,t)){c=a+1;d=t+1;break;}
  if(NT==4)p=add(p,TX("All 4 tracks are in use. The Amiga only has\n4 sound channels, one track needs one channel.\n","Alle 4 Spuren sind belegt. Der Amiga hat nur\n4 Tonkanäle, jede Spur braucht einen davon.\n"));
  else if(NT==7)p=add(p,TX("All 7 tracks are in use. TFMX does not allow\nmore than 7, 8 tracks only exist as MOD.\n","Alle 7 Spuren sind belegt. TFMX erlaubt nicht\nmehr als 7, 8 Spuren gibt es nur als MOD.\n"));
  else p=add(p,TX("All 8 tracks are in use. More than 8 would be\ntoo much computing for an A1200.\n","Alle 8 Spuren sind belegt. Mehr als 8 wären\nfür einen A1200 zu viel Rechenarbeit.\n"));
  if(d){p=add(p,TX("\nTip: tracks ","\nTipp: Spur "));p=add(p,num(c));p=add(p,TX(" and "," und "));p=add(p,num(d));p=add(p,TX(" never play at the same\ntime. Drag their parts onto one track.\n"," spielen nie gleichzeitig.\nZieh ihre Parts auf eine gemeinsame Spur.\n"));}
  else p=add(p,TX("\nTip: put drums on one drum track, it plays\ntwo hits at once using two tracks.\n","\nTipp: Drums auf eine Drumspur legen, sie spielt\nmit zwei Spuren zwei Schläge gleichzeitig.\n"));
  if(NT==4){p=add(p,TX("\nWith 7 or 8 tracks the CPU mixes tracks 4 and up.\nThat sounds a little rougher, 7 tracks are saved\nas TFMX only and 8 tracks as MOD only.","\nMit 7 oder 8 Spuren mischt der Prozessor ab Spur 4.\nDas klingt etwas rauer. 7 Spuren lassen sich nur als\nTFMX speichern, 8 Spuren nur als MOD."));
    v=yesN(b,TX("7 tracks|8 tracks|Cancel","7 Spuren|8 Spuren|Abbrechen"));}
  else if(NT==7){v=yesN(b,TX("8 tracks (MOD)|Cancel","8 Spuren (MOD)|Abbrechen"))?2:0;}else{yesN(b,"OK");v=0;}
  if(v){t=NT;setMode(v);trk=t<NT?t:0;if(view!=1)setView(1);heads();}}
