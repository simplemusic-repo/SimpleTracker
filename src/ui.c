static void selVar(int what,int v); static void chStart(void); static int selClr(void); static int selCnt(void); static void setTool(int t); static void selVol(int set,int v); static void selFilt(int t); static void selAll(void); static void selDel(void); static int vCode(int v); static int nV(void); static int edT; static int cfgD;
/* ---------- Menues und Auswahllisten: kleines Fenster ueber allem ---------- */
typedef struct {const char*l,*k;s16 cmd,arg;u8 on,sep;} Item;
static Item it[NINS+12]; static int itN,itHot,itMenu,itCol,itRow,itW,itX,itY,itDrag;
static int recKey=-1,recA; static void doEd(int x); static void doRep(int n); static void pTrnAll(int d); static void pMenu(int on); static void bMenu(void); static void bkClr(void); static void bTrn(int d); static void pMove(int ds,int dt,int how,int rep); static void cmd(int c,int a,int right); static void hZoom(int d,int x);
static const struct {u8 m;const char*l,*k;s16 cmd,arg;} menu[]={
 {0,T2("New","Neu"),"Amiga N",C_NEW,0},{0,T2("Open...","Öffnen..."),"Amiga O",C_OPEN,0},{0,T2("Save","Speichern"),"Amiga S",C_SAVE,0},{0,T2("Save as...","Speichern unter..."),"",C_SAVEAS,0},{0,0},{0,T2("Song name...","Songname..."),"",C_SONGNAME,0},{0,T2("Settings...","Einstellungen..."),"",C_SETUP,0},{0,0},{0,T2("Quit","Beenden"),"Amiga Q",C_QUIT,0},
 {1,T2("Undo","Rückgängig"),T2("Ctrl Z","Strg Z"),C_UNDO,0},{1,T2("Redo","Wiederherstellen"),T2("Ctrl Shift Z","Strg Shift Z"),C_REDO,0},{1,0},{1,T2("Cut","Ausschneiden"),T2("Ctrl X","Strg X"),C_ED,0},{1,T2("Copy","Kopieren"),T2("Ctrl C","Strg C"),C_ED,1},{1,T2("Paste at cursor","Am Cursor einfügen"),T2("Ctrl V","Strg V"),C_ED,2},{1,T2("Duplicate","Duplizieren"),T2("Ctrl D","Strg D"),C_ED,3},{1,T2("Repeat...","Wiederholen..."),"",C_ED,4},{1,T2("Delete","Löschen"),T2("Del","Entf"),C_ED,5},{1,0},{1,T2("Select all","Alles auswählen"),T2("Ctrl A","Strg A"),C_ED,6},{1,T2("Select nothing","Auswahl aufheben"),T2("Ctrl Shift A","Strg Shift A"),C_ED,7},{1,0},{1,T2("Arrow tool","Werkzeug Pfeil"),"1 / A",C_TOOL,0},{1,T2("Pencil tool","Werkzeug Stift"),"8 / A",C_TOOL,3},{1,T2("Scissors tool","Werkzeug Schere"),"",C_TOOL,1},{1,T2("Glue tool","Werkzeug Kleber"),"4",C_TOOL,2},{1,0},{1,T2("Duplicate position","Position verdoppeln"),"",C_PART,B_DUP},{1,T2("Insert empty position","Leere Position einfügen"),"",C_PART,B_INSPOS},{1,T2("Delete position","Position löschen"),"",C_PART,B_DELPOS},{1,0},{1,T2("Coarser grid","Raster gröber"),"",C_RASTER,1},{1,T2("Finer grid","Raster feiner"),"",C_RASTER,-1},
 {2,T2("New part","Neuer Part"),"",C_PART,B_NEW},{2,T2("Rename...","Umbenennen..."),"",C_RENAME,0},{2,T2("Edit notes","Noten bearbeiten"),T2("Double-click","Doppelklick"),C_EDITPART,0},{2,T2("Edit in pattern","Im Pattern bearbeiten"),"Return",C_PATPART,0},{2,0},{2,T2("Split at cursor","Am Cursor teilen"),"Alt X",C_PART,B_SPLIT},{2,T2("Convert to independent copy","In eigenständige Kopie umwandeln"),"",C_PART,B_ALONE},{2,T2("Join tracks into chords...","Spuren zu Akkorden zusammenfassen..."),"",C_CHJOIN,0},{2,T2("Merge two tracks into one...","Zwei Spuren in eine rechnen..."),"",C_MERGEPOP,0},{2,0},
 {2,T2("Semitone up","Halbton höher"),"",C_TRN,1},{2,T2("Semitone down","Halbton tiefer"),"",C_TRN,-1},{2,T2("Octave up","Oktave höher"),"",C_TRN,12},{2,T2("Octave down","Oktave tiefer"),"",C_TRN,-12},
 {3,T2("Load sample...","Sample laden..."),"Amiga L",C_SMP,0},{3,T2("Instrument list...","Instrumentenliste..."),"Amiga I",C_LST,0},{3,T2("Sample editor...","Sample-Editor..."),"Amiga E",C_SND,0},{3,T2("TFMX macro...","TFMX-Makro..."),"Amiga M",C_MAC,0},{3,T2("SID synthesizer...","SID-Synthesizer..."),"Amiga K",C_SYN,0},{3,0},{3,T2("Previous instrument","Voriges Instrument"),"",C_INS,-1},{3,T2("Next instrument","Nächstes Instrument"),"",C_INS,1},{3,T2("Clear instrument","Instrument leeren"),"",C_DELINS,0},{3,0},{3,T2("Add track...","Spur hinzufügen..."),"",C_ADDTRK,0},{3,T2("Kind of track...","Art der Spur..."),"",C_TINSPOP,-1},{3,T2("Edit the sound of the track","Klang der Spur bearbeiten"),"",C_EDINS,-1},{3,T2("Drum track...","Drumspur..."),"",C_DRUMNEW,-1},{3,T2("Track delay...","Delay der Spur..."),"",C_DLYWIN,-1},{3,0},{3,T2("Octave up","Oktave höher"),"F2",C_OCT,1},{3,T2("Octave down","Oktave tiefer"),"F1",C_OCT,-1},{3,T2("Larger step","Schritt größer"),"",C_STEP,1},{3,T2("Smaller step","Schritt kleiner"),"",C_STEP,-1},
 {4,T2("Play song","Song abspielen"),T2("Space","Leertaste"),C_PLAY,0},{4,T2("Loop on or off","Loop an oder aus"),"/",C_LOOP,0},{4,T2("Play pattern","Pattern abspielen"),T2("Right Alt","rechte Alt"),C_PLAYPAT,0},{4,T2("Stop","Stopp"),T2("Space","Leertaste"),C_STOP,0},{4,T2("Record","Aufnahme"),"*",C_RECORD,0},{4,T2("Enter notes while stopped","Noten im Stand eingeben"),T2("Shift Space","Shift Leertaste"),C_REC,0},{4,0},{4,T2("To start","Zum Anfang"),"",C_TOP,0},{4,T2("Position back","Position zurück"),T2("Shift left","Shift links"),C_SEEK,-1},{4,T2("Position forward","Position vor"),T2("Shift right","Shift rechts"),C_SEEK,1},{4,0},{4,T2("Enter BPM...","BPM eingeben..."),"",C_TEMPO,0},{4,T2("Faster","Schneller"),"",C_TEMPO,1},{4,T2("Slower","Langsamer"),"",C_TEMPO,-1},{4,T2("Longer song","Song länger"),"",C_LEN,1},{4,T2("Shorter song","Song kürzer"),"",C_LEN,-1},
 {5,T2("Tracks","Spuren"),"F4",C_VIEW,1},{5,T2("Notes","Noten"),"F5",C_VIEW,2},{5,"Pattern","F3",C_VIEW,0},{5,T2("Mixer","Mischpult"),"F10",C_MIX,0},{5,T2("Inspector","Inspektor"),"F9",C_INSP,0},{5,0},{5,T2("Zoom in","Vergrößern"),"+",C_ZOOM,1},{5,T2("Zoom out","Verkleinern"),"-",C_ZOOM,-1},{5,T2("Taller tracks","Spuren höher"),"",C_LH,4},{5,T2("Flatter tracks","Spuren flacher"),"",C_LH,-4},{5,T2("Automatic track size","Spurhöhe und -breite automatisch"),"",C_LH,0},{5,0},{5,T2("Clear mute and solo","Mute und Solo aufheben"),"",C_UNMUTE,0},{5,0},{5,T2("Resolution...","Auflösung..."),"",C_SIZE,0},
 {6,T2("4 tracks (TFMX or MOD)","4 Spuren (TFMX oder MOD)"),"",C_MODE,0},{6,T2("7 tracks (TFMX)","7 Spuren (TFMX)"),"",C_MODE,1},{6,T2("8 tracks (MOD)","8 Spuren (MOD)"),"",C_MODE,2}};
#define IH 16
static void itDraw(int i){int x=3+i/itRow*itCol,y=3+i%itRow*IH,h=i==itHot;const Item*q=&it[i];if(i<0||i>=itN)return;rect(x,y,itCol,IH,h&&!q->sep?ACC:PANEL);
  if(q->sep){rect(x+2,y+7,itCol-4,1,DARK);rect(x+2,y+8,itCol-4,1,LIGHT);return;}
  if(q->on){rect(x+6,y+6,5,5,h?DARK:TXT);}txw(UI,x+18,y+2,itCol-22,q->l,h?DARK:TXT);if(q->k&&*q->k)tx(SMALL,x+itCol-8-tw(SMALL,q->k),y+4,q->k,h?DARK:DIM);}
static int popSkip,popB,popW;
static void popShut(void){int m=itMenu;if(!wn[POP].w)return;closeWin(POP);itN=0;itMenu=-1;to(MAIN);if(m>=0)drawMenuBar(-1);}
static int popAt(int x,int y);
static void popOpen(int x,int y,int minw){int i,w=minw,c,h;for(i=0;i<itN;i++)if(!it[i].sep){int k=tw(UI,it[i].l)+40+(it[i].k&&*it[i].k?tw(SMALL,it[i].k)+16:0);if(k>w)w=k;}
  itRow=(SH-40)/IH;if(itRow>itN)itRow=itN;c=(itN+itRow-1)/itRow;if(c>1&&w*c>SW-10)w=(SW-10)/c;itCol=w;itW=w*c+6;h=itRow*IH+6;if(y+h>SH)y=SH-h;if(y<0)y=0;if(x+itW>SW)x=SW-itW;if(x<0)x=0;itX=x;itY=y;itHot=-1;
  if(!openWin(POP,x,y,itW,h,0)){itN=0;return;}to(POP);rect(0,0,itW,h,PANEL);frame(0,0,itW,h,LIGHT,DARK);frame(1,1,itW-2,h-2,PANEL,DARK);for(i=0;i<itN;i++)itDraw(i);popB=1;popW=0;popSkip=popAt(scrX(),scrY())>=0;}
static void item(const char*l,int c,int a,int on){if(itN>=NINS+12)return;{Item*q=&it[itN++];q->l=l;q->k=0;q->cmd=c;q->arg=a;q->on=on;q->sep=!l;}}
static int cmdOn(int c,int a){return c==C_VIEW?view==a:c==C_TOOL?tool==a:c==C_MODE?song.mode==a:c==C_REC?edit&&!recOn:c==C_RECORD?recOn:c==C_LOOP?lpOn:c==C_INSP?(cfg[14]&4)!=0:c==C_SWING?song.swing!=0:c==C_MIX?(cfg[14]&1)||wn[MXW].w:c==C_PLAY?playing==1:c==C_PLAYPAT?playing==2:0;}
static void menuOpen(int m){int i;popShut();for(i=0;i<(int)(sizeof menu/sizeof*menu);i++)if(menu[i].m==m){item(menu[i].l,menu[i].cmd,menu[i].arg,menu[i].l?cmdOn(menu[i].cmd,menu[i].arg):0);it[itN-1].k=menu[i].k;}
  to(MAIN);drawMenuBar(m);popOpen(mnX[m],MBH,150);itMenu=m;}
static int scrX(void){return (s16)g16((u8*)scr+18);} static int scrY(void){return (s16)g16((u8*)scr+16);}
static int popAt(int x,int y){int i;x-=itX+3;y-=itY+3;if(x<0||y<0||x>=itW-6||y>=itRow*IH)return -1;i=x/itCol*itRow+y/IH;return i<itN?i:-1;}
static void popHover(void){static int lx,ly,ln;int x=scrX(),y=scrY(),i=popAt(x,y),o=itHot;
  if(x==lx&&y==ly&&itN==ln&&itHot>=0)return;lx=x;ly=y;ln=itN;                         /* nur wenn sich die Maus bewegt, sonst gelten die Pfeiltasten */
  if(itMenu>=0&&y<MBH){int m;for(m=0;m<7;m++)if(x>=mnX[m]&&x<mnX[m+1]&&m!=itMenu){menuOpen(m);itDrag=1;return;}}
  if(i!=itHot&&(i>=0||itDrag)){to(POP);itHot=i;itDraw(o);itDraw(i);to(MAIN);}}
/* Klick auf Fensterrahmen u. Ae.: davon erfaehrt das Programm nichts, deshalb die Maustaste selbst ansehen */
static void popWatch(void){int b;if(!wn[POP].w)return;b=!(*(volatile u8*)0xbfe001&64);if(b&&!popB&&popAt(scrX(),scrY())<0)popW=6;popB=b;if(popW&&!--popW)popShut();}
static void popPick(int i){Item q;if(i<0||i>=itN||it[i].sep)return;q=it[i];popShut();cmd(q.cmd,q.arg,0);}
/* Art der Spur: k = jetzige Art, 1 Sample, 2 Synthesizer, 3 Drumspur */
static void typItems(int t,int k){item(k==1?TX("Sample: load a new one...","Sample: neues laden..."):TX("Sample...","Sample..."),C_TTYPE,t<<8|1,k==1);item(TX("Synthesizer (SID)...","Synthesizer (SID)..."),C_TTYPE,t<<8|2,k==2);}
static void insMenu(int c,int track,int cur,const char*first,int x,int y,int w){int i;popShut();
  if(c==C_SETTINS){typItems(track,!cur||!ins[cur].len?0:isSid(cur)?2:1);item(TX("Drum track...","Drumspur..."),C_DRUMNEW,track,0);item(0,0,0,0);}item(first,c,track<<8,cur==0);for(i=1;i<NINS;i++)if((ins[i].len||ins[i].own)&&!vB[i])item(insName(i),c,track<<8|i,cur==i);
  if(itN==1){item(0,0,0,0);item(TX("Load sample...","Sample laden..."),C_SMP,0,0);}popOpen(x,y,w);}
/* Art der Spur gewaehlt, Sample noch nicht: erst wenn eins geladen ist, bekommt die Spur das Instrument ttI */
static void ttDone(void){if(ttT<0||curIns!=ttI||!ins[ttI].len)return;if(song.tins[ttT]!=ttI){pushUndo();song.tins[ttT]=ttI;dirty=1;}}
/* den zum Klang passenden Editor oeffnen, nochmal druecken schliesst ihn */
static void edOpen(int i){int w=!ins[i].len?SMP:isSid(i)?SID:SND;if(i==curIns&&wn[w].w){shutTool(w);return;}
  if(w!=SID)shutTool(SID);if(w!=SND)shutTool(SND);setIns(i);if(w==SID&&wn[SID].w)openSyn();openTool(w);}
