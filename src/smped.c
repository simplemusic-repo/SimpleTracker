/* ---------- Sample-Editor: Wellenform, Schnitt, ADSR ---------- */
#define EX 9
#define EY 29
#define EH 120
static int eOff,eVis,eA,eB,eIns,eLen; static s8*clipS; static u32 clipN;      /* Ausschnitt, Auswahl [eA,eB), Zwischenablage */
static int eW(void){return wn[SND].iw-18;}
static int eX(int b){return EX+(int)((s32)(b-eOff)*(long)eW()/eVis);}
static int eP(int x){int b;x=clampi(x-EX,0,eW());b=eOff+x*(eVis/eW())+x*(eVis%eW())/eW();return clampi(b,0,ins[curIns].len)&~1;}
static void eFix(void){int L=ins[curIns].len;if(eIns!=curIns){eIns=curIns;eOff=0;eVis=0;eA=eB=0;}if(eVis<64||eVis>L||eVis>=eLen)eVis=L<64?64:L;eLen=L<64?64:L;eOff=clampi(eOff,0,L>eVis?L-eVis:0)&~1;eA=clampi(eA,0,L);eB=clampi(eB,0,L);}
/* alte Songs kennen nur Abklingen/Ausklingen: als ADSR deuten */
static void envOf(const Ins*q,int*e){if(q->env){e[0]=q->atk;e[1]=q->dcy;e[2]=q->sus;e[3]=q->rls;}
  else{e[0]=0;e[1]=q->decS?clampi((64-mn64(q->decT,64))*2/q->decS,0,250):0;e[2]=q->decS?mn64(q->decT,64):64;e[3]=q->rel?clampi(128/q->rel,0,250):0;}}
static void envSet(int i,int v){Ins*q=&ins[curIns];int e[4];envOf(q,e);e[i]=clampi(v,0,i==2?64:250);q->env=1;q->atk=e[0];q->dcy=e[1];q->sus=e[2];q->rls=e[3];if(e[2]<64&&!e[1])q->dcy=1;dirty=1;setMacro(curIns);}
static void eWave(void){Ins*q=&ins[curIns];int o=cwin,k,W=eW(),a,b;to(SND);eFix();rect(EX,EY,W,EH,FLD);a=eX(eA);b=eX(eB);
  if(eB>eA){a=clampi(a,EX,EX+W);b=clampi(b,EX,EX+W);rect(a,EY,b-a>0?b-a:1,EH,DIM);}
  rect(EX,EY+EH/2,W,1,eB>eA?FLD:DIM);
  if(q->data&&q->len)for(k=0;k<W;k++){u32 p=eOff+k*(eVis/W)+k*(eVis%W)/W,n=eVis/W+1,j,st=n>24?n/24:1;int lo=127,hi=-128;if(p>=q->len)break;for(j=0;j<n&&p+j<q->len;j+=st){int s=q->data[p+j];if(s<lo)lo=s;if(s>hi)hi=s;}
      rect(EX+k,EY+EH/2-hi*(EH/2-1)/128,1,(hi-lo)*(EH/2-1)/128+1,LCD);}
  else txc(UI,EX,EY+EH/2-6,W,q->pool?TX("This instrument plays from the song's shared pool","Dieses Instrument spielt aus dem gemeinsamen Pool des Songs"):TX("No sample loaded","Kein Sample geladen"),LCD);
  if(eB<=eA&&a>=EX&&a<EX+W&&q->len)rect(a,EY,1,EH,TC+3);
  if(q->ll){a=eX(q->ls);b=eX(q->ls+q->ll);if(a>=EX&&a<=EX+W){if(a>=EX+W)a=EX+W-1;rect(a,EY,1,EH,ACC);tri(a,EY,5,3,ACC);}if(b>=EX&&b<=EX+W){if(b>=EX+W)b=EX+W-1;rect(b,EY,1,EH,ACC);tri(b-4,EY,5,2,ACC);}}
  {int L=q->len<64?64:q->len,w,x;w=(int)((s32)W*(eVis>>3)/((L>>3)?L>>3:1));if(w>W)w=W;if(w<14)w=14;x=L>eVis?(W-w)*(eOff>>2)/((L-eVis)>>2?(L-eVis)>>2:1):0;rect(EX,EY+EH+2,W,10,BG2);bevel(EX+clampi(x,0,W-w),EY+EH+2,w,10,LIGHT,0);}
  {char t[90],*p=t;int y=EY+EH+17;rect(8,y,330,12,PANEL);if(eB>eA){p=add(p,TX("Selection ","Auswahl "));p=add(p,num(eA));p=add(p,TX(" to "," bis "));p=add(p,num(eB));p=add(p,"  (");p=add(p,num(eB-eA));p=add(p," Bytes)");}else{p=add(p,"Position ");p=add(p,num(eA));}
    p=add(p,TX("   Length ","   Länge "));p=add(p,num(q->len));if(q->ll){p=add(p,TX("   Loop ","   Schleife "));p=add(p,num(q->ls));p=add(p," + ");p=add(p,num(q->ll));}txw(SMALL,8,y+1,330,t,TXT);}
  to(o);}
