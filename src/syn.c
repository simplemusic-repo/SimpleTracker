/* ---------- SID-Synthesizer: Fenster im Stil eines Plugins ---------- */
#define SYR 204                  /* linke Kante der Regler */
static int lmb,frames; static int scrX(void); static int scrY(void); static void popShut(void); static void popOpen(int x,int y,int minw); static void item(const char*l,int c,int a,int on); static void setIns(int v);
static List lSyn; static int syG,syK=-1,syY,syV,syWant,syT,syLast,syCost;
static const char*const syW[6]={T2("Triangle","Dreieck"),T2("Saw","Säge"),T2("Pulse","Puls"),T2("Noise","Rauschen"),T2("Tri+Pulse","Drei+Puls"),T2("Saw+Pulse","Säge+Puls")};
static const char*const syO[7]={T2("Off","Aus"),T2("Slight detune","Leicht verstimmt"),T2("Strong detune","Stark verstimmt"),T2("Octave down","Oktave tiefer"),T2("Fifth up","Quinte höher"),T2("Ring modulation","Ringmodulation"),"Sync"};
static const char*const syA[15]={T2("Off","Aus"),T2("Major","Dur"),T2("Minor","Moll"),T2("Octave","Oktave"),T2("Fifth","Quinte"),T2("Major + octave","Dur + Oktave"),T2("Minor + octave","Moll + Oktave"),"Sus 4",T2("Dominant 7","Dur 7"),T2("Minor 7","Moll 7"),T2("Major 7","Maj 7"),T2("Diminished","Vermindert"),T2("Augmented","Übermäßig"),T2("Major, inverted","Dur, Umkehrung"),T2("Minor, inverted","Moll, Umkehrung")};
static const char*const syF[4]={T2("Off","Aus"),T2("Low-pass","Tiefpass"),T2("Band-pass","Bandpass"),T2("High-pass","Hochpass")};
static const char*const syX[3]={T2("None","Ohne"),T2("Noise","Rauschen"),"Snare"}; static const char*const syOk[3]={T2("Low","Tief"),"Normal",T2("High","Hoch")};
static const struct {const char*l;u8 lo,hi;} syKn[14]={{T2("Pulse width","Pulsbreite"),5,95},{T2("PWM depth","Wandern"),0,45},{T2("PWM rate","Tempo"),1,20},{"Cutoff",0,100},{T2("Resonance","Resonanz"),0,100},{T2("Env amount","Verlauf"),0,200},{T2("Env time","Dauer"),1,60},
 {"Attack",0,250},{"Decay",0,250},{"Sustain",0,64},{"Release",0,250},{T2("Pitch drop","Tonfall"),0,100},{T2("Length","Länge"),0,90},{T2("Arp speed","Arp-Tempo"),1,6}};
static int synOk(void){return sid[curIns].on&&ins[curIns].len;}
static u8*synP(int k){Sid*s=&sid[curIns];u8*const p[14]={&s->pw,&s->pwd,&s->pwr,&s->cut,&s->res,&s->fen,&s->ftm,0,0,0,0,&s->drop,&s->dur,&s->sp};return p[k];}
static int synGet(int k){int e[4];if(k>=7&&k<11){envOf(&ins[curIns],e);return e[k-7];}return *synP(k);}
static const char*synTxt(int k,int v){static char b[14];char*p=b;
  if(k==2){p=add(p,num(v/2));p=add(p,v&1?".5 Hz":" Hz");}
  else if(k==12&&!v)add(p,TX("endless","endlos"));
  else if(k==6||k==7||k==8||k==10||k==12){v*=20;if(v<1000){p=add(p,num(v));add(p," ms");}else{p=add(p,num(v/1000));p=add(p,".");p=add(p,num(v%1000/100));add(p," s");}}
  else if(k==5)add(p,sgn(v-100));else if(k==9){p=add(p,num(v*100/64));add(p,"%");}else if(k==13){p=add(p,num(v*20));add(p," ms");}else if(k<5||k==11){p=add(p,num(v));add(p,"%");}
  return b;}