/* klingt Instrument v noch woanders als auf Spur t? */
static int insElse(int v,int t){int i,r;for(i=0;i<NT;i++)if(i!=t&&song.tins[i]==v)return 1;for(i=0;i<KIT;i++)if(song.kit[i].ins==v)return 1;
  for(i=0;i<song.np;i++){Part*p=&song.part[i];int e=insAt(i,p->trk);if(p->ins==v&&p->trk!=t)return 1;if(p->trk!=t&&!e)for(r=0;r<p->len;r++)if(cells[p->tp][p->off+r].note&&bI(cells[p->tp][p->off+r].ins)==v)return 1;}return 0;}
static void setType(int t,int k){int v=song.drum[t]?0:song.tins[t],i;
  if(song.drum[t]){for(i=0;i<song.np&&song.part[i].trk!=t;)i++;
    if(i<song.np&&!yes(TX("All hits on this drum track will then\nplay the one sound you choose.","Alle Schläge dieser Drumspur spielen dann\nden einen Klang, den du auswählst."),TX("Change|Cancel","Umstellen|Abbrechen")))return;
    if(!freeIns())return;setDrum(t,0);drawView();}
  trk=t;if(view==1)heads();
  if(v&&ins[v].len&&isSid(v)==(k==2)&&(k==2||!insElse(v,t))){if(k==2){if(curIns!=v||!wn[SID].w)edOpen(v);}else{shutTool(SND);shutTool(SID);setIns(v);openTool(SMP);status(TX("Choose the new sample for this track","Das neue Sample für diese Spur wählen"));}return;}      /* ist schon diese Art */
  if(!v||ins[v].len||ins[v].own){v=freeIns();if(!v)return;}
  shutTool(SND);shutTool(SID);shutTool(SMP);setIns(v);
  if(k==1){openTool(SMP);ttT=t;ttI=v;ttO=song.tins[t];status(TX("Choose a sample for this track","Ein Sample für diese Spur wählen"));return;}
  openTool(SID);if(!wn[SID].w)return;pickSyn(0);if(!isSid(v))return;if(song.tins[t]!=v){pushUndo();song.tins[t]=v;dirty=1;}to(MAIN);if(view==1)heads();status(TX("Synthesizer track. Cursor up and down changes the sound","Synthesizer-Spur. Cursor hoch und runter wechselt den Klang"));}

/* ---------- Befehle ---------- */
static void go(int r){int L=winLen();while(r<0)r+=L;while(r>=L)r-=L;row=r;showPattern();drawPos();}
static void setPos(int p){if(p<0)p=0;if(p>=npos())p=npos()-1;pos=p;
  if(playing==1){Disable();plAbs=p*ROWS;plTick=0;Enable();}else if(playing==2)stopPlay();
  if(row>=winLen())row=0;curAbs=p*ROWS;
  if(view==1){int a=arX;arShow(curAbs);if(a!=arX)drawView();else{arHead();drawLane(trk);}}else if(!view){patHead();showAll();drawInfo();}drawPos();}
static void setView(int v){int k;if(playing==2)stopPlay();
  if(v==2&&sel<0){findCell(pos*ROWS+row,trk,&k);if(view==1&&k<0)findCell(curAbs,trk,&k);if(k<0){status(TX("Click a part first","Erst einen Part anklicken"));return;}sel=k;}
  if(view==0&&v==1){curAbs=pos*ROWS;findCell(pos*ROWS+row,trk,&k);sel=k;arShow(curAbs);}
  if(view&&!v&&sel>=0){Part*p=&song.part[sel];trk=p->trk;if(!playing){pos=p->st/ROWS;if(pos>=npos())pos=npos()-1;row=p->st%ROWS;}}
  if(v==2&&view!=2)tool=edT;else if(v!=2&&tool==3)tool=0;else if(v!=2&&view==2)tool=0;selClr();
  view=v;fld=0;if(row>=winLen())row=0;layout();if(v==2){rX=0;trk=song.part[sel].trk;if(rr>=pLen())rr=0;rollCenter();}drawView();drawInfo();drawTools();drawPos();status("");}
static void openBlock(int v){if(sel<0)return;if(v==2)rr=0;else if(playing)stopPlay();setView(v);}
static void setIns(int v){curIns=clampi(v,1,NINS-1);if(bakN&&bakN!=curIns)smpKeep(1);lMac.sel=lMac.top=mkCol=0;drawTrans();syncWins();}
static void klChange(int i,int d){Ins*q=&ins[curIns];int v=kval(i)+d;if(q->own){status(TX("This instrument uses a custom macro","Dieses Instrument nutzt ein eigenes Makro"));return;}
  switch(i){case 0:q->vol=clampi(v,0,64);break;case 1:q->trans=clampi(v,-24,24);break;case 2:q->fine=clampi(v,-64,64);break;case 3:q->vDel=clampi(v,0,99);break;case 4:q->vSpd=clampi(v,0,30);break;case 5:q->vDep=clampi(v,0,60);}
  dirty=1;setMacro(curIns);kShow(i);if(wn[MAC].w)drawMac();to(MAIN);}
static int sure(void){return !dirty||yes(TX("The song has not been saved.","Der Song ist nicht gespeichert."),TX("Continue anyway|Cancel","Trotzdem weiter|Abbrechen"));}
static void afterSong(void){mset(insCh,0,sizeof insCh);selClr();ttT=-1;selPad=0;if(view==2&&sel<0)view=1;layout();drawMain();if(dr[0].n&&wn[SMP].w)smpHead();syncWins();}
static void doSave(int f,int ask){if(!song.name[0]){status(TX("Please enter a name first","Bitte erst einen Namen eingeben"));return;}varSync();varGc();if(f?saveMod(ask):saveTfmx(ask)){if(wn[SNG].w)shutTool(SNG);}drawTools();}
static void setMode(int m){int i,h=0;if(m==song.mode)return;stopPlay();nUndo=nRedo=0;uMute=uSolo=0;Disable();song.mode=m;mixMode();Enable();mute=0;dirty=1;hasFile=0;if(trk>=NT)trk=0;if(wn[MXW].w){shutTool(MXW);openTool(MXW);}if(sel>=0&&song.part[sel].trk>=NT){sel=-1;if(view==2)view=1;}
  for(i=0;i<song.np;i++)if(song.part[i].trk>=NT)h=1;drawMain();if(h)status(TX("Extra tracks are hidden, not deleted","Überzählige Spuren sind ausgeblendet, nicht gelöscht"));}
static void enterDir(int d,const char*n){Dir*q=&dr[d];char t[200];if(slen(q->path)+33>(int)sizeof q->path)return;join(t,q->path,n);mcpy(q->path,t,slen(t)+1);}
static int cutDir(char*p,char*last){int n=slen(p),e=n;while(n&&p[n-1]!='/'&&p[n-1]!=':')n--;if(last){mcpy(last,p+n,e-n+1);}if(n==e){p[0]=0;return e>0;}if(n&&p[n-1]=='/')n--;p[n]=0;return 1;}
/* Nachbarordner, z. B. naechste ST-Disk */
static void nextDir(int d){char last[40];Dir*q=&dr[0];int i,k=-1;if(!q->path[0])return;{char old[170];mcpy(old,q->path,170);cutDir(q->path,last);if(!last[0]){mcpy(q->path,old,170);return;}
    readDir(q);for(i=0;i<q->n&&q->e[q->x[i]].dir;i++){const char*a=q->e[q->x[i]].n;int j=0;while(a[j]&&ci((u8)a[j])==ci((u8)last[j]))j++;if(!a[j]&&!last[j])k=i;}
    k+=d;if(k>=0&&k<i)enterDir(0,q->e[q->x[k]].n);else mcpy(q->path,old,170);}rereadSmp();}
static int smpWant;
static void okWin(int w); static int keyChar(int k,int q); static void pickSmp(int dbl);
#include "srch.c"
static void rowFound(List*l,int i,int y){const char*d;int w,c=i==l->sel?DARK:BTX;if(!srOn){rowFile(l,i,y);return;}d=(char*)srBuf+srDir[srD[i]];w=tw(SMALL,d);if(w>110)w=110;txw(UI,l->x+6,y,l->w-34-w,(char*)srBuf+srR[i],c);txw(SMALL,l->x+l->w-20-w,y+1,w+2,d,i==l->sel?DARK:DIM);}
static void pickSmp(int dbl){if(srOn){srNew=0;if(srN)smpWant=1;return;}{Ent*e=&dr[0].e[dr[0].x[lSmp.sel]];if(!dr[0].n)return;if(e->dir){if(dbl){enterDir(0,e->n);rereadSmp();}return;}smpWant=1;}}
static void smpTry(void){Ent*e=&dr[0].e[dr[0].x[lSmp.sel]];char t[210];const char*n;smpWant=0;if(!wn[SMP].w)return;
  if(srOn){const char*d;if(!srN)return;d=(char*)srBuf+srDir[srD[lSmp.sel]];n=(char*)srBuf+srR[lSmp.sel];if(slen(srRoot)+slen(d)>205)return;if(d[0]=='.'&&!d[1])mcpy(t,srRoot,slen(srRoot)+1);else join(t,srRoot,d);}
  else{if(!dr[0].n||e->dir)return;n=e->n;mcpy(t,dr[0].path,slen(dr[0].path)+1);}
  if(loadSample(t,n,curIns)){ttDone();hear(25,curIns);status("");drawTrans();smpInfo();if(wn[LST].w)drawLst();if(wn[SND].w)drawSnd();if(wn[MAC].w)drawMac();if(view==1)heads();else if(view==2&&drumSel())drumAll();}}
static void openSong(void){Ent*e=&dr[1].e[dr[1].x[lSng.sel]];char n[32];if(!dr[1].n)return;if(e->dir){enterDir(1,e->n);rereadSng();return;}
  mcpy(n,e->n,31);if(!sure())return;shutTool(SNG);loadSong(n);afterSong();drawStatus();}
static void pickSng(int dbl){Ent*e=&dr[1].e[dr[1].x[lSng.sel]];if(!dr[1].n)return;
  if(sngSave&&!e->dir){const char*a=e->n;int i;if(isMdat(a))a+=5;else if(isMod(a)&&a[3]=='.')a+=4;for(i=0;a[i]&&i<20;i++)song.name[i]=a[i];song.name[i]=0;fieldDraw();return;}
  if(dbl)openSong();}
static void pickIns(int dbl){setIns(lIns.sel+1);if(dbl)openTool(SMP);}
static void pickMac(int dbl){macHelp();}
static void okWin(int w){
  if(w==SMP){smpKeep(1);shutTool(SMP);}
  else if(w==SID)shutTool(SID);
  else if(w==SNG){if(sngSave)doSave(fmt,1);else openSong();}
  else if(w==ASK){if(askWhat==6){int v=0,i;for(i=0;askB[i]>='0'&&askB[i]<='9';i++)v=v*10+askB[i]-'0';if(askB[i]||v<1||v>200){status(TX("Please enter a number from 1 to 200","Bitte eine Zahl von 1 bis 200 eingeben"));return;}shutTool(ASK);to(MAIN);doRep(v);}
    else if(askWhat>=4){int v=0,i;for(i=0;askB[i]>='0'&&askB[i]<='9';i++)v=v*10+askB[i]-'0';if(askB[i]||!i||v>127){status(TX("Please enter a number from 0 to 127","Bitte eine Zahl von 0 bis 127 eingeben"));return;}i=askWhat;shutTool(ASK);to(MAIN);v=vCode(v);if(i==5)selVol(1,v?v:16);else{stdV=v?v:16;cfgD=frames|1;drawInfo();}}
    else if(askWhat==3){int v=0,i;for(i=0;askB[i]>='0'&&askB[i]<='9';i++)v=v*10+askB[i]-'0';if(askB[i]||v<32||v>255){status(TX("Please enter a number from 32 to 255","Bitte eine Zahl von 32 bis 255 eingeben"));return;}Disable();bpmSet(v);Enable();dirty=1;shutTool(ASK);drawTrans();}
    else if(askWhat){mcpy(song.name,askB,21);dirty=1;shutTool(ASK);}
    else{int i;shutTool(ASK);if(sel>=0){for(i=slen(askB);i<PNAME;i++)askB[i]=0;pushUndo();mcpy(song.part[sel].name,askB,PNAME);song.part[sel].name[PNAME-1]=0;dirty=1;if(view==1)drawLane(song.part[sel].trk);drawInfo();}}}
}
static char nmBak[24];
static int newMode;
static void cancelWin(int w){if(w==ASK&&askWhat==2){newMode=-1;return;}if(w==SNG&&sngSave){mcpy(song.name,nmBak,24);}if(w==SMP){int t=ttT;smpKeep(0);shutTool(SMP);if(t>=0&&song.tins[t]==ttI&&!ins[ttI].len)song.tins[t]=ttO;drawMain();syncWins();}else shutTool(w);}