/* ADSR-Kurve: Zeitachse gestaucht (Pixel = Wurzel), damit kurze Zeiten gut zu treffen sind */
#define AX 9
#define AYY 256
#define AW 250
#define AHH 70
static int tPx(int t){int p=0;while((p+1)*(p+1)<=t*20)p++;return p;} static int pxT(int p){return p<0?0:clampi(p*p/20,0,250);}
static void envPts(int*x,int*y){int e[4];envOf(&ins[curIns],e);x[0]=AX+3+tPx(e[0]);x[1]=x[0]+14+tPx(e[1]);x[2]=AX+AW-76;x[3]=x[2]+tPx(e[3]);y[0]=AYY+4;y[1]=AYY+4+(64-e[2])*(AHH-9)/64;}
static void lineTo(int x0,int y0,int x1,int y1,int c){int x,dx=x1-x0,py=y0;if(dx<1){rect(x0,mn64(y0,y1),2,(y1>y0?y1-y0:y0-y1)+1,c);return;}for(x=0;x<=dx;x++){int y=y0+(y1-y0)*x/dx,a=mn64(y,py),b=y>py?y:py;rect(x0+x,a,1,b-a+2,c);py=y;}}
static const char*const envN[4]={"Attack","Decay","Sustain","Release"};
static void eEnv(void){int o=cwin,x[4],y[2],i,e[4],b=AYY+AHH-5;to(SND);envPts(x,y);envOf(&ins[curIns],e);rect(AX,AYY,AW,AHH,FLD);for(i=1;i<5;i++)rect(AX+i*AW/5,AYY,1,AHH,GRID);
  lineTo(AX+3,b,x[0],y[0],LCD);lineTo(x[0],y[0],x[1],y[1],LCD);lineTo(x[1],y[1],x[2],y[1],LCD);lineTo(x[2],y[1],x[3],b,LCD);
  rect(x[0]-2,y[0]-2,6,6,ACC);rect(x[1]-2,y[1]-2,6,6,ACC);rect(x[3]-2,b-2,6,6,ACC);
  for(i=0;i<4;i++){char t[20],*p=t;if(i==2){p=add(p,num(e[2]*100/64));p=add(p," %");}else{p=add(p,num(e[i]*20));p=add(p," ms");}spinVal(AX+i*64,AYY+AHH+17,58,t);}
  to(o);}