/* Drehregler: Scheibe aus waagerechten Streifen, Zeiger aus Punkten */
static const s8 synSin[28]={-45,-52,-58,-62,-64,-64,-61,-57,-50,-42,-33,-23,-12,0,0,12,23,33,42,50,57,61,64,64,62,58,52,45};
static const s8 synCos[28]={-45,-37,-28,-17,-6,6,18,29,40,48,55,60,63,64,64,63,60,55,48,40,29,18,6,-6,-17,-28,-37,-45};
static void synKnob(int k){static const u8 r[15]={5,8,9,11,11,12,13,13,13,12,11,11,9,8,5};int o=cwin,x=SYR+k%7*53,y=k<7?140:222,i,v=synGet(k),n=(v-syKn[k].lo)*27/(syKn[k].hi-syKn[k].lo),cx=x+26,cy=y+14;to(SID);
  rect(x,y,53,50,PANEL);
  for(i=0;i<15;i++){rect(cx-r[i]-1,y+i*2-0,2*r[i]+2,2,DARK);}
  for(i=1;i<14;i++){int w=r[i]-2;rect(cx-w,y+i*2,2*w,2,i<4?LIGHT:BG2);}
  for(i=5;i<12;i++)rect(cx-1+synSin[n]*i/64,cy-1-synCos[n]*i/64,2,2,ACC);
  txc(SMALL,x,y+30,53,syKn[k].l,TXT);txc(SMALL,x,y+40,53,synTxt(k,v),TXT);
  zone(C_SYK,k,x+6,y-1,41,51,0);to(o);}
static void synWave(void){int o=cwin,i,x=SYR,y=50,w=371,h=56,m=y+h/2,a,b=0;Ins*q=&ins[curIns];u32 at;to(SID);frame(x,y,w,h,DARK,LIGHT);rect(x+1,y+1,w-2,h-2,FLD);rect(x+1,m,w-2,1,DIM);
  if(synOk()&&q->data){at=sid[curIns].dur?0:q->ls;for(i=0;i<w-2;i++){u32 p=at+(sid[curIns].okt?i:i*2);if(p>=q->len)break;a=q->data[p]*(h/2-3)/128;if(!i)b=a;{int l=a<b?a:b,z=a<b?b:a;rect(x+1+i,m-z,1,z-l+1,ACC);}b=a;}}
  to(o);}
static void synHead(void){int o=cwin;char b[40],*p=b;to(SID);frame(8,8,344,34,DARK,LIGHT);rect(9,9,342,32,FLD);
  if(synOk()){txw(BIG,16,11,328,ins[curIns].name,LCD);p=add(p,"Instrument ");p=add(p,hex2(curIns));p=add(p,"   ");p=add(p,num(ins[curIns].len));add(p," Bytes");tx(SMALL,16,28,b,DIM);}
  else{tx(UI,16,12,TX("Choose a sound from the list.","Einen Klang aus der Liste wählen."),LCD);tx(SMALL,16,27,TX("It goes into a free instrument, your samples stay.","Er kommt in ein freies Instrument, deine Samples bleiben."),DIM);}to(o);}
static void synDrop(int i,int x,int y,int w,const char*l,const char*v){tx(SMALL,x+1,y,l,TXT);drop(C_SYPOP,i,x,y+10,w,v,1);}
static void synRight(void){int i,o=cwin;Sid*s=&sid[curIns];to(SID);synHead();synWave();
  if(!synOk()){rect(SYR,108,372,258,PANEL);{int k=0,j;for(j=0;j<nz;j++)if(zn[j].win!=SID||(zn[j].cmd!=C_SYK&&zn[j].cmd!=C_SYW&&zn[j].cmd!=C_SYPOP&&zn[j].cmd!=C_SYRND&&zn[j].cmd!=C_SYNEW))zn[k++]=zn[j];nz=k;}to(o);return;}
  for(i=0;i<6;i++)btn(C_SYW,i,SYR+i*62,112,61,20,syW[i],s->wave==i);
  for(i=0;i<14;i++)synKnob(i);
  synDrop(0,SYR,192,122,TX("Second voice","Zweite Stimme"),syO[s->osc2]);synDrop(1,SYR+126,192,122,"Arpeggio",syA[s->arp]);synDrop(2,SYR+252,192,119,"Filter",syF[s->flt]);
  synDrop(3,SYR,276,122,TX("Attack type","Anschlag"),syX[s->atk]);synDrop(4,SYR+126,276,122,TX("Octave","Oktave"),syOk[s->okt]);
  btn(C_SYRND,0,SYR,322,122,20,TX("Random","Zufall"),0);btn(C_SYNEW,0,SYR+126,322,122,20,TX("As new instrument","Als neues Instrument"),0);btn(C_OK,SID,SYR+252,322,119,20,TX("Done","Fertig"),0);
  to(o);}