#include "mix.c"
#include "insp.c"
static void drumAll(void); static int sFor; static u8 sM[PROWS]; static Cell*sCell(int r,int v); static void selShow(void);
#include "tools.c"
static int newMode; static u32 modeEnd; static void setCfgMode(void){cfg[4]=!rtg;if(rtg){p16(cfg+6,SW);p16(cfg+8,SH);}}
static void cmd(int c,int a,int right){
  Part*p=sel>=0?&song.part[sel]:0;int v,i,d=a*(right?10:1);const Zone*z;
  switch(c){
  case C_NEW:if(sure()){newSong();afterSong();status(TX("New song","Neuer Song"));}break;
  case C_OPEN:if(wn[SNG].w&&sngSave)shutTool(SNG);sngSave=0;openTool(SNG);break;
  case C_SAVE:if(hasFile&&song.name[0]&&!(saveFmt==0&&song.mode==2)&&!(saveFmt==1&&song.mode==1)){doSave(saveFmt,0);break;}
  case C_SAVEAS:if(wn[SNG].w&&!sngSave)shutTool(SNG);sngSave=1;mcpy(nmBak,song.name,24);fmt=song.mode==2?1:song.mode==1?0:saveFmt;openTool(SNG);break;
  case C_SONGNAME:if(wn[ASK].w)shutTool(ASK);askWhat=1;mcpy(askB,song.name,21);askB[20]=0;openTool(ASK);break;
  case C_RENAME:if(!p){status(TX("Click a part first","Erst einen Part anklicken"));break;}if(wn[ASK].w)shutTool(ASK);askWhat=0;mcpy(askB,p->name,PNAME);openTool(ASK);break;
  case C_SETUP:if(wn[SET].w)shutTool(SET);else openTool(SET);break;
  case C_QUIT:if(sure())quit=1;break;
  case C_UNDO:selClr();popUndo(0);break;
  case C_REDO:selClr();popUndo(1);break;
  case C_ED:doEd(a);break;
  case C_PART:partOp(a);break;
  case C_EDITPART:if(p)openBlock(2);else status(TX("Click a part first","Erst einen Part anklicken"));break;
  case C_PATPART:if(p)openBlock(0);else status(TX("Click a part first","Erst einen Part anklicken"));break;
  case C_TRN:if(!view&&bkOn){bTrn(a);break;}if(!p)status(TX("Click a part first","Erst einen Part anklicken"));else if(song.drum[p->trk])cmd(C_PTRN,a,0);else{pTrnAll(a);if(view==2){rollCenter();rollAll();}}break;
  case C_SMP:if(wn[SMP].w)shutTool(SMP);else openTool(SMP);break;
  case C_LST:if(wn[LST].w)shutTool(LST);else openTool(LST);break;
  case C_SND:if(wn[SND].w)shutTool(SND);else openTool(SND);break;
  case C_MAC:if(wn[MAC].w)shutTool(MAC);else openTool(MAC);break;
  case C_DELINS:if(yes(TX("Remove this instrument's sample and settings?","Sample und Einstellungen dieses Instruments entfernen?"),TX("Clear|Cancel","Leeren|Abbrechen"))){if(bakN==curIns)smpKeep(1);freeSample(curIns);mset(&ins[curIns],0,sizeof(Ins));ins[curIns].vol=64;mset(mrel[curIns],0,sizeof mrel[0]);setMacro(curIns);dirty=1;drawTrans();syncWins();if(view==1)heads();}break;
  case C_PLAY:if(view==1)pos=curAbs/ROWS<npos()?curAbs/ROWS:pos;startPlay(1,view==1?curAbs%ROWS:0);break;
  case C_PLAYPAT:startPlay(2,0);break;
  case C_STOP:stopPlay();phOff();if(recOn){recOn=edit=0;recKey=-1;drawTrans();drawInfo();status(TX("Recording stopped","Aufnahme beendet"));}break;
  case C_LOOP:if(lpB<=lpA){status(TX("Drag a range in the loop bar at the top first","Erst oben in der Loop-Leiste einen Bereich aufziehen"));break;}lpOn=!lpOn;loopBar();status(lpOn?TX("Loop on","Loop an"):TX("Loop off","Loop aus"));break;
  case C_RECORD:if(recOn){recOn=edit=0;recKey=-1;drawTrans();drawInfo();status(TX("Recording off, the song keeps playing","Aufnahme aus, der Song läuft weiter"));break;}if(view==2&&sel>=0&&!playing){Part*z=&song.part[sel];pos=z->st/ROWS;if(pos>=npos())pos=npos()-1;curAbs=z->st;startPlay(1,z->st%ROWS);}else if(!playing)cmd(C_PLAY,0,0);recOn=edit=1;recTp=recKey=-1;drawTrans();drawInfo();status(TX("Recording, just play along. Space stops it","Aufnahme läuft, einfach mitspielen. Leertaste beendet sie"));break;
  case C_REC:edit=!edit;drawTrans();drawInfo();break;
  case C_TOP:setPos(0);curAbs=0;row=0;if(!view)showAll();drawPos();break;
  case C_SEEK:setPos(pos+a);break;
  case C_VIEW:if(view!=a)setView(a);break;
  case C_ZOOM:if(view==2)hZoom(a,NX+(rr>=rX&&rr<rX+EV?(rr-rX)*RW:0));else if(view==1)hZoom(a,TX0+(curAbs>=arX?(curAbs-arX)*zoom:0));break;
  case C_LH:if(!a)cfg[5]=cfg[10]=0;else cfg[10]=clampi(LH+a,LHMIN,LHX);cfgIo(1);drawView();break;
  case C_UNMUTE:uMute=uSolo=0;setMute();if(view==1)heads();else if(!view){patHead();showAll();}mxDraw();break;
  case C_MODE:setMode(a);break;
  case C_MENU:if(itMenu==a)popShut();else{menuOpen(a);itDrag=0;}break;
  case C_LEN:v=clampi(npos()+d,1,NPOS);if(!a)break;Disable();song.rows=v*ROWS;if(plHi>song.rows||playing==1)plHi=song.rows;if(plAbs>=plHi)plAbs=0;Enable();dirty=1;if(pos>=npos())setPos(npos()-1);if(row>=winLen())row=0;drawTrans();if(view!=2)drawView();break;
  case C_OCT:oct=clampi(oct+a,0,2);drawTrans();break;
  case C_STEP:step=clampi(step+a,0,9);drawTrans();break;
  case C_INS:if(a)setIns(curIns+d);else openTool(LST);break;
  case C_RASTER:if(a){raster=rs[clampi(rsI()+a,0,6)];drawInfo();if(view)drawView();break;}
    {static const char*const l[7]={T2("1/16  Sixteenth","1/16  Sechzehntel"),T2("1/8  Eighth","1/8  Achtel"),T2("1/4  Quarter","1/4  Viertel"),T2("1/2  Half","1/2  Halbe"),T2("1/1  Whole (1 bar)","1/1  Ganze (1 Takt)"),T2("2 bars","2 Takte"),T2("4 bars","4 Takte")};popShut();for(i=6;i>=0;i--)item(l[i],C_RASSET,i,rsI()==i);popOpen(36,CY,150);}break;
  case C_RASSET:raster=rs[clampi(a,0,6)];drawInfo();if(view)drawView();break;
  case C_TEMPO:if(!a){if(wn[ASK].w)shutTool(ASK);askWhat=3;mcpy(askB,num(bpmGet()),4);openTool(ASK);break;}
    {int o=bpmGet(),b=song.bpm,s=song.speed,g=clampi(o+d,32,255);Disable();bpmSet(g);Enable();(void)b;(void)s;}dirty=1;drawTrans();break;
  case C_TOOL:setTool(a);break;
  case C_PST:if(p&&a)pMove((a>0?(p->st/raster+1)*raster:p->st?(p->st-1)/raster*raster:0)-p->st,0,0,1);break;
  case C_PLEN:if(p&&a){v=clampi(p->len+a*raster,1,PROWS-p->off);if(p->st+v<=MAXROWS)sizePart(sel,p->st,v);}break;
  case C_PTRN:if(p&&a&&song.drum[p->trk])status(TX("Drum pitch: use the arrow next to the sample in the drum editor","Tonhöhe der Drums: im Drum-Editor am Pfeil neben dem Sample"));else if(p&&a){pTrnAll(right?12*a:a);if(view==2){rollCenter();rollAll();}}break;
  case C_CONT:if(!a)break;if(song.drum[mst(trk)]){status(TX("Not possible on the drum track","Geht auf der Drumspur nicht"));break;}i=partHere();if(i<0){if(!editCell(pos*ROWS+row,trk))break;i=edPart;}else{int n=0,fr=0;pushUndo();v=song.part[i].tp;
      do{v+=a<0?-1:1;if(v<0)v=NTP-1;if(v>=NTP)v=0;if(!tpEmpty(v)||tpUsed(v))break;if(!fr){fr=1;break;}}while(++n<NTP);Disable();song.part[i].tp=v;partsChanged();Enable();}
    dirty=1;drawInfo();showAll();break;
  case C_LANEPOP:popShut();for(i=0;i<NL;i++)item(lanes[i].l,C_SETLANE,i,lane==i);popOpen(INW+4,SY+LSH,160);break;
  case C_SETLANE:lane=a;drawVals();break;
  case C_PINSPOP:if(p&&song.drum[p->trk])status(TX("On a drum track each row has its own sample","In der Drumspur bestimmt jede Zeile ihr Sample selbst"));else if(p){for(i=0;i<nz;i++)if(zn[i].cmd==C_PINSPOP)break;insMenu(C_SETPINS,0,p->ins,TX("same as track","wie die Spur"),i<nz?zn[i].x:300,CY,160);}break;
  case C_SETPINS:if(p){int n=0;pushUndo();for(i=0;i<song.np;i++)if((view==1?isSel(i):i==sel)&&!song.drum[song.part[i].trk]){song.part[i].ins=a;n++;}dirty=1;if(a)setIns(a);if(view==1){if(n>1)drawArr();else drawLane(p->trk);}drawInfo();if(a&&!playing)hear(25,a);}break;
  case C_SVOL:if(a){stdV=clampi(stdV+(right?4*a:a),1,16);cfgD=frames|1;drawInfo();break;}a=0;                     /* faellt durch */
  case C_SVASK:if(wn[ASK].w)shutTool(ASK);askWhat=a?5:4;mcpy(askB,num(a?80:vNum(stdV)),4);openTool(ASK);break;
  case C_SVSET:selVol(1,a?a:16);break;
  case C_SVADD:selVol(0,a);break;
  case C_SFILT:selFilt(a);break;
  case C_SFX:selVar(1,a);break;
  case C_SCH:selVar(2,a);break;
  case C_CHPOP:{static char n[NOWN][20];popShut();for(i=0;i<NCHD;i++)item(chN[i],C_SCH,i,0);item(0,0,0,0);for(v=i=0;i<NOWN;i++)if(chMask(32+i)>1){add(add(n[i],TX("Own chord ","Eigener Akkord ")),num(i+1));item(n[i],C_SCH,32+i,0);v=1;}if(v)item(0,0,0,0);item(TX("New: play it on the keyboard...","Neu: auf der Klaviatur spielen..."),C_CHOWN,0,0);popOpen(scrX()-10,scrY()-60,170);}break;
  case C_FXPOP:popShut();for(i=0;i<NFX;i++)item(fxN[i],C_SFX,i,0);popOpen(scrX()-10,scrY()-60,170);break;
  case C_CHOWN:chStart();break;
  case C_CHJOIN:chJoin();break;
  case C_WIDE:pairTrk(a,0);break;
  case C_PING:pairTrk(a,1);drawDly();to(MAIN);break;
  case C_ARPPOP:popShut();item(TX("Up","Aufwärts"),C_ARP,0,0);item(TX("Down","Abwärts"),C_ARP,1,0);item(TX("Up and down","Auf und ab"),C_ARP,2,0);item(TX("Up over two octaves","Aufwärts über zwei Oktaven"),C_ARP,3,0);popOpen(scrX()-10,scrY()-20,170);break;
  case C_ARP:selArp(a);break;
  case C_MERGEPOP:mgMenu();break;
  case C_MERGE:mgGo(mst(trk),a);break;
  case C_SLICEPOP:slMenu();break;
  case C_SLICE:slGo(a);break;
  case C_MXFX:mxSetFx(a>>4,a&15);mxDraw();break;
  case C_MXBAKE:mxBake(a);mxDraw();break;
  case C_TUNE:tuneIns(right);break;
  case C_SALL:if(view==2)selAll();break;
  case C_SDEL:selDel();break;
  case C_EDONE:edOpen(a);break;
  case C_TTYPE:setType(a>>8,a&255);break;
  case C_EDINS:{u8 l[NINS];if(a<0)a=mst(trk);if(right&&!song.drum[a]){setType(a,1);break;}                /* Rechtsklick: gleich ein neues Sample laden */
    trk=a;if(view==1)heads();v=p&&p->trk==a&&p->ins&&!song.drum[a]?(l[0]=p->ins,1):trkIns(a,l,NINS);
    if(v==1){edOpen(l[0]);break;}if(!v){if(song.drum[a])status(TX("Choose samples in the drum editor first","Erst im Drum-Editor Samples wählen"));else cmd(C_TINSPOP,a,0);break;}
    popShut();for(i=0;i<v;i++)item(insName(l[i]),C_EDONE,l[i],l[i]==curIns);popOpen(view==1?INW+TX0-80:scrX(),view==1?AY+a*LH+LH/2+9:scrY(),150);}break;
  case C_TINSPOP:if(a<0){a=mst(trk);if(view!=1)setView(1);}trk=a;if(song.drum[a]){popShut();typItems(a,3);item(TX("Drum track using 1 track","Drumspur mit 1 Spur"),C_DRUM,a<<8|1,song.drum[a]==1);item(TX("Drum track using 2 tracks","Drumspur mit 2 Spuren"),C_DRUM,a<<8|2,song.drum[a]==2);item(0,0,0,0);item(TX("Back to normal track","Wieder normale Spur"),C_DRUM,a<<8,0);popOpen(INW+20,AY+a*LH+LH/2+9,170);break;}insMenu(C_SETTINS,a,song.tins[a],TX("Per note (as in the pattern)","je Note (wie im Pattern)"),INW+20,AY+a*LH+LH/2+9,170);break;
  case C_SETTINS:i=a>>8;a&=255;pushUndo();song.tins[i]=a;trk=i;dirty=1;if(a)setIns(a);heads();if(a&&!playing)hear(25,a);status(a?TX("Track instrument set","Instrument der Spur gesetzt"):TX("Instrument is set per note again","Instrument steht wieder je Note"));break;
  case C_DRUMNEW:if(a<0)a=mst(trk);if(song.drum[a]){if(view!=1)setView(1);cmd(C_TINSPOP,a,0);break;}
    v=yesN(TX("Drum track: with two tracks, two hits can sound\nat the same time, such as bass drum and hi-hat.\nYou can change this later.","Drumspur: Mit zwei Spuren können zwei Schläge\ngleichzeitig klingen, zum Beispiel Bassdrum und HiHat.\nDas lässt sich später umstellen."),TX("1 track|2 tracks|Cancel","1 Spur|2 Spuren|Abbrechen"));if(!v)break;
    trk=a;setDrum(a,v);drawView();break;
  case C_DRUM:setDrum(a>>8,a&255);drawView();break;
  case C_SETPAD:i=a>>8;a&=255;if(!a&&!yes(TX("Clear this row and all of its hits?","Diese Zeile mit allen ihren Schlägen leeren?"),TX("Clear|Cancel","Leeren|Abbrechen")))break;v=song.kit[i].ins?song.kit[i].note:25;{int d=0;while(a&&padDup(i,a,v)&&v<46){v+=2;d=1;}setPad(i,a,v);if(d)status(TX("Same sample as in another row, so it is tuned higher","Gleiches Sample wie in einer anderen Zeile, deshalb höher gestimmt"));}if(a){setIns(a);if(!playing)hear(song.kit[i].note,a);}selPad=i;if(view==2){drumAll();drawVals();}break;
  case C_PADTUNE:i=a>>8;v=(a&255)-64+song.kit[i].note;if(song.kit[i].ins){int d=v<song.kit[i].note?-1:1;v=clampi(v,1,48);while(v>0&&v<49&&padDup(i,song.kit[i].ins,v))v+=d;if(v<1||v>48)break;setPad(i,song.kit[i].ins,v);if(!playing)hear(song.kit[i].note,song.kit[i].ins);drumAll();{char b[30],*q=b;q=add(q,TX("Pitch ","Tonhöhe "));note3(song.kit[i].note,q);status(b);}}break;
  case C_PADNEW:for(v=1;v<NINS;v++){int k;for(k=0;k<KIT&&song.kit[k].ins!=v;)k++;if(!ins[v].len&&!ins[v].own&&k==KIT)break;}if(v>=NINS){status(TX("No free instrument left","Kein freies Instrument mehr"));break;}setIns(v);setPad(a,v,song.kit[a].ins?song.kit[a].note:25);selPad=a;drumAll();openTool(SMP);break;
  case C_DLY:i=mst(a&63);{Dly*d=&song.dly[i];if(!d->time){d->time=4;d->vol=50;d->rep=3;}if(!right){pushUndo();d->on=!d->on;dirty=1;status(d->on?TX("Delay on, right-click D for its settings","Delay an, Rechtsklick auf D für die Einstellungen"):TX("Delay off","Delay aus"));}
    dlyT=i;if(right||(d->on&&!(a&64)))openTool(DLY);drawDly();to(MAIN);if(view==1)laneHead(i);else if(!view)showAll();mxDraw();}break;
  case C_MEM:{char b[80],*q=b;memRead();for(i=0;i<2;i++)if(memT[i]){q=add(q,i?"   Fast ":"Chip ");q=add(q,num(memF[i]>>10));q=add(q,TX(" KB free of "," KB frei von "));q=add(q,num(memT[i]>>10));}status(b);}break;
  case C_SYN:case C_SYG:case C_SYSTEP:case C_SYW:case C_SYK:case C_SYPOP:case C_SYSET:case C_SYNEW:case C_SYRND:synCmd(c,a,right);break;
  case C_PADSID:for(v=1;v<NINS;v++){int k;for(k=0;k<KIT&&song.kit[k].ins!=v;)k++;if(!ins[v].len&&!ins[v].own&&k==KIT)break;}if(v>=NINS){status(TX("No free instrument left","Kein freies Instrument mehr"));break;}setIns(v);setPad(a,v,song.kit[a].ins?song.kit[a].note:25);selPad=a;drumAll();if(wn[SID].w)shutTool(SID);syG=NSG-1;lSyn.sel=lSyn.top=0;openTool(SID);break;
  case C_DLYWIN:cmd(C_DLY,mst(trk),1);break;
  case C_DTIME:song.dly[dlyT].time=clampi(song.dly[dlyT].time+(right?4*a:a),1,32);dirty=1;drawDly();break;
  case C_DVOL:song.dly[dlyT].vol=clampi(song.dly[dlyT].vol+5*a,10,90);dirty=1;drawDly();break;
  case C_DREP:song.dly[dlyT].rep=clampi(song.dly[dlyT].rep+a,1,8);dirty=1;drawDly();break;
  case C_MUTE:a=mst(a);v=dV(a)==2?3:1;if(uMute>>a&1)uMute&=~(v<<a);else uMute|=v<<a;setMute();if(view==1)laneHead(a);else if(!view){patHead();showAll();}mxDraw();break;
  case C_SOLO:a=mst(a);v=dV(a)==2?3:1;if(uSolo>>a&1)uSolo&=~(v<<a);else uSolo|=v<<a;setMute();if(view==1)laneHead(a);else if(!view){patHead();showAll();}mxDraw();break;
  case C_MIX:if(cfg[14]&2)mxShow(0,!wn[MXW].w);else mxShow(1,!(cfg[14]&1));break;
  case C_MXDOCK:if(wn[MXW].w)mxShow(1,1);else mxShow(0,1);break;
  case C_MXB:mxCmd(a,right);break;
  case C_MXF:mxGrab(a,right);break;
  case C_MXFLT:mxSetFlt(a>>4,a&15);mxDraw();break;
  case C_MXP:mxPump(a);mxDraw();break;
  case C_LED:pushUndo();song.led=ledNow()?2:1;ledSet();dirty=1;mxDraw();status(song.led==1?TX("LED filter on: all tracks sound softer","LED-Filter an: alle Spuren klingen weicher"):TX("LED filter off: full treble","LED-Filter aus: volle Höhen"));break;
  case C_ADDTRK:addTrack();break;
  case C_INSP:cfg[14]^=4;cfgD=frames|1;drawTools();if(view){drawView();drawPos();}status(cfg[14]&4?view?"":TX("The inspector appears next to the tracks and notes, not in the pattern","Den Inspektor gibt es neben Spuren und Noten, nicht im Pattern"):"");break;
  case C_SWING:pushUndo();Disable();song.swing=a;Enable();dirty=1;status(a?TX("Swing on, also in the saved song","Swing an, auch im gespeicherten Song"):TX("Swing off","Swing aus"));break;
  case C_INB:inCmd(a,right);break;
  case C_INFD:inGrab(right);break;
  case C_ITRN:if(a)inTrn(right?12*a:a);else if(right)inTrn(-song.ttrn[mst(trk)]);break;
  case C_IOFF:if(a)inOff(a);else if(right)inOff(-song.toff[mst(trk)]);break;
  case C_SRFLD:srFocus(1);break;
  case C_SRCAT:srSet(a);break;
  case C_SRNEW:srAgain();break;
  case C_PARENT:if(!a&&srOn){srOff();break;}if(cutDir(dr[a].path,0)){if(a)rereadSng();else rereadSmp();}break;
  case C_DISK:if(srOn)srOff();nextDir(a);break;
  case C_OK:okWin(a);break; case C_CANCEL:cancelWin(a);break;
  case C_FMT:if((a&&song.mode==1)||(!a&&song.mode==2)){status(a?TX("7 tracks can only be saved as TFMX","7 Spuren gehen nur als TFMX"):TX("8 tracks can only be saved as MOD","8 Spuren gehen nur als MOD"));break;}fmt=a;fmtBtns();break;
  case C_KVAL:klChange(a>>1,(a&1?1:-1)*(right?10:1));break;
  case C_SED:sedCmd(a);break;
  case C_ENV:{int e[4],k=a>>1,w;if(ins[curIns].own){status(TX("This instrument uses a custom macro","Dieses Instrument nutzt ein eigenes Makro"));break;}envOf(&ins[curIns],e);w=k==2?2:e[k]<10?1:e[k]<50?2:5;envSet(k,e[k]+(a&1?w:-w)*(right?5:1));eEnv();if(wn[MAC].w)drawMac();}break;
  case C_AUTO:if(!ins[curIns].own)status(TX("It becomes a custom macro as soon as you change something","Sobald du etwas änderst, wird es ein eigenes Makro"));else if(ins[curIns].pool)status(TX("This song's macro stays custom","Das Makro dieses Songs bleibt eigen"));else{ins[curIns].own=0;setMacro(curIns);dirty=1;syncWins();}break;
  case C_LANG:if(cfg[11]==a)break;cfg[11]=a;status("");for(i=SMP;i<POP;i++)if(wn[i].w){if(i==SET||i==DLY||i==SID||i==MXW)SetWindowTitles(wn[i].w,tr(toolT[i]),~0UL);else shutTool(i);}a=cfg[2];            /* faellt durch: alles neu zeichnen */
  case C_THEME:cfg[2]=a;useTheme(a);layout();drawMain();for(i=SMP;i<=SET;i++)if(wn[i].w){if(i==SMP)drawSmp();else if(i==SNG)drawSng();else if(i==LST)drawLst();else if(i==SND)drawSnd();else if(i==MAC)drawMac();else drawSet();}drawDly();drawSyn();if(wn[MXW].w)mxDraw();cfgIo(1);break;
  case C_RATE:cfg[3]=a;useRate();drawSet();cfgIo(1);break;
  case C_SIZE:popShut();for(i=0;i<nMd;i++)item(mdN[i],C_SETSIZE,i+1,rtg&&md[i][0]==SW&&md[i][1]==SH);if(nMd)item(0,0,0,0);item(TX("Amiga chipset 640 x 512","Amiga-Chipsatz 640 x 512"),C_SETSIZE,0,!rtg);
    popOpen(wn[SET].w?(s16)g16((u8*)wn[SET].w+4)+12:(SW-200)/2,wn[SET].w?(s16)g16((u8*)wn[SET].w+6)+188:80,180);break;
  case C_SETSIZE:if(a?(rtg&&md[a-1][0]==SW&&md[a-1][1]==SH):!rtg)break;newMode=a+1;break;
  case C_KEEP:if(a){modeEnd=0;shutTool(ASK);if(a==2){setCfgMode();cfgIo(1);}status(a==2?TX("Resolution saved","Auflösung gespeichert"):TX("Resolution is used until you quit","Auflösung gilt bis zum Beenden"));}else newMode=-1;break;
  }(void)z;
  to(MAIN);
}