static const char*const kl[6]={T2("Volume","Lautstärke"),T2("Pitch","Tonhöhe"),T2("Fine tune","Feinstimmung"),T2("Vibrato delay","Vibrato ab"),T2("Vibrato speed","Vibrato-Tempo"),T2("Vibrato depth","Vibrato-Tiefe")};
static int kval(int i){Ins*q=&ins[curIns];return i==0?q->vol:i==1?q->trans:i==2?q->fine:i==3?q->vDel:i==4?q->vSpd:q->vDep;}
static void kShow(int i){int o=cwin;to(SND);spinVal(290+i%3*96,264+i/3*38,70,num(kval(i)));to(o);}
enum {E_CUT,E_COPY,E_PASTE,E_CROP,E_ZERO,E_ALL,E_FIN,E_FOUT,E_NORM,E_REV,E_NEW,E_UNDO,E_LSET,E_LOFF,E_PLAY,E_ZIN,E_ZOUT,E_ZALL};
static void spinArg(int cmd,int i,int x,int y,int w){frame(x,y,w,17,DARK,LIGHT);rect(x+w-14,y+1,13,15,PANEL);rect(x+w-14,y+1,1,15,DARK);rect(x+w-13,y+8,12,1,DARK);tri(x+w-11,y+3,4,0,TXT);tri(x+w-11,y+11,4,1,TXT);zone(cmd,i*2+1,x+w-14,y,14,8,1);zone(cmd,i*2,x+w-14,y+8,14,9,1);}
static void drawSnd(void){int w=wn[SND].iw,h=wn[SND].ih,i;char b[40],*p=b;static const char*const r1[6]={T2("Cut","Ausschneiden"),T2("Copy","Kopieren"),T2("Paste","Einfügen"),T2("Crop","Zuschneiden"),T2("Silence","Stille"),T2("Select all","Alles wählen")},*const r2[6]={T2("Fade in","Einblenden"),T2("Fade out","Ausblenden"),T2("Normalize","Voll aussteuern"),T2("Reverse","Umkehren"),T2("New instrument","Neues Instrument"),T2("Undo","Rückgängig")};
  to(SND);zclr(SND);rect(0,0,w,h,PANEL);p=add(p,insName(curIns));tx(BOLD,9,9,b,TXT);
  btn(C_SMP,0,w-224,5,82,18,TX("Load...","Laden..."),0);tx(SMALL,w-128,10,"Instrument",TXT);spin(C_INS,w-72,6,62,hex2(curIns));
  frame(EX-1,EY-1,eW()+2,EH+2,DARK,LIGHT);eWave();
  btn(C_SED,E_ZOUT,w-214,EY+EH+14,26,17,"-",0);btn(C_SED,E_ZIN,w-186,EY+EH+14,26,17,"+",0);btn(C_SED,E_ZALL,w-158,EY+EH+14,60,17,TX("All","Alles"),0);btn(C_SED,E_PLAY,w-92,EY+EH+14,83,17,TX("Play","Anhören"),0);
  for(i=0;i<6;i++){int bw=(w-18+3)/6;btn(C_SED,E_CUT+i,9+i*bw,184,bw-3,19,r1[i],0);btn(C_SED,E_FIN+i,9+i*bw,206,bw-3,19,r2[i],0);}
  tx(BOLD,9,236,TX("Envelope (ADSR)","Hüllkurve (ADSR)"),TXT);frame(AX-1,AYY-1,AW+2,AHH+2,DARK,LIGHT);
  for(i=0;i<4;i++){tx(SMALL,AX+1+i*64,AYY+AHH+6,envN[i],TXT);spinArg(C_ENV,i,AX+i*64,AYY+AHH+17,58);}eEnv();
  tx(BOLD,290,236,TX("Sound","Klang"),TXT);btn(C_TUNE,0,w-190,231,181,18,TX("Tune automatically","Automatisch stimmen"),0);for(i=0;i<6;i++){int x=290+i%3*96,y=264+i/3*38;tx(SMALL,x+1,y-11,kl[i],TXT);spinArg(C_KVAL,i,x,y,70);kShow(i);}
  btn(C_SED,E_LSET,290,AYY+AHH+15,136,19,TX("Loop selection","Auswahl als Schleife"),0);btn(C_SED,E_LOFF,430,AYY+AHH+15,w-439,19,ins[curIns].ll?TX("Loop off","Schleife aus"):TX("Loop all","Alles als Schleife"),ins[curIns].ll!=0);
  if(ins[curIns].own)tx(SMALL,120,238,TX("Custom macro: no effect here","Eigenes Makro: hier ohne Wirkung"),TXT);else btn(C_SLICEPOP,0,142,231,118,18,TX("Slice to pads...","Auf Pads zerteilen..."),0);
  to(MAIN);}

/* Tonhoehe erkennen und das Sample auf C stimmen, dann passt die Klaviatur. Rechtsklick: nur die Feinstimmung zum naechsten Halbton */
static int pitchOf(const s8*x,u32 n,u32 ls,u32 ll); static int centsC(int p);
static void tuneIns(int fineOnly){Ins*q=&ins[curIns];int p,c,t,f,n;char b[110],*o=b;if(!q->len){status(TX("No sample loaded","Kein Sample geladen"));return;}if(q->own){status(TX("This instrument uses a custom macro","Dieses Instrument nutzt ein eigenes Makro"));return;}
  status(TX("Listening to the sample...","Höre mir das Sample an..."));p=pitchOf(q->data,q->len,q->ls,q->ll);if(!p||p>110000){status(TX("No clear pitch found, as with drums and noises. Nothing changed","Keine klare Tonhöhe gefunden, wie bei Drums und Geräuschen. Nichts geändert"));return;}
  c=centsC(p);n=c>=0?(c+50)/100:-((50-c)/100);t=fineOnly?0:-n;f=c-n*100;f=f>=0?(f*10+34)/68:-((34-f*10)/68);
  if(q->trans==t&&q->fine==f&&!fineOnly){status(TX("This sample is already in tune","Dieses Sample ist schon gestimmt"));return;}
  if(!fineOnly)q->trans=t;q->fine=f;dirty=1;setMacro(curIns);kShow(1);kShow(2);if(wn[MAC].w)drawMac();to(MAIN);
  {char s[4];note3((n+12)%12+1,s);s[2]=0;if(s[1]=='-')s[1]=0;o=add(o,TX("Found ","Erkannt: "));o=add(o,s);o=add(o," ");o=add(o,sgn(c-n*100));o=add(o,TX(" cents. Now pitch "," Cent. Jetzt Tonhöhe "));o=add(o,sgn(q->trans));o=add(o,TX(", fine tune ",", Feinstimmung "));add(o,sgn(q->fine));status(b);}
  hearL(25,curIns);}