static void rowSyn(List*l,int i,int y){txw(UI,l->x+5,y,l->w-24,sidP[sidA[syG]+i].n,i==l->sel?DARK:TXT);}
static void synGroups(void){int i,o=cwin;to(SID);for(i=0;i<NSG;i++)btn(C_SYG,i,8+i%3*62,50+i/3*22,61,20,sidG[i],syG==i);to(o);}
static void pickSyn(int dbl);
static void synList(void){lSyn.win=SID;lSyn.x=9;lSyn.y=97;lSyn.w=184;lSyn.rows=20;lSyn.row=rowSyn;lSyn.pick=pickSyn;lSyn.n=sidA[syG+1]-sidA[syG];if(lSyn.sel>=lSyn.n)lSyn.sel=lSyn.n-1;lSyn.top=clampi(lSyn.top,lSyn.sel-lSyn.rows+1,lSyn.sel);lSyn.top=clampi(lSyn.top,0,lSyn.n>lSyn.rows?lSyn.n-lSyn.rows:0);lsDraw(&lSyn);}
static void drawSyn(void){int w=wn[SID].iw,h=wn[SID].ih;if(!wn[SID].w)return;to(SID);zclr(SID);rect(0,0,w,h,PANEL);
  btn(C_SYSTEP,-1,358,8,30,34,"<",0);btn(C_SYSTEP,1,390,8,30,34,">",0);tx(BIG,438,9,"SIMPLE SID",TXT);tx(SMALL,438,28,TX("256 sounds, three filters","256 Klänge, drei Filter"),DIM);
  synGroups();synList();synRight();to(MAIN);}
/* Sample aus den Einstellungen von Instrument i rechnen; 0 = kein Speicher */
static int sidMake(int i){Sid s=sid[i];s16*t;s8*d;u32 n,ls,ll,k,t0=ticks;int pk=1,dc=0,v;
  t=(s16*)AllocMem(SID_MAX*2,ANY);if(!t){status(TX("Not enough memory","Zu wenig Speicher"));return 0;}
  n=sidRender(&s,t,&ls,&ll);if(ll){for(k=ls;k<ls+ll;k++)dc+=t[k]>>2;dc=dc/(s32)ll*4;}
  for(k=0;k<n;k++){v=t[k]-dc;if(v<0)v=-v;if(v>pk)pk=v;}
  d=(s8*)AllocMem(n,CHIP);if(!d){FreeMem(t,SID_MAX*2);status(TX("Not enough chip RAM","Zu wenig Chip-RAM"));return 0;}
  for(k=0;k<n;k++)d[k]=(t[k]-dc)*124/pk;FreeMem(t,SID_MAX*2);
  if(bakN==i)smpKeep(1);if(ins[i].own||ins[i].pool)ins[i].own=ins[i].pool=0;edPut(i,d,n,ls,ll);sid[i]=s;sid[i].on=1;syCost=ticks-t0;lg("sid ",syCost<<16|n);return 1;}
/* Ziel: das aktuelle Instrument, wenn es leer ist oder schon ein SID-Klang; sonst das naechste freie */
static int synDst(void){int i=curIns,k;if(sid[i].on||(!ins[i].len&&!ins[i].own))return i;for(k=1;k<NINS;k++){int p;for(p=0;p<KIT&&song.kit[p].ins!=k;)p++;if(!ins[k].len&&!ins[k].own&&p==KIT)return k;}status(TX("All instruments are in use","Alle Instrumente belegt"));return 0;}
static void synShow(void){synRight();drawTrans();if(wn[LST].w)drawLst();if(wn[SND].w)drawSnd();if(wn[MAC].w)drawMac();to(MAIN);if(view==1)heads();else if(view==2&&drumSel())drumAll();to(MAIN);}
static void pickSyn(int dbl){int p=sidA[syG]+lSyn.sel,i=synDst();Ins*q;Sid old;if(!i)return;old=sid[i];sid[i]=sidP[p].s;if(!sidMake(i)){sid[i]=old;return;}
  q=&ins[i];mset(q->name,0,22);{const char*n=tr(sidP[p].n);mcpy(q->name,n,mn64(slen(n),21));}q->vol=64;q->trans=q->fine=0;q->decS=q->decT=q->rel=0;q->env=1;q->atk=sidP[p].e[0];q->dcy=sidP[p].e[1];q->sus=sidP[p].e[2];q->rls=sidP[p].e[3];
  q->vDel=sidP[p].v[0];q->vSpd=sidP[p].v[1];q->vDep=sidP[p].v[2];if(curIns!=i)curIns=i;eFix();setMacro(i);syWant=0;synShow();status("");hear(25,i);}