/* ---------- Maus ---------- */
static int lpRow(int x); static int lpNear(int x);
static void selUp(void); static void pmEnd(void); static void mqStart(int x,int y); static void pSize(int d); static int pLim(int*ds,int*dt,int*len); static void pLanes(void); static int selDown(int x,int y,int right); static void selDrag(int x,int y); static void mqDrag(int x,int y); static void mqEnd(void);
static int lmb,rep,frames,mx,my,dragK,dragI,dragO,dragS,dragV,dragSB,lastP=-1,lastClk,lastL=-1; static Zone repZ; static List*dragL; static int repR;
static int dragN,dnR,dnE,dnTp,laneR=-1,laneP=-1;
static void velOne(int r,int y){const Lane*l=&lanes[lane];int v,H=VH,k,w=0;Cell*c;if(r<0||r>=pLen())return;
  c=lCell(r);if(drumSel()&&!c->note)return;
  if(dragV==2){laneDel(c);dirty=1;volBar(r);return;}
  if(lane==2&&drumSel()){status(TX("On a drum track the row decides the sample","In der Drumspur bestimmt die Zeile das Sample"));return;}
  if(lane==2&&insAt(sel,song.part[sel].trk)){status(TX("The part or track has a fixed instrument","Part oder Spur hat ein festes Instrument"));return;}
  k=laneGet(c,&w);if(k==2){status(TX("This row already has another effect","Diese Zeile hat schon einen anderen Effekt"));return;}if(!k&&l->note&&(!c->note||c->note==NOTEOFF||(lane>2&&c->fx)))return;
  if(l->lo<0){int m=VY+H/2;v=y>m?-((y-m)*-l->lo/(H/2-1)):(m-y)*l->hi/(H/2-1);}else v=l->lo+(VY+H-1-y)*(l->hi-l->lo+1)/(H-1);
  v=clampi(v,l->lo,l->hi);if(k&&v==w&&laneR==r)return;
  laneR=r;laneSet(c,v);dirty=1;volBar(r);if(lane==1&&view==2)rollAll();laneInfo(r);}
static void velAt(int x,int y){int r=rX+clampi((x-LX)/LW,0,EV-1);to(VIEW);if(laneP<0)laneP=r;while(laneP!=r){laneP+=laneP<r?1:-1;if(laneP!=r)velOne(laneP,y);}velOne(r,y);}
static int rollN(int y){int n=rollLo+RN-1-(y<NTY?-1:(y-NTY)/RH);return clampi(n,1,NOTEMAX);}
static int nFx(const Cell*c){return c->fx==3||c->fx==14;}          /* Effekt gehoert zur Note */
static void noNote(Cell*c){c->note=c->ins=c->vol=0;if(nFx(c))c->fx=c->par=0;}
static Cell dnM;
static void putNote(Cell*c){if(nFx(c))c->fx=c->par=0;c->note=dnM.note;c->ins=dnM.ins;c->vol=dnM.vol;if(nFx(&dnM)&&!c->fx){c->fx=dnM.fx;c->par=dnM.par;}}
static Cell dnC[PROWS];static int dnLen,dnG,dnY,dnR0;   /* Part ohne die gezogene Note, Laenge (0 = bis zur naechsten), Griffpunkt */
static void rollMove(int d){if(view==2&&drumSel()){selPad=clampi(selPad+(d>0?-1:1),0,KIT-1);drumAll();drawVals();return;}int o=rollLo;rollLo+=d;rollFix();if(o!=rollLo)rollAll();}
static Cell*pBase(void){return cells[song.part[sel].tp];}
static void offClr(int r,int len);
static void dnPut(int r){int d=dnM.note,L=pLen();Disable();mcpy(pBase(),dnC,sizeof dnC);dnM.note=unTrn(d,pTrn());putNote(pCell(r));dnM.note=d;offClr(r,dnLen);
  if(dnLen&&r+dnLen<L){int e=noteEnd(r);Cell*c=pCell(r+dnLen);if(e>r+dnLen&&!c->note){noNote(c);c->note=NOTEOFF;}}
  Enable();rollSel=r;}
static int noteAt(int r,int n){for(;r>=0;r--){Cell*c=pCell(r);if(c->note==NOTEOFF)return -1;if(c->note)return trNote(c->note)==n?r:-1;}return -1;}
/* Note unter der Maus: 0 nichts, 1 Koerper, 2 rechtes Ende (Laenge); *k = ihre Zeile */
static int noteHit(int x,int y,int*k){int r=rX+(x-NX)/RW,n=rollN(y),e,xe;if(x<NX||y<NTY||y>=NTY+RN*RH||r>=pLen()||r>=rX+EV)return 0;
  *k=noteAt(r,n);if(*k<0){if(r>0&&(x-NX)%RW<3&&(*k=noteAt(r-1,n))>=0&&noteEnd(*k)==r)return 2;return 0;}
  e=noteEnd(*k);xe=NX+(e-rX)*RW;if(tool!=3&&(e-*k)*RW>=18&&x-(NX+(*k-rX)*RW)<5)return 3;return xe-x<=(e-*k>1?6:RW/3)?2:1;}
static int nSnap(int r){return r/raster*raster;}
static void rScroll(int v){int o=rX;rX=v;rXfix();if(o!=rX){if(view==2)drawRoll();else drawVals();}}
static void rollCut(int k,int r,int raw){Cell c;int e=noteEnd(k);if(r<=k||r>=e)r=raw;if(r<=k||r>=e)r=k+(e-k)/2;if(r<=k||r>=e){status(TX("The note is too short to cut","Die Note ist zu kurz zum Schneiden"));return;}if(!edOwn(sel))return;Disable();c=*pCell(k);{Cell*d=pCell(r);d->note=c.note;d->ins=c.ins;d->vol=c.vol;}Enable();dirty=1;rollAll();drawVals();status(TX("Note cut","Note geschnitten"));}
static void rollGlue(int k){int e=noteEnd(k),L=pLen(),m=e;while(m<L&&(!pCell(m)->note||pCell(m)->note==NOTEOFF))m++;if(m>=L){status(TX("There is no later note","Dahinter kommt keine Note mehr"));return;}if(!edOwn(sel))return;Disable();for(;e<=m;e++)if(pCell(e)->note)noNote(pCell(e));Enable();dirty=1;rollAll();drawVals();status(TX("Notes joined","Noten verbunden"));}
/* Drum-Editor: jede Zeile ein Sample, Klick setzt oder loescht, Ziehen malt weiter */
static void padMenu(int i){int k;popShut();for(k=1;k<NINS;k++)if((ins[k].len||ins[k].own)&&!vB[k])item(insName(k),C_SETPAD,i<<8|k,song.kit[i].ins==k);if(itN)item(0,0,0,0);item(TX("Load new sample...","Neues Sample laden..."),C_PADNEW,i,0);item(TX("Choose SID drum...","SID-Drum wählen..."),C_PADSID,i,0);
  if(song.kit[i].ins){item(0,0,0,0);item(TX("Semitone up","Halbton höher"),C_PADTUNE,i<<8|65,0);item(TX("Semitone down","Halbton tiefer"),C_PADTUNE,i<<8|63,0);item(TX("Octave up","Oktave höher"),C_PADTUNE,i<<8|76,0);item(TX("Octave down","Oktave tiefer"),C_PADTUNE,i<<8|52,0);item(TX("Clear row","Zeile leeren"),C_SETPAD,i<<8,0);}popOpen(INW+8,NTY+i*RH+RH,160);}
static int dpOn,dpL;
static void drumTo(int r){int s=dpL,ok=1;if(r<0)r=0;if(r>=pLen())r=pLen()-1;r=r/raster*raster;if(r==dpL)return;Disable();while(s!=r){s+=r>s?raster:-raster;if(dpL<-999)s=r;if(!drumPut(sel,s,selPad,dpOn))ok=0;}Enable();dpL=r;rr=r;dirty=1;drumAll();drawVals();drawPos();if(!ok)status(TX("No more than two hits at the same time","Mehr als zwei Schläge gleichzeitig gehen nicht"));}
static void drumDown(int x,int y,int right){int i=(y-NTY)/RH,r=rX+(x-NX)/RW;if(i<0||i>=KIT)return;
  if(x<NX-4){selPad=i;drumAll();drawVals();if(song.kit[i].ins&&!right&&x<NX-24){setIns(song.kit[i].ins);hear(song.kit[i].note,song.kit[i].ins);to(MAIN);}else padMenu(i);return;}
  if(x<NX||r>=pLen()||r>=rX+EV)return;if(selDown(x,y,right))return;selPad=i;if(!song.kit[i].ins){drumAll();drawVals();padMenu(i);return;}
  if(!edOwn(sel))return;if(dV(song.part[sel].trk)==2&&!ensure2(sel))return;
  r=r/raster*raster;dpOn=!right&&!hitAt(&song.part[sel],r,i);dpL=-9999;dragN=5;dnTp=sel;if(dpOn&&!playing)hear(song.kit[i].note,song.kit[i].ins);drumTo(r);}