/* Rueckgaengig: Kopien im Fast-RAM, die letzten acht Schritte */
#define NEU 8
typedef struct {s8*d;u32 len,ls,ll;int ins;char name[22];} EU;
static EU eu[NEU]; static int nEu;
static void euDrop(int k){int i;if(eu[k].d)FreeMem(eu[k].d,eu[k].len);for(i=k;i<nEu-1;i++)eu[i]=eu[i+1];nEu--;}
static void edFree(void){while(nEu)euDrop(nEu-1);}
static void edExit(void){edFree();if(clipS)FreeMem(clipS,clipN);clipS=0;}
static void euPush(void){Ins*q=&ins[curIns];EU*e;if(nEu==NEU)euDrop(0);e=&eu[nEu];e->d=0;e->len=q->len;e->ls=q->ls;e->ll=q->ll;e->ins=curIns;mcpy(e->name,q->name,22);
  if(q->len){e->d=(s8*)AllocMem(q->len,ANY);while(!e->d&&nEu){euDrop(0);e=&eu[nEu];e->len=q->len;e->ls=q->ls;e->ll=q->ll;e->ins=curIns;mcpy(e->name,q->name,22);e->d=(s8*)AllocMem(q->len,ANY);}if(!e->d){status(TX("Not enough memory for undo","Zu wenig Speicher für Rückgängig"));return;}mcpy(e->d,q->data,q->len);}
  nEu++;}
/* neuen Inhalt einsetzen; d liegt schon im Chip-RAM */
static void edPut(int i,s8*d,u32 len,u32 ls,u32 ll){Ins*q=&ins[i];s8*o=q->data;u32 n=q->len;insQuiet(i);Disable();q->data=d;q->len=len;if(ls+ll>len||ll<4)ls=ll=0;q->ls=ls;q->ll=ll;Enable();setMacro(i);if(o&&o!=d)FreeMem(o,n);sid[i].on=0;dirty=1;}
static void edUndo(void){EU*e;s8*d=0;if(!nEu){status(TX("Nothing to undo","Nichts zum Zurückholen"));return;}e=&eu[nEu-1];
  if(e->len){d=(s8*)AllocMem(e->len,CHIP);if(!d){noChip(e->len);return;}mcpy(d,e->d,e->len);}
  if(bakN==e->ins)smpKeep(1);curIns=e->ins;edPut(e->ins,d,e->len,e->ls,e->ll);mcpy(ins[e->ins].name,e->name,22);euDrop(nEu-1);eFix();status(TX("Undone","Zurückgeholt"));}
