/* ---------- Inspektor ----------
   Links neben Spuren und Noten: alles, was fuer die gewaehlte Spur gilt (cfg[14] Bit 2). Im Pattern ausgeblendet, dort zaehlt jede Spaltenbreite. */
enum {IN_KIND,IN_EDIT,IN_M,IN_S,IN_LR,IN_FLT,IN_DLY,IN_DON,IN_PMP,IN_PON,IN_CLOSE,IN_SW,IN_FX};
static u32 inSig,inMix; static int inFy;
static u32 inHash(void){int t=mst(trk);const Pump*p=&song.pump[t];const Dly*d=&song.dly[t];u32 h=t+1;int k=song.tins[t];
#define HH(v) h=h*33+(u32)(v)
  HH(song.drum[t]);HH(k);HH(ins[k].len);HH(ins[k].name[0]);HH(ins[k].name[1]);HH(uMute);HH(uSolo);HH(sideOf(t));HH(song.tflt[t]);HH(song.tfx[t]);HH(d->on);HH(d->time);HH(d->vol);HH(d->rep);HH(p->src);HH(p->dep);HH(p->len);HH(song.ttrn[t]);HH(song.toff[t]);HH(song.swing);HH(song.speed);HH(song.bpm);HH(NT);HH(cfg[11]);return h;}
static void inFader(void){int t=mst(trk),w=INW-66,v=song.mix[t],x=10,y=inFy;rect(4,y-1,INW-8,19,PANEL);rect(x,y+7,w,3,DARK);bevel(x+(w-13)*v/64,y,13,17,v==64?LIGHT:ACC,0);rect(x+(w-13)*v/64+6,y+3,1,11,DARK);{char b[8],*p=b;p=add(p,num((v*100+32)/64));add(p," %");txc(SMALL,x+w+4,y+4,44,b,TXT);}zone(C_INFD,0,4,y-1,w+12,19,0);}
static void inHead(int y,const char*s){rect(4,y,INW-10,14,FLD);tx(BOLD,9,y+1,s,LCD);}
/* Effektzeile: links Schalter, rechts Name und Werte, ein Klick oeffnet die Einstellung */
static void inFx(int y,int on,int cOn,int cOpen,const char*s,const char*v){bevel(6,y,18,17,on?ACC:PANEL,on);rect(11,y+5,8,7,on?DARK:DIM);zone(C_INB,cOn,6,y,18,17,0);bevel(25,y,INW-33,17,PANEL,0);tx(UI,30,y+3,s,TXT);txw(SMALL,30+tw(UI,s)+6,y+5,INW-52-tw(UI,s),v,DIM);tri(INW-18,y+7,4,1,TXT);zone(C_INB,cOpen,25,y,INW-33,17,0);}
static void inDraw(void){int t=mst(trk),o=cwin,y=CY,k=song.tins[t],d=song.drum[t],W=INW;char b[40],*p;static const char*const pd[4]={"1/16","1/8","3/16","1/4"};if(!wn[MAIN].w)return;to(MAIN);{int c;for(c=C_INB;c<=C_IOFF;c++)zcmd(c);}if(!INW){to(o);return;}
  inSig=inHash();inMix=song.mix[t];rect(0,CY,W,MB-CY,PANEL);rect(W-2,CY,1,MB-CY,LIGHT);rect(W-1,CY,1,MB-CY,DARK);rect(0,y,W-2,4,TC+(t&3));y+=8;
  p=add(b,TX("Track ","Spur "));p=add(p,num(t+1));if(d==2){p=add(p," + ");add(p,num(t+2));}tx(BIG,8,y,b,TXT);bevel(W-24,y,17,15,PANEL,0);txc(BOLD,W-23,y+2,15,"x",TXT);zone(C_INB,IN_CLOSE,W-24,y,17,15,0);y+=22;
  bevel(6,y,W-33,17,PANEL,0);txw(UI,11,y+3,W-54,d?"Drums":k?insName(k):TX("Per note","je Note"),TXT);tri(W-39,y+7,4,1,TXT);zone(C_INB,IN_KIND,6,y,W-33,17,0);{u8 l;int n=trkIns(t,&l,1);bevel(W-26,y,18,17,PANEL,0);edIcon(d?2:n&&isSid(l),W-23,y+4,n?TXT:DIM);zone(C_INB,IN_EDIT,W-26,y,18,17,0);}y+=23;
  inHead(y,TX("Channel","Kanal"));y+=18;inFy=y;inFader();y+=22;
  {int w=(W-18)/3;bevel(6,y,w,17,uMute>>t&1?TC+3:PANEL,uMute>>t&1);txc(BOLD,7,y+3,w-2,"M",uMute>>t&1?DARK:TXT);zone(C_INB,IN_M,6,y,w,17,0);bevel(8+w,y,w,17,uSolo>>t&1?TC+2:PANEL,uSolo>>t&1);txc(BOLD,9+w,y+3,w-2,"S",uSolo>>t&1?DARK:TXT);zone(C_INB,IN_S,8+w,y,w,17,0);
   bevel(10+2*w,y,w,17,PANEL,0);txc(UI,11+2*w,y+3,w-2,sideOf(t)?TX("Right","Rechts"):TX("Left","Links"),NT==4?TXT:DIM);zone(C_INB,IN_LR,10+2*w,y,w,17,0);}y+=23;
  inHead(y,TX("Notes","Noten"));y+=18;tx(UI,8,y+3,TX("Transpose","Transponieren"),d?DIM:TXT);spin(C_ITRN,W-58,y,50,sgn(song.ttrn[t]));y+=20;
  tx(UI,8,y+3,TX("Shift","Versatz"),TXT);spin(C_IOFF,W-58,y,50,sgn(song.toff[t]));{int ms=song.toff[t]*2500/(song.bpm?song.bpm:125);p=add(b,sgn(ms));add(p," ms");tx(SMALL,W-62-tw(SMALL,b),y+5,b,DIM);}y+=20;
  tx(UI,8,y+3,TX("Swing (song)","Swing (Song)"),TXT);{static const char*const n[2]={"1/16","1/8"};p=b;if(song.swing&15){p=add(p,n[song.swing>>4]);p=add(p," ");add(p,num(song.swing&15));}else add(p,TX("off","aus"));}bevel(W-58,y,50,17,PANEL,0);txw(SMALL,W-54,y+5,34,b,TXT);tri(W-20,y+7,4,1,TXT);zone(C_INB,IN_SW,W-58,y,50,17,0);y+=23;
  inHead(y,TX("Effects","Effekte"));y+=18;
  {const char*f=tr(ftN[song.tflt[t]]);inFx(y,song.tflt[t]!=0,IN_FLT,IN_FLT,"Filter",song.tflt[t]?f:"");}y+=19;
  {const char*f=tr(fxN[song.tfx[t]]);inFx(y,song.tfx[t]!=0,IN_FX,IN_FX,TX("Sound","Klang"),song.tfx[t]?f:"");}y+=19;
  {const Dly*q=&song.dly[t];p=b;*p=0;if(q->on){p=add(p,frac(q->time));p=add(p,"  ");p=add(p,num(q->vol));add(p,"%");}inFx(y,q->on,IN_DON,IN_DLY,"Delay",b);}y+=19;
  {const Pump*q=&song.pump[t];p=b;*p=0;if(q->src){p=add(p,pd[clampi(q->len-1,0,3)]);p=add(p,"  ");add(p,insName(q->src));}b[39]=0;inFx(y,q->src!=0,IN_PON,IN_PMP,TX("Pump","Pumpen"),b);}
  to(o);}