static void rollDown(int x,int y,int right){
  int r=rX+(x-NX)/RW,n=rollN(y),k=-1,e,h;Cell*c;
  if(drumSel()){drumDown(x,y,right);return;}
  if(x<NX-4){hear(tTn(n),insNow());return;}if(x<NX||r>=pLen()||r>=rX+EV)return;
  if(selDown(x,y,right))return;h=noteHit(x,y,&k);
  if(right){if(k<0){c=pCell(r);if(!c->note||c->note==NOTEOFF)return;k=r;}e=noteEnd(k);if(!edOwn(sel))return;Disable();noNote(pCell(k));if(e<pLen()&&pCell(e)->note==NOTEOFF)noNote(pCell(e));Enable();dirty=1;rollSel=-1;rollAll();drawVals();return;}
  if(tool==1||tool==2){if(!h){status(TX("Click a note","Auf eine Note klicken"));return;}if(tool==1)rollCut(k,nSnap(r+raster/2),r+((x-NX)%RW>=RW/2));else rollGlue(k);return;}
  if(!edOwn(sel))return;dnLen=0;dnG=0;dnY=n;dragN=1;dnTp=sel;dirty=1;
  if(!h){int s=nSnap(r),q;k=s;for(q=s;q<=r;q++)if(pCell(q)->note&&pCell(q)->note!=NOTEOFF)k=r;          /* neue Note: fuellt genau ein Rasterfeld */
    dnLen=s+raster-k;c=pCell(k);Disable();noNote(c);Enable();mset(&dnM,0,sizeof dnM);dnM.ins=insNow();dnM.note=n;dnM.vol=nV();}
  else{c=pCell(k);dnM=*c;dnM.note=n;e=noteEnd(k);dnG=r-k;
    if(e<pLen()&&pCell(e)->note==NOTEOFF)dnLen=e-k;
    if(h==2){dragN=3;if(!dnLen)dnLen=e-k;}if(h==3){dragN=4;dnE=e;}
    Disable();noNote(c);if(e<pLen()&&pCell(e)->note==NOTEOFF)noNote(pCell(e));Enable();}
  mcpy(dnC,pBase(),sizeof dnC);dnR=dnR0=k;rr=k;dnPut(k);if(!playing&&dragN<3)hear(tTn(n),insNow());rollAll();drawVals();drawPos();}
static void rollDrag(int x,int y){
  int r=rX+(x-NX)/RW,n,o=dnR;static int w;if(sel!=dnTp||view!=2){dragN=0;return;}
  if(dragN==7){mqDrag(x,y);return;}if(dragN==8){selDrag(x,y);return;}
  if(dragN==5){if((x<NX-8||x>=NX+EV*RW+4)&&pLen()>EV&&++w>4){w=0;rScroll(rX+(x<NX?-4:4));}drumTo(rX+(x<NX?0:x-NX>=EV*RW?EV-1:(x-NX)/RW));return;}
  if((x<NX-8||x>=NX+EV*RW+4)&&pLen()>EV&&++w>4){w=0;rScroll(rX+(x<NX?-4:4));}
  if(dragN==4){int g=rX+(x-NX+RW/2)/RW,m;if(x<NX)g=rX;g=(g+raster/2)/raster*raster;for(m=dnR0-1;m>=0&&(!dnC[song.part[sel].off+m].note||dnC[song.part[sel].off+m].note==NOTEOFF);)m--;g=clampi(g,m+1,dnE-1);if(g==dnR)return;if(dnE<pLen())dnLen=dnE-g;dnR=rr=g;dnPut(g);rollAll();drawVals();drawPos();status(TX("Start of the note changed","Notenanfang geändert"));return;}
  if(dragN==3){int L,g=rX+(x-NX+RW/2)/RW,q=dnR/raster*raster;g=q+(g-q+raster/2)/raster*raster;{int m=dnR+1;while(m<pLen()&&(!pCell(m)->note||pCell(m)->note==NOTEOFF))m++;if(g>m)status(m<pLen()?TX("The next note starts here","Hier beginnt schon die nächste Note"):TX("End of part","Ende des Parts"));r=clampi(g,dnR+1,m);}L=r-dnR;if(L==dnLen)return;dnLen=L;dnPut(dnR);rollAll();if(dnR+L<pLen())volBar(dnR+L);status(TX("Note length changed","Notenlänge geändert"));return;}
  if((y<NTY-2||y>=NTY+RN*RH+2)&&++w>3){w=0;rollMove(y<NTY?1:-1);}
  if(y>=NTY+RN*RH)y=NTY+RN*RH-1;n=rollN(y);
  if(x<NX)r=rX;r-=dnG;if(r<0)r=0;if(r!=dnR0){int d=r-dnR0;d=d>0?(d+raster/2)/raster*raster:-((-d+raster/2)/raster*raster);r=dnR0+d;}r=clampi(r,0,pLen()-1);     /* in Rasterschritten */
  if(dragN==1&&r==dnR&&n==dnY)return;        /* noch nicht bewegt */
  if(dragN==2&&r==dnR&&n==dnM.note)return;
  dragN=2;if(n!=dnM.note&&!playing)hear(tTn(n),insNow());dnM.note=n;dnR=r;rr=r;dnPut(r);rollAll();if(o!=r){volBar(o);volBar(r);}else volBar(r);drawPos();}
static void rollUp(void){if(dragN==7){dragN=0;if(view==2)mqEnd();return;}if(dragN==8){dragN=0;selUp();return;}if(dragN&&tool!=3&&view==2&&rollSel>=0&&!drumSel()){selClr();sM[rollSel]=1;}rollSel=-1;if(dragN&&view==2){rollAll();drawVals();}dragN=0;}
static int pianoKey(int k);
static void arScroll(int a); static int mqOn;
#include "sel.c"
#include "ced.c"
static void arScroll(int a){int m=lastRow()+64-arVis(),o=arX,t;if(m<0)m=0;arX=clampi(a&~7,0,m);if(arX==o)return;to(VIEW);arHead();for(t=0;t<NT;t++)drawLane(t);arBar();}
static int ghX,ghY,ghT7;
static int lpM,lpG,lpX0,lpS[3];
static int lpRow(int x){int a=view==2?(sel>=0?song.part[sel].st:0)+rX+(x-NX)/RW:arX+(x-TX0)/zoom;return clampi(a,0,song.rows);}
static int lpNear(int x){int a=lpX(lpA),b=lpX(lpB);if(lpB<=lpA)return 0;if(x>=b-5&&x<=b+4)return 2;if(x>=a-4&&x<=a+5)return 1;return 0;}
static void lpDrag(int x){int a=lpRow(x),g=(a+raster/2)/raster*raster,l=lpA,r=lpB,o=lpOn;if(x-lpX0<3&&lpX0-x<3&&lpA==lpS[0]&&lpB==lpS[1])return;
  if(lpM==0){if(a>=lpG){l=lpG;r=snap(a)+raster;}else{l=snap(a);r=lpG+raster;}o=1;}else if(lpM==1){l=g<r?g:r-1;}else if(lpM==2){r=g>l?g:l+1;}else{int n=lpS[1]-lpS[0];l=snap(a-lpG<0?0:a-lpG+raster/2);if(l+n>song.rows)l=song.rows-n;if(l<0)l=0;r=l+n;}
  if(r>song.rows)r=song.rows;if(r<=l||(l==lpA&&r==lpB&&o==lpOn))return;Disable();lpA=l;lpB=r;lpOn=o;Enable();loopBar();{char b[40],s[12],*p=b;p=add(p,"Loop ");posStr(s,l);p=add(p,s);p=add(p,TX(" to "," bis "));posStr(s,r);add(p,s);status(b);}}
static int pbR,pbT,pbX,pbY,arOne=-1,arX0,arY0;
/* Klick ins Pattern: Spur, Spalte und Zeile waehlen */
static void patClick(int x,int r){int i=(x-29)/TWP,cx;if(i>=NT)return;trk=i;cx=((x-34)-i*TWP)/6;for(fld=0;fld<6&&cx>=fo[fld+1];)fld++;if(!playing&&r>=0&&r<winLen())row=r;patHead();showAll();drawInfo();drawPos();}
static void patDrag(int x,int y){static int w;int r,t;if((y<PTY||y>=PTY+PRN*13)&&!playing&&bkOn&&++w>2){w=0;if(y<PTY?row>0:row<winLen()-1)go(row+(y<PTY?-1:1));}
  if(!bkOn){if(pbR<0||(x-pbX<4&&pbX-x<4&&y-pbY<4&&pbY-y<4))return;bkOn=1;bkP=pos;bkR=pbR;bkT=pbT;bkR2=-1;}
  r=clampi(row+(y<PTY?-1:(y-PTY)/13)-CR,0,winLen()-1);t=clampi((x-29)/TWP,0,NT-1);if(r==bkR2&&t==bkT2)return;bkR2=r;bkT2=t;showAll();}