static void sedCmd(int c){
  Ins*q=&ins[curIns];u32 a=eA,b=eB,n=q->len,i;s8*d;int all=b<=a;
  if(c>=E_ZIN){int m=eB>eA?(eA+eB)/2:eOff+eVis/2;if(c==E_ZALL)eVis=n<64?64:n;else if(c==E_ZIN){if(eB>eA&&eB-eA<eVis/2)eVis=(eB-eA)+(eB-eA)/4;else eVis/=2;if(eVis<128)eVis=128;}else eVis*=2;eOff=m-eVis/2;eWave();return;}
  if(c==E_PLAY){if(playing)stopPlay();hearL(25,curIns);return;}
  if(c==E_UNDO){edUndo();syncWins();drawTrans();return;}
  if(c==E_PASTE&&!clipS){status(TX("Cut or copy something first","Erst etwas ausschneiden oder kopieren"));return;}
  if(q->pool&&c!=E_ALL){status(TX("Samples from a foreign song's pool cannot be edited","Samples aus dem Pool eines fremden Songs lassen sich nicht bearbeiten"));return;}
  if(!n&&c!=E_PASTE){status(TX("This instrument has no sample yet","Dieses Instrument hat noch kein Sample"));return;}
  if((c==E_CUT||c==E_COPY||c==E_CROP||c==E_NEW||c==E_ZERO)&&all){status(TX("Select a range with the mouse first","Erst mit der Maus einen Bereich markieren"));return;}
  if(all){a=0;b=n;}
  if(bakN==curIns)smpKeep(1);
  if(c==E_CUT||c==E_COPY){s8*k=(s8*)AllocMem(b-a,ANY);if(!k){status(TX("Not enough memory","Zu wenig Speicher"));return;}mcpy(k,q->data+a,b-a);if(clipS)FreeMem(clipS,clipN);clipS=k;clipN=b-a;if(c==E_COPY){status(TX("Range copied","Bereich kopiert"));return;}}
  switch(c){
  case E_ALL:eA=0;eB=n;eWave();return;
  case E_CUT:{u32 m=n-(b-a),ls=q->ls,le=q->ls+q->ll;if(m<2){euPush();edPut(curIns,0,0,0,0);eA=eB=0;break;}d=(s8*)AllocMem(m,CHIP);if(!d){noChip(m);return;}euPush();
      mcpy(d,q->data,a);mcpy(d+a,q->data+b,n-b);if(ls>=b)ls-=b-a;else if(ls>a)ls=a;if(le>=b)le-=b-a;else if(le>a)le=a;edPut(curIns,d,m,ls,q->ll?le-ls:0);eA=eB=a;status(TX("Cut","Ausgeschnitten"));}break;
  case E_CROP:{u32 m=b-a,ls=q->ls,le=ls+q->ll;d=(s8*)AllocMem(m,CHIP);if(!d){noChip(m);return;}euPush();mcpy(d,q->data+a,m);ls=ls<a?0:ls-a;le=le<a?0:le-a;if(ls>m)ls=m;if(le>m)le=m;edPut(curIns,d,m,ls,q->ll?le-ls:0);eA=eB=0;eOff=0;eVis=m;status(TX("Cropped to selection","Auf die Auswahl zugeschnitten"));}break;
  case E_PASTE:{u32 p=all?eA:a,cut=all?0:b-a,m=n-cut+clipN,ls=q->ls,le=ls+q->ll;if(m>131070){status(TX("A sample can be at most 131070 bytes long","Ein Sample kann höchstens 131070 Bytes lang sein"));return;}d=(s8*)AllocMem(m,CHIP);if(!d){noChip(m);return;}euPush();
      if(n){mcpy(d,q->data,p);mcpy(d+p+clipN,q->data+p+cut,n-p-cut);}mcpy(d+p,clipS,clipN);if(ls>=p+cut)ls+=clipN-cut;if(le>=p+cut&&q->ll)le+=clipN-cut;if(!n){if(!q->vol)q->vol=64;if(!q->name[0])mcpy(q->name,TX("Clip","Schnitt"),8);}edPut(curIns,d,m,ls,q->ll?le-ls:0);eA=p;eB=p+clipN;status(TX("Pasted","Eingefügt"));}break;
  case E_NEW:{int k;for(k=1;k<NINS&&(ins[k].len||ins[k].own);k++);if(k==NINS){status(TX("All instruments are in use","Alle Instrumente belegt"));return;}d=(s8*)AllocMem(b-a,CHIP);if(!d){noChip(b-a);return;}mcpy(d,q->data+a,b-a);
      {Ins*z=&ins[k];*z=*q;z->data=0;z->len=0;z->ls=z->ll=0;z->own=0;edPut(k,d,b-a,0,0);}curIns=k;eFix();status(TX("The selection is now in a new instrument","Auswahl liegt jetzt in einem neuen Instrument"));if(view==1)heads();}break;
  default:euPush();d=q->data;if(b>n)b=n;                       /* Aenderungen an Ort und Stelle */
    if(c==E_ZERO)for(i=a;i<b;i++)d[i]=0;
    else if(c==E_FIN||c==E_FOUT){u32 w=b-a,st=65536/(w?w:1),f=0;if(w>65535)st=0;for(i=0;i<w;i++){int g;if(st||w<=65535)g=f>>8;else g=i/((w>>8)+1);if(g>256)g=256;f+=st;{u32 j=c==E_FIN?a+i:b-1-i;d[j]=d[j]*g/256;}}if(c==E_FIN)d[a]=0;else d[b-1]=0;}
    else if(c==E_NORM){int m=1;for(i=a;i<b;i++){int s=d[i]<0?-d[i]:d[i];if(s>m)m=s;}if(m>127)m=127;for(i=a;i<b;i++){int s=d[i]*127/m;d[i]=s<-128?-128:s;}}
    else if(c==E_REV){u32 j=b-1;for(i=a;i<j;i++,j--){s8 s=d[i];d[i]=d[j];d[j]=s;}}
    dirty=1;status(c==E_ZERO?TX("Silenced","Stille eingefügt"):c==E_FIN?TX("Faded in","Eingeblendet"):c==E_FOUT?TX("Faded out","Ausgeblendet"):c==E_NORM?TX("Normalized","Voll ausgesteuert"):TX("Reversed","Umgekehrt"));
  case E_LSET:case E_LOFF:
    if(c==E_LSET){if(eB-eA<4){status(TX("Select a range with the mouse first","Erst mit der Maus einen Bereich markieren"));return;}euPush();q->ls=eA;q->ll=eB-eA;insQuiet(curIns);setMacro(curIns);dirty=1;status(TX("Loop set","Schleife gesetzt"));}
    if(c==E_LOFF){euPush();if(q->ll)q->ls=q->ll=0;else{q->ls=0;q->ll=n;}insQuiet(curIns);setMacro(curIns);dirty=1;status(q->ll?TX("Loop over the whole sample","Schleife über das ganze Sample"):TX("Loop off","Schleife aus"));}
  }
  syncWins();drawTrans();
}
/* Maus im Editor: 1 Auswahl, 2/3 Schleifenanfang/-ende, 4 Balken, 5 Attack, 6 Decay+Sustain, 7 Release */
static int dragE,eAnk;
static int near(int a,int b,int d){return a-b<=d&&b-a<=d;}
static int sedDown(int x,int y){Ins*q=&ins[curIns];
  if(y>=EY&&y<EY+EH&&x>=EX-4&&x<EX+eW()+4&&q->len&&q->data){dragE=1;
    if(q->ll&&y<EY+16){if(near(x,eX(q->ls+q->ll),6))dragE=3;else if(near(x,eX(q->ls),6))dragE=2;if(dragE>1){euPush();return 1;}}
    eAnk=eP(x);eA=eB=eAnk;eWave();return 1;}
  if(y>=EY+EH&&y<EY+EH+14){dragE=4;return 1;}
  if(y>=AYY-2&&y<AYY+AHH+2&&x>=AX&&x<AX+AW+4){int p[4],v[2];if(q->own){status(TX("This instrument uses a custom macro","Dieses Instrument nutzt ein eigenes Makro"));return 1;}envPts(p,v);dragE=x>=p[2]?7:x<p[0]+8?5:6;return 1;}
  return 0;}