static void inTick(void){int o=cwin;if(!INW)return;if(inHash()!=inSig){inDraw();return;}if(inMix!=song.mix[mst(trk)]){inMix=song.mix[mst(trk)];to(MAIN);inFader();to(o);}}
static void inCmd(int a,int right){int t=mst(trk);switch(a){
  case IN_KIND:cmd(C_TINSPOP,t,0);return;case IN_EDIT:cmd(C_EDINS,t,right);return;case IN_M:cmd(C_MUTE,t,0);return;case IN_S:cmd(C_SOLO,t,0);return;case IN_LR:mxPan(t);break;
  case IN_FLT:if(right)mxSetFlt(t,0);else{mxFxMenu(t,1);return;}break;case IN_FX:if(right)mxSetFx(t,0);else{mxFxMenu(t,2);return;}break;case IN_DLY:cmd(C_DLY,t,1);return;case IN_DON:cmd(C_DLY,t|64,0);return;case IN_PMP:mxCmd(MB_P<<4|t,0);return;case IN_PON:mxCmd(MB_P<<4|t,song.pump[t].src!=0);return;
  case IN_CLOSE:cmd(C_INSP,0,0);return;
  case IN_SW:{static const char*const n[6]={T2("1/16 light","1/16 leicht"),T2("1/16 medium","1/16 mittel"),T2("1/16 strong","1/16 stark"),T2("1/8 light","1/8 leicht"),T2("1/8 medium","1/8 mittel"),T2("1/8 strong","1/8 stark")};int i;popShut();item(TX("No swing","Kein Swing"),C_SWING,0,!song.swing);item(0,0,0,0);
      for(i=0;i<6;i++){int v=i<3?i+1:16|(i-2+(i==5));if((v&15)<song.speed)item(n[i],C_SWING,v,song.swing==v);}popOpen(scrX()-20,scrY()-30,130);return;}}
  mxDraw();}
static int inGr; static int inK;
static void inGrab(int right){int w=INW-66,x=scrX(),k=10+(w-13)*song.mix[mst(trk)]/64;pushUndo();if(right){mxSet(mst(trk),64);return;}inGr=x>=k&&x<k+13?x-k:6;inK=1;}
static void inDrag(void){int w=INW-66;if(!inK)return;if(!lmb||!INW){inK=0;return;}mxSet(mst(trk),(scrX()-inGr-10)*64/(w-13));}
/* Werte der Spur */
static void inTrn(int d){int t=mst(trk),v=clampi(song.ttrn[t]+d,-24,24);char b[60],*p=b;if(song.drum[t]){status(TX("Drums: tune each sample in the drum editor, arrow next to its name","Drums: Tonhöhe je Sample im Drum-Editor, Pfeil neben dem Namen"));return;}if(v==song.ttrn[t])return;pushUndo();song.ttrn[t]=v;dirty=1;p=add(p,TX("Track ","Spur "));p=add(p,num(t+1));p=add(p,TX(" plays "," spielt "));p=add(p,sgn(v));add(p,TX(" semitones"," Halbtöne"));status(b);if(!view)showAll();}
static void inOff(int d){int t=mst(trk),m=song.speed-1,v=clampi(song.toff[t]+d,-m,m);char b[70],*p=b;if(v==song.toff[t]&&d){if(!m)status(TX("No room for a shift: the song speed is 1 tick per row","Kein Platz für Versatz: Der Song hat nur 1 Takt je Zeile"));return;}pushUndo();song.toff[t]=v;dirty=1;p=add(p,TX("Track ","Spur "));p=add(p,num(t+1));if(!v)add(p,TX(" plays exactly on the grid"," spielt genau im Raster"));else{p=add(p,TX(" plays "," spielt "));p=add(p,num((v<0?-v:v)*2500/song.bpm));add(p,v<0?TX(" ms earlier"," ms früher"):TX(" ms later"," ms später"));}status(b);}