static void viewDown(int x,int y,int right){
  int i;Part*p;
  if(view&&y>=CY&&y<CY+LPH&&x>=(view==2?NX:TX0)){int a=lpRow(x),n=lpNear(x);if(right){lpOn=lpA=lpB=0;loopBar();status(TX("Loop cleared","Loop gelöscht"));return;}
    lpS[0]=lpA;lpS[1]=lpB;lpS[2]=lpOn;lpM=n?n:lpB>lpA&&a>=lpA&&a<lpB?3:0;lpG=lpM==3?a-lpA:snap(a);lpX0=x;dragK=9;return;}
  if(view&&sel>=0&&pLen()>EV&&y>=SY&&y<SY+LSH&&x>=RSX-4){dragK=8;return;}
  if(view&&y>=VY-2&&y<MB){if(sel<0||x<LX||x>=LX+EV*LW)return;dragV=right?2:1;laneR=laneP=-1;if(!edOwn(sel))return;velAt(x,y);return;}
  if(view==2&&y>=CY+LPH&&y<NTY){int r=rX+(x-NX)/RW;if(x<NX||r>=pLen()||r>=rX+EV)return;rr=nSnap(r);rollCur();drawPos();if(playing==1){Disable();plAbs=song.part[sel].st+r;plTick=0;Enable();}return;}          /* Lineal: Cursor setzen */
  if(view==2){if(y>=NTY&&y<NTY+RN*RH){if(x>=VW-16&&!drumSel()){dragK=5;return;}rollDown(x,y,right);}return;}
  if(!view){if(y<CY+20){i=(x-29)/TWP;if(x>=29&&i<NT){trk=i;patHead();showAll();drawInfo();}return;}
    {int r=row+(y-PTY)/13-CR;if(x<29||(x-29)/TWP>=NT||r<0||r>=winLen())return;
      if(right){if(bkOn)bMenu();else{patClick(x,r);bMenu();}return;}
      if(mQ&3){if(!bkOn||bkP!=pos){bkOn=1;bkP=pos;bkR=row;bkT=trk;}bkR2=r;bkT2=(x-29)/TWP;showAll();dragK=12;pbR=-1;return;}
      pbR=r;pbT=(x-29)/TWP;pbX=x;pbY=y;dragK=12;if(bkOn)bkClr();}return;}
  if(y>=ASY&&y<SY){if(x>=TX0)dragK=4;return;}
  {int t=mst(clampi((y-AY)/LH,0,TRACKS-1)),a=arX+(x-TX0)/zoom,k,ot,os;if(y>=AY+NT*LH)t=NT;
    if(x>=TX0-7&&x<TX0+(y<AY?4:2)){dragK=6;ghX=x;xorr(ghX,CY,1,ASY-CY);status(TX("Width of the track column","Breite der Spurspalte"));return;}
    if(x<TX0&&y>AY+8&&y<=AY+NT*LH+8){int tol=x<20?7:3,d=(y-AY+tol)/LH;if(d>NT)d=NT;if(d>0&&y-AY-d*LH<=(d==NT?8:2)){ghT7=d;ghY=y;dragK=7;xorr(0,ghY,VW,1);status(TX("Height of all tracks","Höhe aller Spuren"));return;}}
    if(y<AY){if(x>=TX0&&a<song.rows){pos=a/ROWS;if(playing==1){Disable();plAbs=a;plTick=0;Enable();}curAbs=snap(a);arHead();drawLane(trk);drawPos();}return;}
    if(t>=NT)return;
    if(x<TX0){trk=t;heads();return;}
    k=-1;for(i=pfrom[t];i<pfrom[t+1];i++){p=&song.part[pidx[i]];if(a>=p->st&&a<p->st+p->len)k=pidx[i];}
    if(tool&&tool<3&&!right){if(k<0){status(TX("Click a part","Auf einen Part klicken"));return;}trk=t;if(tool==2){gluePart(k);return;}p=&song.part[k];{int g=raster>1?raster:4,c=(a+g/2)/g*g;if(c<=p->st||c>=p->st+p->len)c=a;if(c<=p->st||c>=p->st+p->len){status(TX("Too close to the edge","Zu nah am Rand"));return;}splitAt(k,c);}return;}
    /* wie Cubase: Klick waehlt aus, Shift nimmt dazu oder weg, auf leerer Flaeche beginnt ein Rahmen und der Cursor springt dorthin */
    if(k!=sel)rX=0;
    if(k<0){int dbl=frames-lastClk<25&&lastP==-2&&!right;lastP=dbl?-1:-2;lastClk=frames;ot=trk;trk=t;if(!(mQ&3)&&sel>=0){pOne(-1);pLanes();}curAbs=snap(a);if(!playing&&a/ROWS<npos())pos=a/ROWS;if(ot!=t)drawLane(ot);drawLane(t);heads();arHead();drawVals();drawInfo();drawPos();
      if(right){pMenu(0);return;}if(dbl){freshPart(a/ROWS*ROWS+((a%ROWS)&~15),t);return;}mqStart(x,y);dragN=0;dragK=11;return;}
    arOne=-1;ot=trk;trk=t;
    if(mQ&3&&!(mQ&0x30)&&!right){pFix();if(isSel(k)&&pCnt()>1){song.part[k].mk=0;if(k==sel)for(i=0;i<song.np;i++)if(song.part[i].mk)sel=i;pLanes();lastP=-1;return;}if(sel>=0)song.part[sel].mk=1;song.part[k].mk=1;sel=k;pLanes();}
    else if(!isSel(k)){os=pCnt();{int o=sel;pOne(k);if(os>1)pLanes();else{if(o>=0&&song.part[o].trk!=t&&song.part[o].trk<NT)drawLane(song.part[o].trk);drawLane(ot);drawLane(t);heads();drawVals();drawInfo();}}}
    else{if(pCnt()>1)arOne=k;if(sel!=k){sel=k;drawVals();drawInfo();}heads();}
    if(frames-lastClk<25&&lastP==k&&!right&&!(mQ&0x3b)){lastP=-1;pOne(k);openBlock(2);return;}
    lastP=k;lastClk=frames;
    if(right){pMenu(1);return;}
    {int w,e;p=&song.part[k];w=p->len*zoom;e=w>=40?9:w>=24?7:w>=12?3:0;dragI=k;dragO=a-p->st;dragS=arX0=x;arY0=y;dragK=x>=rowX(p->st+p->len)-e&&e?2:x<rowX(p->st)+e&&e?3:1;}}
}
static int dgS,dgL,dgT,dgOk;
static void dragCalc(int x,int y){
  Part*p=&song.part[dragI];int a=arX+(x<TX0?-1:(x-TX0)/zoom),t=y<AY?0:(y-AY)/LH;
  dgOk=1;dgS=p->st;dgL=p->len;dgT=p->trk;
  if(dragK==1){if(y<CY-10||y>SY+10){dgOk=0;return;}dgT=mst(clampi(t,0,NT-1));{int v=a-dragO,dx=x>dragS?x-dragS:dragS-x,dy=y>arY0?y-arY0:arY0-y,ds,dt;dgS=dx<3?p->st:v<=0?0:(v+raster/2)/raster*raster;if(modQ&8){if(dx>dy)dgT=p->trk;else dgS=p->st;}          /* Strg: nur eine Richtung */
      ds=dgS-p->st;dt=dgT-p->trk;pLim(&ds,&dt,0);dgS=p->st+ds;dgT=mst(p->trk+dt);}}
  else if(dragK==2){int e=snap(a+1);if(e<=p->st)e=p->st+1;if(e-p->st>PROWS-p->off)e=p->st+PROWS-p->off;if(e>MAXROWS)e=MAXROWS;dgL=e-p->st;}
  else if(dragK==3){int b=snap(a<0?0:a);if(b>=p->st+p->len)b=p->st+p->len-1;{int m=p->st-p->off-headRoom(p);if(b<m)b=m;if(b<0)b=0;}dgS=b;dgL=p->st+p->len-b;}
}
static void dragArr(int x,int y){
  static int wait;char b[60],*q=b;Part*p;
  if(dragK==9){lpDrag(x);return;}if(dragK==11){mqDrag(x,y);return;}if(dragK==12){patDrag(x,y);return;}
  if(dragK==10){y=clampi(y,CB-mxMax(),CB-MXMIN);if(y!=ghY){to(MAIN);xorr(0,ghY,SW,1);ghY=y;xorr(0,ghY,SW,1);}return;}
  if(dragK==8){int L=pLen();if(L>EV)rScroll((x-RSX)*L/RSWW-EV/2);return;}
  if(dragK==7){y=clampi(y,AY+ghT7*LHMIN,AY+ghT7*LHX);if(y!=ghY){to(VIEW);xorr(0,ghY,VW,1);ghY=y;xorr(0,ghY,VW,1);}return;}
  if(dragK==6){x=clampi(x,TX0MIN,VW-230)&~1;if(x!=ghX){to(VIEW);xorr(ghX,CY,1,ASY-CY);ghX=x;xorr(ghX,CY,1,ASY-CY);}return;}
  if(dragK==5){int H=RN*RH,h=H*RN/NOTEMAX;if(h<12)h=12;if(NOTEMAX>RN){int v=NOTEMAX-RN+1-(y-NTY-h/2)*(NOTEMAX-RN)/(H-h),o=rollLo;rollLo=v;rollFix();if(o!=rollLo)rollAll();}return;}
  if(dragK==4){int tot=lastRow()+64,v=arVis();if(tot>v)arScroll((x-TX0)*tot/(VW-TX0)-v/2);return;}
  if(dragI>=song.np){dragK=0;return;}
  p=&song.part[dragI];if((x<TX0-6&&arX>0)||(x>=VW-4&&arX+arVis()<MAXROWS)){if(++wait>5){wait=0;ghost(0,0,0,0);arX+=x<TX0-6?-32/zoom:32/zoom;if(arX<0)arX=0;{int t;arHead();for(t=0;t<NT;t++)drawLane(t);arBar();}}}
  dragCalc(x,y);
  if(!dgOk||(dgS==p->st&&dgL==p->len&&dgT==p->trk)){ghost(0,0,0,0);return;}
  {static int lq;int nq=modQ&0x33;if(ghOn&&nq==lq&&dgS==ghS&&dgL==ghL&&dgT==ghT)return;lq=nq;}
  {char s[12];if(!ghOn)ghM=dragK==1;ghost(1,dgS,dgL,dgT);if(dragK==1&&modQ&0x30)q=add(q,modQ&3?TX("Linked copy: ","Verknüpfte Kopie: "):TX("Copy: ","Kopie: "));posStr(s,dgS);q=add(q,TX("Track ","Spur "));q=add(q,num(dgT+1));q=add(q,"  Start ");q=add(q,s);q=add(q,TX("  Length ","  Länge "));q=add(q,num(dgL));status(b);}
}
static List*listOf(int w){return w==SMP?&lSmp:w==SNG?&lSng:w==LST?&lIns:w==MAC?&lMac:w==SID?&lSyn:0;}
static void mouseDown(int w,int x,int y,int right){
  const Zone*z;List*l;
  if(wn[POP].w){int i=popAt(scrX(),scrY());popSkip=0;if(i>=0){itDrag=2;return;}{int m=itMenu;popShut();if(w!=MAIN||y>=MBH||x>=mnX[7]||m<0||(x>=mnX[m]&&x<mnX[m+1]))return;}}        /* daneben geklickt: nur schliessen, sonst nichts */
  if(w==POP)return;
  if(wn[ASK].w&&w!=ASK){ActivateWindow(wn[ASK].w);return;}
  lmb=1;dragL=0;repZ.rep=0;if(w==MAIN&&edWin>=0&&0)edWin=-1;
  z=zhit(w,x,y);if(z){Zone q=*z;if(q.rep){repZ=q;repR=right;rep=16;}cmd(q.cmd,q.arg,right);return;}
  if(w==MAIN){if(y>=MB&&y<CB){to(MAIN);if(y<MB+6){ghY=y;dragK=10;xorr(0,ghY,SW,1);status(TX("Height of the mixer","Höhe des Mischpults"));}}else if(y>=CY&&y<MB&&x>=INW){to(VIEW);viewDown(x-INW,y,right);to(MAIN);}return;}
  if(w==SND){to(SND);sedDown(x,y);to(MAIN);return;}
  l=listOf(w);if(l&&y>=l->y&&y<l->y+l->rows*LR){if(x>=l->x+l->w-14){dragL=l;return;}if(x>=l->x){int i=l->top+(y-l->y)/LR,dbl;if(i>=l->n)return;dbl=frames-lastClk<25&&lastL==i+w*1000;lastL=i+w*1000;lastClk=frames;
      if(w==MAC){int cx=(x-l->x-6);mkCol=cx<30?0:cx<46?1:cx<160?2:clampi((cx-160)/6+2,2,7);}
      lsSel(l,i);l->pick(dbl);}}
  to(MAIN);
}
static void mouseUp(int x,int y,int shift){
  x-=INW;  int k=dragK;lmb=0;repZ.rep=0;dragV=0;dragK=0;dragL=0;if(dragN)rollUp();if(k==11){pmEnd();return;}if(k==12){if(!bkOn&&pbR>=0)patClick(pbX,pbR);return;}if(k==9){to(MAIN);if(lpM==3&&lpA==lpS[0]&&lpB==lpS[1]){lpOn=!lpOn;loopBar();status(lpOn?TX("Loop on","Loop an"):TX("Loop off","Loop aus"));}return;}if(k==10){to(MAIN);xorr(0,ghY,SW,1);cfg[13]=(CB-clampi(ghY,CB-mxMax(),CB-MXMIN))/2;drawView();cfgIo(1);status("");return;}if(k==7){to(VIEW);xorr(0,ghY,VW,1);cfg[10]=clampi((ghY-AY+ghT7/2)/ghT7,LHMIN,LHX);drawView();cfgIo(1);status("");return;}if(k==6){to(VIEW);xorr(ghX,CY,1,ASY-CY);cfg[5]=mn64(ghX/2,255);drawView();cfgIo(1);status("");return;}if(dragE)sedUp();
  if(wn[POP].w){int i=popAt(scrX(),scrY());if(popSkip){popSkip=0;return;}if(i>=0)popPick(i);return;}
  if(k>=1&&k<=3&&view==1&&dragI<song.np){dragK=k;dragCalc(x,y);dragK=0;ghost(0,0,0,0);if(dgOk){Part*p=&song.part[dragI];if(dgS!=p->st||dgL!=p->len||dgT!=p->trk){if(k==1)pMove(dgS-p->st,dgT-p->trk,!(modQ&0x30)?0:modQ&3?2:1,1);else if(k==2&&pCnt()>1)pSize(dgL-p->len);else sizePart(dragI,dgS,dgL);arOne=-1;}}
    if(arOne>=0&&k==1&&dgOk){pOne(arOne);pLanes();}arOne=-1;}
}
static void hZoom(int d,int x){int a,n;
  if(view==1){n=d>0?(zoom<8?zoom*2:8):(zoom>1?zoom/2:1);if(n==zoom)return;if(x<TX0)x=TX0;a=arX+(x-TX0)/zoom;zoom=n;a-=(x-TX0)/zoom;n=lastRow()+64-arVis();arX=clampi(a&~3,0,n>0?n:0);drawView();}
  else if(view==2){n=clampi(d>0?eZ/2:eZ*2,16,128);if(n==eZ||(n>64&&(VW-NX-18)/n<4)||(n>EV&&EV>=pLen()))return;if(x<NX)x=NX;a=rX+(x-NX)/RW;eZ=n;layout();rX=a-(x-NX)/RW;drawView();}
  {char b[30],*p=b;p=add(p,"Zoom ");p=add(p,num(view==2?6400/eZ:zoom*100));add(p,"%");status(b);}}
static void wheel(int w,int d,int q){List*l=listOf(w);const Zone*z;int x,y;if(wn[POP].w)return;if(w==SID&&(z=zhit(SID,scrX()-(s16)g16((u8*)wn[SID].w+4)-wn[SID].ox,scrY()-(s16)g16((u8*)wn[SID].w+6)-wn[SID].oy))&&z->cmd==C_SYK){synSet(z->arg,synGet(z->arg)-d*(syKn[z->arg].hi>90?3:1));return;}if(l){lsTop(l,l->top+d*3);return;}if(w==SND){sedCmd(d<0?E_ZIN:E_ZOUT);to(MAIN);return;}if(w==MXW&&(z=zhit(MXW,scrX()-(s16)g16((u8*)wn[MXW].w+4)-wn[MXW].ox,mxMy(MXW)))&&z->cmd==C_MXF){mxSet(z->arg,mxVal(z->arg)-d*2);return;}if(w!=MAIN)return;
  x=scrX();y=scrY();z=zhit(MAIN,x,y);if(z&&z->cmd>=C_TEMPO&&z->cmd<=C_CONT){cmd(z->cmd,-d,0);return;}if(z&&z->cmd==C_MXF){mxSet(z->arg,mxVal(z->arg)-d*2);return;}if(z&&z->cmd==C_INFD){mxSet(mst(trk),song.mix[mst(trk)]-d*2);return;}if(z&&(z->cmd==C_ITRN||z->cmd==C_IOFF)){cmd(z->cmd,-d,0);return;}
  if(y<CY||y>=MB)return;if(x<INW)return;x-=INW;if(view&&q&3){hZoom(-d,x);return;}if(view==1){if(q&8)hZoom(-d,x);else arScroll(arX+d*(zoom>4?8:32/zoom));}else if(view==2){if(q&8&&pLen()>EV)rScroll(rX+d*8);else rollMove(-d*2);}else if(!playing)go(clampi(row+d*4,0,winLen()-1));}

/* ---------- Mauszeiger: Doppelpfeile an allem, was sich ziehen laesst; Schere und Kleber ---------- */
enum {M_STD,M_LR,M_UD,M_CUT,M_GLUE,M_PEN,NM};
static const char*const mArt[NM][16]={{0},
 {"................",".....#....#.....","....##....##....","...#o######o#...","..#oooooooooo#..",".#oooooooooooo#.","..#oooooooooo#..","...#o######o#...","....##....##....",".....#....#.....","................"},
 {".......#........","......#o#.......",".....#ooo#......","....#ooooo#.....","...####o####....","......#o#.......","......#o#.......","......#o#.......","...####o####....","....#ooooo#.....",".....#ooo#......","......#o#.......",".......#........"},
 {"##..............","#o#.............",".#o##...........","..#oo#..........","..#ooo#....xxx..","...#ooo#..xxxxx.","....#ooo#xx...xx",".....#oooxx...xx","......#o#ox...xx","......xxo.xxxxx.",".....xxxxx.xxx..","....xx...xx.....","....xx...xx.....","....xx...xx.....",".....xxxxx......","......xxx......."},
 {".....##.........","....#oo#........","....#oo#........","...#xxxx#.......","..#xxxxxx#......","..#oooooo#......","..#oooooo#......","..#oooooo#......","..#oooooo#......","..########......"},
 {"................","...........#....","..........#x#...",".........#oxx#..","........#o#oxx#.",".......#ooo#x#..","......#ooooo#...",".....#ooooo#....","....#ooooo#.....","...#ooooo#......","..#ooooo#.......","..#oooo#........",".#oooo#.........",".##o##..........","####............","##.............."}};
static u16*mData; static int mCur; static const s8 mOf[NM][2]={{0,0},{-7,-5},{-7,-6},{0,0},{-5,0},{0,-15}};
#define MDW (2+16+1)
static int ptrInit(void){int k,y,x;mData=(u16*)AllocMem(NM*MDW*4,CHIP);if(!mData)return 0;mset(mData,0,NM*MDW*4);
  for(k=1;k<NM;k++)for(y=0;y<16&&mArt[k][y];y++){u32 a=0,b=0;for(x=0;x<16;x++){char c=mArt[k][y][x];int v=c=='#'?2:c=='o'?3:c=='x'?1:0;a=a<<1|(v&1);b=b<<1|v>>1;}mData[(k*MDW+1+y)*2]=a;mData[(k*MDW+1+y)*2+1]=b;}return 1;}
static void ptrSet(int k){if(k==mCur||!wn[MAIN].w||!mData)return;mCur=k;if(!k)ClearPointer(wn[MAIN].w);else SetPointer(wn[MAIN].w,mData+k*MDW*2,16,16,mOf[k][0],mOf[k][1]);}
static int partEdge(int x,int y,int*kp){int t,a,k=-1,i,w,e;Part*p;if(x<TX0+2||y<AY||y>=AY+NT*LH)return 0;t=mst((y-AY)/LH);a=arX+(x-TX0)/zoom;
  for(i=pfrom[t];i<pfrom[t+1];i++){p=&song.part[pidx[i]];if(a>=p->st&&a<p->st+p->len)k=pidx[i];}*kp=k;if(k<0)return 0;
  p=&song.part[k];w=p->len*zoom;e=w>=40?9:w>=24?7:w>=12?3:0;return e&&(x>=rowX(p->st+p->len)-e||x<rowX(p->st)+e);}