static void synStep(int d){int n=lSyn.sel+d;if(n<0){syG=(syG+NSG-1)%NSG;lSyn.sel=999;synGroups();synList();}else if(n>=lSyn.n){syG=(syG+1)%NSG;lSyn.sel=lSyn.top=0;synGroups();synList();}else lsSel(&lSyn,n);pickSyn(0);}
static void synGroup(int g){syG=(g+NSG)%NSG;lSyn.sel=lSyn.top=0;synGroups();synList();pickSyn(0);}
static void synSet(int k,int v){v=clampi(v,syKn[k].lo,syKn[k].hi);if(v==synGet(k))return;if(k>=7&&k<11)envSet(k-7,v);else{*synP(k)=v;syWant=1;}syLast=frames;dirty=1;synKnob(k);to(MAIN);}
/* laeuft mit jedem Bild: Regler ziehen, dann neu rechnen. Auf schnellen Rechnern schon beim Ziehen, sonst beim Loslassen */
static void synTick(void){if(syK>=0){int d=syY-scrY();if(!lmb){int k=syK;syK=-1;if(k>=7&&k<11)hear(25,curIns);}else synSet(syK,syV+d*(syKn[syK].hi-syKn[syK].lo)/(d>-400&&syKn[syK].hi-syKn[syK].lo<30?90:120));}
  if(syWant&&wn[SID].w&&(syK<0?frames-syLast>3:syCost<4&&frames-syLast>1)){syWant=0;if(synOk()&&sidMake(curIns)){synHead();synWave();if(wn[SND].w)drawSnd();hear(25,curIns);}to(MAIN);}}
static void synPop(int i){const char*const*l=i==0?syO:i==1?syA:i==2?syF:i==3?syX:syOk;int n=i==0?7:i==1?15:i==2?4:3,k;Sid*s=&sid[curIns];int c=i==0?s->osc2:i==1?s->arp:i==2?s->flt:i==3?s->atk:s->okt;
  popShut();for(k=0;k<n;k++)item(l[k],C_SYSET,i<<8|k,c==k);popOpen((s16)g16((u8*)wn[SID].w+4)+wn[SID].ox+SYR+i%3*126,(s16)g16((u8*)wn[SID].w+6)+wn[SID].oy+(i<3?219:303),120);}
static void synCmd(int c,int a,int right){Sid*s=&sid[curIns];
  switch(c){
  case C_SYN:if(wn[SID].w){shutTool(SID);return;}openTool(SID);return;
  case C_SYG:synGroup(a);return; case C_SYSTEP:synStep(a);return;
  case C_SYW:if(!synOk())return;s->wave=a;syWant=1;syLast=0;synRight();return;
  case C_SYK:if(right){if(a<7||a>10){const Sid*d=&sidP[sidA[syG]+lSyn.sel].s;Sid t=*s;int v;*s=*d;v=synGet(a);*s=t;synSet(a,v);}return;}syK=a;syY=scrY();syV=synGet(a);return;
  case C_SYPOP:synPop(a);return;
  case C_SYSET:if(!synOk())return;{int v=a&255;switch(a>>8){case 0:s->osc2=v;break;case 1:s->arp=v;break;case 2:s->flt=v;break;case 3:s->atk=v;break;case 4:s->okt=v;}}syWant=1;syLast=0;synRight();return;
  case C_SYNEW:{int k;Ins q=ins[curIns];Sid t=*s;for(k=1;k<NINS&&(ins[k].len||ins[k].own);)k++;if(k==NINS){status(TX("All instruments are in use","Alle Instrumente belegt"));return;}sid[k]=t;if(!sidMake(k)){sid[k].on=0;return;}q.data=ins[k].data;q.len=ins[k].len;q.ls=ins[k].ls;q.ll=ins[k].ll;Disable();ins[k]=q;Enable();setMacro(k);setIns(k);synShow();status(TX("Copied to a new instrument","Kopie in neuem Instrument angelegt"));}return;
  case C_SYRND:{static u32 r;u32 x;int i;Sid t;if(!synOk())return;r=r*1103515245+ticks*7919+12345;x=r;t=sidP[sidA[syG]+(x>>8)%(u32)(sidA[syG+1]-sidA[syG])].s;
      for(i=0;i<3;i++){const Sid*d;x=x*1103515245+12345;d=&sidP[sidA[syG]+(x>>10)%(u32)(sidA[syG+1]-sidA[syG])].s;if(!i){t.wave=d->wave;t.pw=d->pw;t.pwd=d->pwd;t.pwr=d->pwr;}else if(i==1){t.flt=d->flt;t.cut=d->cut;t.res=d->res;t.fen=d->fen;t.ftm=d->ftm;}else t.osc2=d->osc2;}
      *s=t;s->on=1;syWant=1;syLast=0;mset(ins[curIns].name,0,22);mcpy(ins[curIns].name,TX("SID random","SID Zufall"),10);synRight();drawTrans();}return;
  }}
static void openSyn(void){int p,k;if(synOk())for(p=0;p<NSP;p++){const u8*a=(const u8*)&sidP[p].s,*b=(const u8*)&sid[curIns];for(k=1;k<(int)sizeof(Sid)&&a[k]==b[k];)k++;if(k==sizeof(Sid)){for(syG=0;p>=sidA[syG+1];)syG++;lSyn.sel=p-sidA[syG];break;}}syK=-1;syWant=0;drawSyn();}