static void sedDrag(int x,int y){Ins*q=&ins[curIns];static int ox_,oy_;int b,p[4],v[2];if(x==ox_&&y==oy_)return;ox_=x;oy_=y;
  if(dragE==4){int L=q->len;eOff=(int)((s32)(x-EX)*(L/eW()+1))-eVis/2;eWave();return;}
  if(dragE>=5){envPts(p,v);if(dragE==5)envSet(0,pxT(x-AX-3));else if(dragE==7)envSet(3,pxT(x-p[2]));else{int e[4];envOf(q,e);envSet(2,64-(y-AYY-4)*64/(AHH-9));envSet(1,pxT(x-p[0]-14));}eEnv();return;}
  if(x<EX&&eOff>0){eOff-=eVis/16;}else if(x>EX+eW()&&eOff+eVis<(int)q->len)eOff+=eVis/16;
  b=eP(x);if(dragE==1){if(b<eAnk){eA=b;eB=eAnk;}else{eA=eAnk;eB=b;}}
  else if(dragE==2){int e=q->ls+q->ll;b=clampi(b,0,e-4);Disable();q->ls=b;q->ll=e-b;Enable();}else{b=clampi(b,q->ls+4,q->len);q->ll=b-q->ls;}
  eWave();}
static void sedUp(void){int d=dragE;dragE=0;if(d==2||d==3){setMacro(curIns);dirty=1;hearL(25,curIns);}else if(d>=5){if(wn[MAC].w)drawMac();hearL(25,curIns);}}