static void ptrHover(int x,int y){int k,h,X=x;
  if(lmb)return;
  if(wn[POP].w){ptrSet(M_STD);return;}
  if(MXH&&y>=MB&&y<MB+6&&!zhit(MAIN,x,y)){ptrSet(M_UD);return;}
  if(y>=CY&&y<MB){x-=INW;if(x<0){ptrSet(M_STD);return;}}
  if(view&&y>=CY&&y<CY+LPH&&x>=(view==2?NX:TX0)){ptrSet(lpNear(x)?M_LR:M_STD);return;}
  if(view==1&&y>=CY&&y<SY){
    if(x>=TX0-7&&x<TX0+(y<AY?4:2)&&y<ASY){ptrSet(M_LR);return;}
    if(x<TX0&&y>AY+8&&y<=AY+NT*LH+8&&!zhit(MAIN,X,y)){int tol=x<20?7:3,d=(y-AY+tol)/LH;if(d>NT)d=NT;if(d>0&&y-AY-d*LH<=(d==NT?8:2)){ptrSet(M_UD);return;}}
    h=partEdge(x,y,&k);if(tool&&tool<3){ptrSet(y>=AY&&y<AY+NT*LH&&x>=TX0?tool==1?M_CUT:M_GLUE:M_STD);return;}ptrSet(h?M_LR:M_STD);return;}
  if(view==2&&y>=NTY&&y<NTY+RN*RH&&x>=NX&&x<NX+EV*RW){if(tool&&tool<3&&!drumSel())ptrSet(tool==1?M_CUT:M_GLUE);else if(!drumSel()&&noteHit(x,y,&k)>=2)ptrSet(M_LR);else ptrSet(nDr()?M_PEN:M_STD);return;}
  ptrSet(M_STD);}

/* ---------- Hinweise an den Icons: Name und Taste, aus den Menues genommen ---------- */
static const char*tipGet(const Zone*z,const char**kp){int i;*kp=0;
  switch(z->cmd){
  case C_EDINS:if(song.drum[mst(z->arg)])return TX("Open the sound editor","Klang-Editor öffnen");*kp=TX("Right-click: new sample","Rechtsklick: neues Sample");return TX("Open the sound editor","Klang-Editor öffnen");
  case C_INSP:*kp="F9";return TX("Inspector: settings of the track","Inspektor: Einstellungen der Spur");
  case C_ITRN:*kp=TX("Right-click: octave","Rechtsklick: Oktave");return TX("Transpose the track","Spur transponieren");
  case C_IOFF:return TX("Play the track earlier or later","Spur früher oder später spielen");
  case C_INFD:*kp=TX("Right-click: 100 %","Rechtsklick: 100 %");return TX("Volume","Lautstärke");
  case C_MIX:*kp="F10";return TX("Mixer","Mischpult");
  case C_ADDTRK:return TX("Add track","Spur hinzufügen");
  case C_LED:return TX("LED filter of the Amiga, for all tracks","LED-Filter des Amiga, für alle Spuren");
  case C_MXF:*kp=TX("Right-click: 100 %","Rechtsklick: 100 %");return TX("Volume","Lautstärke");
  case C_MXB:switch(z->arg>>4){case MB_M:return TX("Mute track","Spur stumm schalten");case MB_S:return TX("Solo: play only this track","Solo: nur diese Spur spielen");case MB_D:*kp=TX("Right-click: settings","Rechtsklick: Einstellungen");return TX("Delay on or off","Delay an oder aus");
    case MB_F:*kp=TX("Right-click: off","Rechtsklick: aus");return song.tfx[z->arg&7]?tr(fxN[song.tfx[z->arg&7]]):tr(ftN[song.tflt[z->arg&7]]);case MB_LR:return TX("Side: swap left and right","Seite: links und rechts tauschen");case MB_P:*kp=TX("Right-click: off","Rechtsklick: aus");return song.pump[z->arg&7].src?TX("Pumping is on","Pumpen ist an"):TX("Pumping: quieter with each bass drum","Pumpen: leiser bei jeder Bassdrum");}return 0;
  case C_MUTE:return TX("Mute track","Spur stumm schalten");
  case C_SOLO:return TX("Solo: play only this track","Solo: nur diese Spur spielen");
  case C_DLY:*kp=TX("Right-click: settings","Rechtsklick: Einstellungen");return TX("Delay on or off","Delay an oder aus");
  case C_TINSPOP:return TX("Kind of track and instrument","Art der Spur und Instrument");
  case C_SVOL:*kp=view==2?"F":0;return TX("Volume of new notes","Lautstärke neuer Noten");}
  for(i=0;i<(int)(sizeof menu/sizeof*menu);i++)if(menu[i].l&&menu[i].cmd==z->cmd&&menu[i].arg==z->arg){const char*k=menu[i].k;if(k)k=tr(k);if(k&&*k)*kp=k;
    if(z->cmd==C_TOOL&&z->arg==3&&view!=2)*kp=TX("in the note editor","im Noten-Editor");else if(z->cmd==C_TOOL&&!view)*kp=0;else if(z->cmd==C_TOOL&&z->arg==0&&view==1)*kp="1";return tr(menu[i].l);}
  return 0;}
static int tipId,tipT,tipOff;
static int tipMsg;
static void tipHide(void){tipT=0;tipMsg=0;if(wn[TIP].w){int o=cwin;closeWin(TIP);to(o==TIP?MAIN:o);tipOff=frames;}}
/* zu lange Meldung: Kasten unter der Menuezeile, bis zum naechsten Klick oder fuer fuenf bis zehn Sekunden */
static void msgBox(void){char a[180],*c=0;int w,n=slen(stB),h=20,o=cwin;stLong=0;tipHide();mcpy(a,stB,n+1);w=tw(UI,a);if(w>SW-40){int i=n/2,d;for(d=0;d<n/2;d++){if(a[i+d]==' '){c=a+i+d;break;}if(a[i-d]==' '){c=a+i-d;break;}}if(c){*c++=0;h=34;w=tw(UI,a);d=tw(UI,c);if(d>w)w=d;}}
  w+=16;if(!openWin(TIP,SW-w-4,MBH+2,w,h,0))return;to(TIP);rect(0,0,w,h,LIGHT);frame(0,0,w,h,DARK,DARK);rect(1,1,4,h-2,ACC);tx(UI,10,4,a,TXT);if(c)tx(UI,10,18,c,TXT);tipMsg=200+n*3;to(o);}
static void tipTick(void){const Zone*z=0;const char*l=0,*k=0;char b[60];int i,id=0,x=scrX(),y=scrY(),n,w,kw,h=19,ty;
  if(stLong==1&&!wn[POP].w){msgBox();return;}if(tipMsg){if(!--tipMsg){tipMsg=1;tipHide();}return;}
  if(lmb||wn[POP].w){tipHide();return;}                  /* nach einem Klick erst beim naechsten Icon wieder */
  {for(i=1;i<POP;i++)if(wn[i].w){u8*q=(u8*)wn[i].w;int a=(s16)g16(q+4),c=(s16)g16(q+6);if(x>=a&&x<a+(s16)g16(q+8)&&y>=c&&y<c+(s16)g16(q+10))break;}
    if(i==POP)z=zhit(MAIN,x,y);if(z&&(l=tipGet(z,&k)))id=(z->cmd<<16|(z->arg&0xffff))+1;}
  if(id!=tipId){int q=wn[TIP].w||frames-tipOff<20;tipHide();tipId=id;tipT=q?18:1;return;}
  if(!id||!tipT||wn[TIP].w)return;if(++tipT<28)return;tipT=0;                /* nach gut einer halben Sekunde, beim Weitergehen schneller */
  n=slen(l);if(n>3&&l[n-1]=='.'&&l[n-2]=='.')n-=3;if(n>58)n=58;mcpy(b,l,n);b[n]=0;kw=k?tw(BOLD,k)+12:0;w=tw(UI,b)+14+(k?kw+4:0);
  ty=z->y+z->h;if(ty<y+17)ty=y+17;ty+=3;if(ty+h>SH)ty=z->y-h-4;
  if(!openWin(TIP,x-8,ty,w,h,0))return;to(TIP);rect(0,0,w,h,LIGHT);frame(0,0,w,h,DARK,DARK);tx(UI,7,4,b,TXT);if(k){rect(w-kw-4,3,kw,h-6,FLD);txc(BOLD,w-kw-4,4,kw,k,LCD);}to(MAIN);}

/* ---------- Tastatur ---------- */
static const u8 lowK[]={0x31,0x21,0x32,0x22,0x33,0x34,0x24,0x35,0x25,0x36,0x26,0x37,0x38,0x28,0x39,0x29,0x3a};
static const u8 upK[]={0x10,0x02,0x11,0x03,0x12,0x13,0x05,0x14,0x06,0x15,0x07,0x16,0x17,0x09,0x18,0x0a,0x19};
static const u8 hexK[]={0x0a,1,2,3,4,5,6,7,8,9,0x20,0x35,0x33,0x22,0x12,0x23};
static int keyChar(int k,int q){static u8 ie[24];u8 b[8];ie[4]=1;p16(ie+6,k);p16(ie+8,q&~0xd8);if(!KeyBase||MapRawKey(ie,b,8)!=1)return 0;return b[0];}
static int pianoKey(int k){int i,n=0;for(i=0;i<17;i++){if(lowK[i]==k)n=oct*12+i+1;if(upK[i]==k)n=oct*12+12+i+1;}return n>48?48:n;}
/* Live-Aufnahme: Tasten landen auf der naechstgelegenen Zeile der laufenden Wiedergabe, Loslassen beendet die Note */
static int recPos(void){int a;Disable();a=plAbs;if(plTick*2>song.speed)a++;Enable();if(a>=plHi)a=plLo;return a;}
static Cell*recCell(int a,int*late){int t=trk;if(view==2){Part*p;if(sel<0)return 0;p=&song.part[sel];if(a<p->st||a>=p->st+p->len)return 0;edPart=sel;edTrn=p->trn;if(p->tp!=recTp){if(!edOwn(sel))return 0;recTp=p->tp;}return &cells[p->tp][p->off+a-p->st];}
  {Cell*c=editCell(a,t);if(!c)return 0;recTp=song.part[edPart].tp;return c;}}
static void recShow(void){if(view==2){rollAll();drawVals();}else if(view==1)drawLane(trk);else showAll();}
static void recDown(int k,int n){int a=recPos(),i;
  if(view==2&&drumSel()){Part*p=&song.part[sel];if(a<p->st||a>=p->st+p->len)return;if(p->tp!=recTp){if(!edOwn(sel))return;recTp=p->tp;}if(dV(p->trk)==2)ensure2(sel);Disable();drumPut(sel,a-p->st,n,1);if(a!=(int)plAbs){Cell*h=hitAt(p,a-p->st,n);skA=a;skT=p->trk+(dV(p->trk)==2&&h==dCell(p,1,a-p->st));}Enable();dirty=1;recShow();return;}
  {Cell*c=recCell(a,0);if(!c)return;i=insNow();Disable();if(c->fx==3)c->fx=c->par=0;setNote1(c,n,edTrn);c->ins=i;c->vol=nV();if(a!=(int)plAbs){skA=a;skT=trk;}Enable();recKey=k;recA=a;dirty=1;recShow();}}
static void recUp(int k){int a;Cell*c;if(!recOn||k!=recKey)return;recKey=-1;a=recPos();if(a==recA)a++;if(a<recA||a>=song.rows)return;
  if(view==2){Part*p;if(sel<0)return;p=&song.part[sel];if(a>=p->st+p->len)return;}else{int q;findCell(a,trk,&q);if(q<0)return;}
  c=recCell(a,0);if(c&&!c->note){Disable();c->note=NOTEOFF;Enable();recShow();}}
static void advance(void){
  if(view==2){int o=rr;rr=(rr+step)%pLen();if(rr<rX||rr>=rX+EV)rScroll(rr-EV/4);rollAll();volBar(o);drawPos();return;}
  if(!playing){int L=winLen(),o=row;row=(row+step)%L;if(row==o){prLast=-1;showPattern();}else showPattern();drawPos();}else showAll();}
static void macKey(int k){
  int i;u8*m;Ins*q=&ins[curIns];
  if(k==0x4c||k==0x4d){lsSel(&lMac,lMac.sel+(k==0x4c?-1:1));macHelp();return;}
  if(k==0x4e||k==0x4f){mkCol=(mkCol+(k==0x4e?1:7))&7;lsRow(&lMac,lMac.sel);return;}
  if(k==0x42){hearL(oct*12+13,curIns);return;} if(k==0x45){shutTool(MAC);return;}
  for(i=0;i<16;i++)if(hexK[i]==k)break;
  if(i==16&&k!=0x44&&k!=0x46)return;
  if(!q->own){mcpy(mrel[curIns],mkGet(),MSTEPS*4);q->own=1;}
  m=mrel[curIns];{int s=lMac.sel;
  if(k==0x44){if(g32(m+MSTEPS*4-4)){status(TX("The macro is full","Das Makro ist voll"));return;}for(i=MSTEPS*4-1;i>=s*4+4;i--)m[i]=m[i-4];p32(m+s*4,0x04000000);}
  else if(k==0x46){if(mkLen(m)>1){for(i=s*4;i<MSTEPS*4-4;i++)m[i]=m[i+4];p32(m+MSTEPS*4-4,0);}}
  else{u8*c=m+s*4+(mkCol>>1);*c=mkCol&1?(*c&0xf0)|i:(*c&15)|i<<4;if(mkCol<7)mkCol++;}}
  dirty=1;setMacro(curIns);drawMac();if(wn[SND].w)drawSnd();
}
static void key(int w,int k,int q){
  int i,sh=q&3,n=0,ch;Cell*c;List*l=listOf(w);
  if(k==0x7a||k==0x7b){wheel(w,k==0x7a?-1:1,q);return;}
  {static int arm;if(k==0x67)arm=1;else if(k==0x65)arm=2;else if(k==0xe7||k==0xe5){if(arm==(k==0xe7?1:2)&&!wn[POP].w&&!lmb&&!(q&0x8b)){if(k==0xe5)cmd(C_PLAYPAT,0,0);else if(w==MAIN)cmd(C_PLAY,0,0);}arm=0;return;}else arm=0;}        /* rechte Amiga allein = abspielen, sonst Kuerzel */
  if(chCap&&chKey(k))return;
  if(k&0x80){hearUp(k&127);recUp(k&127);return;}if(k==0x67||(recOn&&q&0x200))return;
  if(wn[POP].w){if(k==0x45)popShut();else if(k==0x44||k==0x43)popPick(itHot);else if(k==0x4c||k==0x4d){int o=itHot,d=k==0x4c?itN-1:1;i=o<0?(d==1?-1:0):o;do i=(i+d)%itN;while(it[i].sep);itHot=i;itDrag=0;to(POP);itDraw(o);itDraw(i);to(MAIN);}
    else if((k==0x4e||k==0x4f)&&itMenu>=0)menuOpen((itMenu+(k==0x4e?1:6))%7);return;}
  if(w==ASK&&askWhat==2){if(k==0x44||k==0x43)cmd(C_KEEP,1,0);else if(k==0x45)cmd(C_KEEP,0,0);return;}
  if(w==SMP&&srKey(k,q))return;
  if(w==edWin&&w!=SMP){                                                  /* Eingabefeld */
    if(k==0x44||k==0x43){okWin(w);return;}if(k==0x45){cancelWin(w);return;}n=slen(edB);
    if(k==0x4c||k==0x4d){if(l){lsSel(l,l->sel+(k==0x4c?-1:1));}return;}
    if(k==0x41){if(n)edB[n-1]=0;}else if(k==0x46)edB[0]=0;else{ch=keyChar(k,q);if((ch&127)<32||ch==127||n>=edMax)return;edB[n]=ch;edB[n+1]=0;}
    if(edB==song.name){dirty=1;drawTools();}fieldDraw();return;}
  if(q&0x30&&!(q&0xc8)&&k<0x40&&ci(keyChar(k,0))=='X'){cmd(C_PART,B_SPLIT,0);return;}
  if(q&0xc8&&k<0x44&&k!=0x40){ch=ci(keyChar(k,0));if(w==SND){int c=ch=='X'?E_CUT:ch=='C'?E_COPY:ch=='V'?E_PASTE:ch=='Z'?E_UNDO:ch=='A'?E_ALL:-1;if(c>=0){sedCmd(c);to(MAIN);return;}}switch(ch){case 'N':cmd(C_NEW,0,0);break;case 'O':cmd(C_OPEN,0,0);break;case 'S':cmd(C_SAVE,0,0);break;case 'Q':cmd(C_QUIT,0,0);break;case 'Z':cmd(sh?C_REDO:C_UNDO,0,0);break;case 'Y':cmd(C_REDO,0,0);break;
      case 'X':cmd(C_ED,0,0);break;case 'C':cmd(C_ED,1,0);break;case 'V':cmd(C_ED,2,0);break;case 'D':cmd(C_ED,3,0);break;case 'T':cmd(C_PART,B_SPLIT,0);break;case 'L':cmd(C_SMP,0,0);break;case 'I':cmd(C_LST,0,0);break;case 'E':cmd(C_SND,0,0);break;case 'M':cmd(C_MAC,0,0);break;case 'K':cmd(C_SYN,0,0);break;case 'A':cmd(C_ED,sh?7:6,0);break;}return;}
  if(k==0x65)return;
  if(w==MAC){macKey(k);return;}
  if(l){                                                         /* Listen: Pfeile zappen, Return nimmt */
    if(w==SID&&!synOk()&&(k==0x4c||k==0x4d)){l->pick(0);return;}
    if(k==0x4c||k==0x4d){int o=l->sel;lsSel(l,l->sel+(k==0x4c?-1:1)*(sh?l->rows-1:1));if(o!=l->sel)l->pick(0);return;}
    if(k==0x45){cancelWin(w);return;}
    if(w==SMP){Ent*e=dr[0].n?&dr[0].e[dr[0].x[lSmp.sel]]:0;if(k==0x44||k==0x43){if(e&&e->dir)pickSmp(1);else okWin(SMP);return;}if(k==0x4e||k==0x4f){if(e&&e->dir&&k==0x4e)pickSmp(1);else nextDir(k==0x4e?1:-1);return;}if(k==0x41){cmd(C_PARENT,0,0);return;}if(k==0x40){if(q&0x200)return;if(bakN)hear(25,curIns);else smpWant=1;return;}}
    if(w==SNG){if(k==0x44||k==0x43||k==0x4e){if(dr[1].n&&(k!=0x4e||dr[1].e[dr[1].x[lSng.sel]].dir))openSong();return;}if(k==0x41||k==0x4f){cmd(C_PARENT,1,0);return;}}
    if(w==LST&&(k==0x44||k==0x43)){openTool(SMP);return;}
    if(w==SID){if(k==0x44||k==0x43){okWin(SID);return;}if(k==0x4e||k==0x4f){synGroup(syG+(k==0x4e?1:-1));return;}if(k==0x40){if(!(q&0x200))hear(25,curIns);return;}}
    if((n=pianoKey(k))&&!(q&0x200))hearK(k,n,curIns,0);return;}          /* 0x200 = Tastenwiederholung: ein gehaltener Ton schlaegt nur einmal an */
  if(w==SND){int c=-1;if(k==0x46)c=E_CUT;else if(k==0x40)c=E_PLAY;if(c>=0){sedCmd(c);return;}}
  if(k==0x59&&(view||sh||w==MXW)){cmd(C_MIX,0,0);return;}if(k==0x58&&(view||sh)){cmd(C_INSP,0,0);return;}                 /* F10; im Pattern springt F10 wie in ProTracker, dort Shift F10 */
  if((w==DLY||w==MXW)&&k!=0x45){w=MAIN;to(MAIN);}                          /* beim Einstellen weiterspielen koennen */
  if(w!=MAIN){if(k==0x45)shutTool(w);else if((n=pianoKey(k))&&!(q&0x200))hearK(k,n,curIns,0);return;}
  if(k==0x40){if(sh){cmd(C_REC,0,0);return;}if(playing)cmd(C_STOP,0,0);else{playerQuiet();cmd(C_PLAY,0,0);}return;}        /* wie Cubase: Leertaste = Start/Stopp, Stern = Aufnahme */
  if(k==0x5c){cmd(C_LOOP,0,0);return;}
  if(k==0x5d||keyChar(k,q)=='*'){cmd(C_RECORD,0,0);return;}
  if(k==0x43){cmd(C_PLAY,0,0);return;}if(k==0x0f){cmd(C_STOP,0,0);return;}                                              /* Ziffernblock wie Cubase */
  if(k==0x52){cmd(C_VIEW,0,0);return;}if(k==0x50||k==0x51){cmd(C_OCT,k==0x50?-1:1,0);return;}
  if(k==0x53){cmd(C_VIEW,1,0);return;} if(k==0x54){cmd(C_VIEW,2,0);return;}
  if(k==0x5e){cmd(C_ZOOM,1,0);return;} if(k==0x4a){cmd(C_ZOOM,-1,0);return;}
  if(k>=0x55&&k<=0x59&&view!=1){static const u8 f[]={0,16,32,48,63};if(!playing){if(view==2){rr=f[k-0x55]>=pLen()?pLen()-1:f[k-0x55];rollCur();drawPos();}else{row=f[k-0x55]>=winLen()?winLen()-1:f[k-0x55];showAll();drawPos();}}return;}
  if(!view&&k>=0x4c&&k<=0x4f&&(q&0x30||(sh&&k<0x4e))){if(!playing)bExt(k==0x4c?-1:k==0x4d,k==0x4f?-1:k==0x4e);return;}        /* Block: Shift hoch/runter, Alt + Pfeile */
  if(!view&&bkOn&&(k==0x46||k==0x41)){cmd(C_ED,5,0);return;}if(!view&&bkOn&&k==0x45){bkClr();status("");return;}
  if(k==0x4e&&sh){cmd(C_SEEK,1,0);return;} if(k==0x4f&&sh){cmd(C_SEEK,-1,0);return;}
  /* A, F, 1, 4 und 8 liegen nicht auf der Klaviatur. Im Pattern sind es Hex-Ziffern, deshalb dort nicht */
  if(view&&(k==0x01||k==0x04||k==0x08)){cmd(C_TOOL,k==0x01?0:k==0x04?2:3,0);return;}
  if(view==2&&k==0x20){cmd(C_TOOL,nDr()?0:3,0);return;}
  if(view==2&&k==0x23){cmd(C_SVASK,selCnt()>0,0);return;}
  if(view==2&&selCnt()&&k>=0x4c&&k<=0x4f&&!(q&0x30)){if(k<=0x4d)nNudge(0,(k==0x4c?1:-1)*(sh&&!drumSel()?12:1));else if(q&8)nNudge(k==0x4e?raster:-raster,0);else nStep(k==0x4e?1:-1,sh);return;}      /* wie Cubase: hoch/runter transponiert, Strg+links/rechts schiebt, links/rechts geht zur naechsten Note */
  if(view==2&&selCnt()){if(k==0x46||k==0x41){selDel();return;}if(k==0x45){selClr();selShow();status("");return;}}
  if(k==0x45&&tool&&tool<3){cmd(C_TOOL,view==2?edT:0,0);return;}
  if(view==1){
    if(k>=0x4c&&k<=0x4f){int a=arX;
      if(k>=0x4e&&sel>=0&&(q&8)){pMove(k==0x4e?raster:-raster,0,0,1);return;}   /* Strg+links/rechts: Part schieben */
      {int s=raster<4?4:raster,os=sel>=0?song.part[sel].trk:trk,ot=trk,mu=pCnt()>1;if(k==0x4c&&trk)trk=mst(trk-1);else if(k==0x4d&&trk+(dV(trk)==2?2:1)<NT)trk+=dV(trk)==2?2:1;else if(k==0x4e)curAbs=mn64(curAbs+s,MAXROWS-1);else if(k==0x4f)curAbs=curAbs>s?curAbs-s:0;
      sel=-1;for(i=pfrom[trk];i<pfrom[trk+1];i++){Part*p=&song.part[pidx[i]];if(curAbs>=p->st&&curAbs<p->st+p->len)sel=pidx[i];}
      if(curAbs/ROWS<npos()&&!playing)pos=curAbs/ROWS;arShow(curAbs);if(a!=arX||mu)drawView();else{if(ot!=trk)drawLane(ot);if(os!=trk&&os!=ot)drawLane(os);drawLane(trk);heads();arHead();drawVals();}drawInfo();drawPos();}return;}
    if(k==0x44){openBlock(0);return;}  if(k==0x46||k==0x41){cmd(C_ED,5,0);return;}if(k==0x45&&sel>=0){cmd(C_ED,7,0);return;}
  } else if(view==2){
    if(k==0x4c||k==0x4d){rollMove(k==0x4c?(sh?12:1):(sh?-12:-1));return;}
    if(k==0x4e||k==0x4f){int L=pLen();rr=(rr+(k==0x4e?1:L-1))%L;if(rr<rX||rr>=rX+EV)rScroll(rr-EV/4);rollCur();drawPos();return;}
    if(k==0x42){n=pfrom[NT];if(!n)return;if(playing==2)stopPlay();for(i=0;i<n&&pidx[i]!=sel;)i++;sel=pidx[(i+(sh?n-1:1))%n];trk=song.part[sel].trk;rr=rX=0;rollCenter();drawView();drawInfo();drawPos();return;}
    if(k==0x45){setView(1);return;}
  } else {
    if(k==0x4c){if(!playing)go(row-1);return;} if(k==0x4d){if(!playing)go(row+1);return;}
    if(k==0x4e||k==0x4f){int o=trk;if(k==0x4e){if(++fld>6){fld=0;trk=(trk+1)%NT;}}else if(--fld<0){fld=6;trk=(trk+NT-1)%NT;}if(o!=trk){patHead();drawInfo();}{int s=prLast;prLast=-1;prow(row,PTY+CR*13);prLast=s;}return;}
    if(k==0x42){fld=0;trk=(trk+(sh?NT-1:1))%NT;patHead();drawInfo();{int s=prLast;prLast=-1;prow(row,PTY+CR*13);prLast=s;}return;}
  }
  if(view==2)fld=0;
  if(view==2&&drumSel()){Part*p=&song.part[sel];int v,r;
    if((n=pianoKey(k))){if(q&0x200)return;n-=oct*12+1;if(n>=0&&n<KIT&&song.kit[n].ins){selPad=n;hearK(k,song.kit[n].note,song.kit[n].ins,1);if(recOn&&playing)recDown(k,n);else if(edit){if(!edOwn(sel))return;if(dV(p->trk)==2)ensure2(sel);Disable();drumPut(sel,rr,n,1);Enable();dirty=1;advance();}drumAll();drawVals();}return;}
    if(!edit||(k!=0x46&&k!=0x41&&k!=0x44))return;if(!edOwn(sel))return;Disable();
    if(k==0x46){if(sh)for(v=0;v<2;v++){Cell*q=dCell(p,v,rr);if(q)mset(q,0,sizeof*q);}else drumPut(sel,rr,selPad,0);}
    else if(k==0x44||rr)for(v=0;v<2;v++){Cell*q=dCell(p,v,0);if(!q)continue;if(k==0x41){for(r=rr-1;r<p->len-1;r++)q[r]=q[r+1];mset(&q[p->len-1],0,sizeof*q);}else{for(r=p->len-1;r>rr;r--)q[r]=q[r-1];mset(&q[rr],0,sizeof*q);}}
    Enable();dirty=1;if(k==0x46)advance();else if(k==0x41&&rr)rr--;drumAll();drawVals();drawPos();return;}
  if((!view&&fld==0)||view){
    if((n=pianoKey(k))){if(q&0x200)return;hearK(k,tTn(n),insNow(),0);if(recOn&&playing){recDown(k,n);return;}
      if(edit&&view!=1){if(view==2){if(sel<0||!edOwn(sel))return;c=pCell(rr);edTrn=pTrn();}else if(!(c=editCell(pos*ROWS+row,trk)))return;i=insNow();if(!c->note)c->vol=nV();setNote1(c,n,edTrn);c->ins=i;if(view==2&&rr+raster<pLen()&&noteEnd(rr)>rr+raster)pCell(rr+raster)->note=NOTEOFF;dirty=1;advance();}return;}
  }
  if(view==1||!edit)return;
  if(k!=0x46&&k!=0x41&&k!=0x44){for(i=0;i<16&&hexK[i]!=k;)i++;if(fld?i==16:k!=0x30&&k!=0x00&&k!=0x0d)return;if(fld==4&&i&&i!=3&&i!=4&&i!=10&&i!=12&&i!=14){status(TX("Available effects are 3, 4, A, C and E","Es gibt die Effekte 3, 4, A, C und E"));return;}}      /* Tasten ohne Wirkung sollen keinen Undo-Schritt kosten */
  {int kk;if(view==2){if(sel<0||!edOwn(sel))return;c=pCell(rr);}else{if((k==0x46||k==0x41||k==0x44)&&!findCell(pos*ROWS+row,trk,&kk)&&kk<0)return;if(!(c=editCell(pos*ROWS+row,trk)))return;}}
  if(k==0x46){if(sh)mset(c,0,sizeof*c);else if(fld==0)c->note=c->ins=c->vol=0;else if(fld<3)c->ins=0;else if(fld==3)c->vol=0;else c->fx=c->par=0;dirty=1;advance();return;}
  if(k==0x41||k==0x44){Part*p;int r0,r;if(view==2){edPart=sel;r0=rr;}else r0=pos*ROWS+row-song.part[edPart].st;p=&song.part[edPart];c=&cells[!view&&slave(trk)&&p->tp2!=NONE?p->tp2:p->tp][p->off];
    if(k==0x41){if(!r0)return;for(r=r0-1;r<p->len-1;r++)c[r]=c[r+1];mset(&c[p->len-1],0,sizeof*c);if(view==2)rr--;else if(row)row--;}
    else{for(r=p->len-1;r>r0;r--)c[r]=c[r-1];mset(&c[r0],0,sizeof*c);}
    dirty=1;if(view==2){rollAll();drawVals();}else showAll();drawPos();return;}
  if(fld==0){if(k==0x30||k==0x00||k==0x0d){c->note=NOTEOFF;c->ins=c->vol=0;dirty=1;audition(c);advance();}return;}
  for(i=0;i<16;i++)if(hexK[i]==k)break;if(i==16)return;
  if((fld==1||fld==2)&&insAt(edPart,trk)){status(TX("The part or track has a fixed instrument","Part oder Spur hat ein festes Instrument"));return;}
  switch(fld){case 1:if(i>7)return;c->ins=(c->ins&15)|i<<4;break;case 2:c->ins=(c->ins&0x70)|i;break;case 3:c->vol=i+1;break;
    case 4:if(i&&i!=3&&i!=4&&i!=10&&i!=12&&i!=14){status(TX("Available effects are 3, 4, A, C and E","Es gibt die Effekte 3, 4, A, C und E"));return;}c->fx=i;break;case 5:c->par=(c->par&15)|i<<4;break;case 6:c->par=(c->par&240)|i;break;}
  dirty=1;advance();
}
