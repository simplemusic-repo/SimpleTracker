/* ---------- Werkzeuge, die Spuren und Samples umbauen ----------
   Breites Stereo, Ping-Pong-Delay, Arpeggio, zwei Spuren in ein Sample, Loop auf Drum-Pads. Alles wird zu normalen Noten,
   Parts und Samples, beim Abspielen kostet es deshalb nichts extra. */
static char tlB[240];
/* ---- zweite Spur auf der anderen Seite, mit denselben Part-Inhalten ---- */
static int pairFind(int t,int*mv){int u,w,s=sideOf(t);*mv=-1;for(u=0;u<NT;u++)if(u!=t&&trkFree(u)&&sideOf(u)!=s)return u;
  for(u=0;u<NT&&!trkFree(u);)u++;if(u==NT)return -1;
  if(NT==4)for(w=0;w<4;w++)if(sideOf(w)!=s&&w!=t){*mv=w;return u;}                 /* freie Spur liegt auf derselben Seite: mit einer anderen tauschen */
  return -2;}
/* Part k als verknuepfte Kopie von i */
static int grpNew(void);
static void lkTo(int k,int i){if(!song.part[i].grp)song.part[i].grp=grpNew();song.part[k].grp=song.part[i].grp;}
static void pairTrk(int t,int ping){int i,k,n=0,u,mv,np=song.np,T=0,det=0,v=50;char*p=tlB;Dly d;
  t=mst(t);if(song.drum[t]){status(TX("This works on normal tracks, not on a drum track","Das geht mit normalen Spuren, nicht mit einer Drumspur"));return;}
  for(i=0;i<np;i++)n+=song.part[i].trk==t;if(!n){status(TX("This track has no parts yet","Auf dieser Spur liegt noch kein Part"));return;}
  u=pairFind(t,&mv);if(u==-1){addTrack();return;}
  if(u==-2){status(sideOf(t)?TX("This needs a free track on the left, but only tracks 2 and 3 are on the right here. Move a part track to free one","Das braucht eine freie Spur auf der linken Seite. Rechts liegen hier nur Spur 2 und 3. Bitte links eine Spur frei machen"):
      TX("This needs a free track on the right. With 7 or 8 tracks only tracks 2 and 3 play there: drag the parts of one of them to a free track","Das braucht eine freie Spur rechts. Mit 7 oder 8 Spuren spielen dort nur Spur 2 und 3: Zieh die Parts einer der beiden auf eine freie Spur"));return;}
  if(np+n>NPART){status(TX("Too many parts","Zu viele Parts"));return;}
  d=song.dly[t];if(ping){if(!d.time){d.time=4;d.vol=50;d.rep=3;}T=d.time;v=d.vol;if(T>16){status(TX("The delay time is too long for this, at most 1/1","Die Delay-Zeit ist dafür zu lang, höchstens 1/1"));return;}if(d.rep<2)d.rep=2;}
  pushUndo();Disable();if(mv>=0){u8 x=song.ch[u];song.ch[u]=song.ch[mv];song.ch[mv]=x;chQuiet();}
  for(i=0;i<np;i++){Part q=song.part[i];int st=q.st+T,len=q.len;if(q.trk!=t)continue;if(st+len>song.rows)len=(int)song.rows-st;if(len<1)continue;k=addPart(st,len,q.off,u,q.tp,q.trn);if(k>=0){likePart(k,&q);lkTo(k,i);}}
  song.tins[u]=song.tins[t];song.ttrn[u]=song.ttrn[t];song.toff[u]=song.toff[t];song.pump[u]=song.pump[t];song.tflt[u]=song.tflt[t];song.tfx[u]=song.tfx[t];song.mix[u]=song.mix[t];song.dly[u]=d;
  if(ping){Dly*a=&song.dly[t],*b=&song.dly[u];int w=clampi((v*v+50)/100,10,90);a->on=1;a->time=2*T;a->vol=w;a->rep=d.rep/2;*b=*a;b->rep=(d.rep-1)/2;if(!b->rep){b->rep=1;b->on=0;}song.mix[u]=(song.mix[t]*v+50)/100;}
  else if(!song.tfx[t]){song.tfx[u]=7;det=1;}
  partsChanged();Enable();dirty=1;
  if(song.tflt[u]||song.tfx[u]){mxBad[u]=0;if(mxFlt(u,0,0)){mxBad[u]=1;if(det){song.tfx[u]=0;mxBad[u]=0;det=0;}}}
  if(!ping&&!det){int m=song.speed-1;song.toff[u]=clampi(song.toff[t]+1,-m,m);}
  drawView();drawInfo();mxDraw();
  p=add(p,TX("Track ","Spur "));p=add(p,num(u+1));if(ping)p=add(p,TX(" plays the echoes on the other side"," spielt die Echos auf der anderen Seite"));else p=add(p,det?TX(" plays the same on the other side, slightly detuned"," spielt dasselbe auf der anderen Seite, leicht verstimmt"):TX(" plays the same on the other side, slightly later"," spielt dasselbe auf der anderen Seite, etwas später"));
  if(mv>=0){p=add(p,TX(". Track ",". Spur "));p=add(p,num(mv+1));p=add(p,TX(" changed sides for this"," hat dafür die Seite gewechselt"));}
  add(p,TX(". Changes to the notes apply to both",". Änderungen an den Noten gelten für beide"));status(tlB);}
/* ---- Arpeggio: gewaehlte Akkord-Noten werden eine Folge einzelner Noten im Abstand des Rasters ---- */
static void selArp(int how){int r,n=0,m=0;Part*p;if(!selCnt()||drumSel())return;p=&song.part[sel];
  for(r=0;r<pLen();r++)if(sM[r]&1){Cell*c=sCell(r,0);if(!c)continue;n++;if(vB[c->ins]&&rec[vT[c->ins]].c)m++;}
  if(!m){status(TX("Give the notes a chord first: right-click, Chord...","Gib den Noten erst einen Akkord: Rechtsklick, Akkord..."));return;}
  if(!edOwn(sel))return;
  for(r=0;r<pLen();r++)if(sM[r]&1){static u8 to[50];Cell*c=sCell(r,0),o;const Rec*q;u32 k;int i,cnt=0,e,s,a,id,b;if(!c||!vB[c->ins]||!(q=&rec[vT[c->ins]])->c)continue;o=*c;b=vB[o.ins];
      k=chMask(q->c);for(i=0;i<25;i++)if(k>>i&1&&(how!=3||i<12))to[cnt++]=i;
      if(how==3){m=cnt;for(i=0;i<m;i++)to[cnt++]=to[i]+12;}if(how==2)for(i=cnt-2,m=cnt;i>0;i--)to[m++]=to[i],cnt=m;
      if(how==1)for(i=0;i<cnt/2;i++){u8 x=to[i];to[i]=to[cnt-1-i];to[cnt-1-i]=x;}
      id=recGet(q->f,q->x,0,1);a=id>0?varMake(b,id):b;if(!a)a=b;
      e=noteEnd(r);s=raster;if(s>=e-r)s=(e-r)/cnt;if(s<1)s=1;
      Disable();for(i=0;r+i*s<e;i++){Cell*z=pCell(r+i*s);if(i){if(z->note)break;z->vol=o.vol;sM[r+i*s]|=1;}z->note=trBy(o.note,to[i%cnt]);z->ins=a;}Enable();
      r=e-1;}
  dirty=1;selShow();status(TX("Arpeggio written. The grid sets its speed","Arpeggio geschrieben. Das Raster bestimmt das Tempo"));}
/* ---- zwei Spuren in eine: gleichzeitige Anschlaege werden ein gemeinsames Sample ---- */
#define MGN 16
static struct {Cell a,b;u8 s;} mgC[MGN]; static int mgN,mgU,mgT;
static int mgSame(const Cell*x,const Cell*y){return x->note==y->note&&x->ins==y->ins&&(x->vol?x->vol:16)==(y->vol?y->vol:16);}
static int mgFind(const Cell*a,const Cell*b,int mk){int i;for(i=0;i<mgN;i++)if(mgSame(&mgC[i].a,a)&&mgSame(&mgC[i].b,b))return i;if(!mk)return -1;if(mgN<MGN){mgC[mgN].a=*a;mgC[mgN].b=*b;mgC[mgN].s=0;}return mgN++;}
static const char*mgBad(int i){const Ins*q=&ins[i];return i>=NINS||!q->len||!q->data?TX("has no sample","hat kein Sample"):q->ll?TX("has a loop and never ends by itself","hat eine Schleife und hört nie von selbst auf"):q->pool?TX("comes from a foreign TFMX song","stammt aus einem fremden TFMX-Song"):q->own?TX("uses a custom macro","nutzt ein eigenes Makro"):0;}
static int mgPer(const Cell*c){int n=c->note-1+ins[c->ins].trans;while(n>47)n-=12;return n<-13?-13:n;}        /* wie n2p: ueber B-4 geht es nicht hoeher */
static u32 mgRate(int d){int k=d/12,i=d%12;return i?((u32)semi[12-i]<<4)>>(k+1):65536>>k;}             /* 65536 * 2^(-d/12) */
/* Lautstaerke 0..64*64 an Stelle i des Samples, tk = Werte je 1/50 s */
static int mgEnv(const int*e,u32 i,int tk){int t=i/tk,f=(i%tk)*64/tk,x=t*64+f;if(x<e[0]*64)return 64*x/e[0];x-=e[0]*64;if(e[1]&&x<e[1]*64)return 4096-(64-e[2])*x/e[1];return e[2]*64;}
static int mgMake(int k,int va,int vb){const Cell*a=&mgC[k].a,*b=&mgC[k].b,*c;int pa=mgPer(a),pb=mgPer(b),d,ea[4],eb[4],ga,gb,tka,tkb,s,pk=1,vol,x;u32 N,i,rt,j=0,f=0,la,lb;s16*w;s8*o;const Ins*A,*B;
  if(pb>pa){c=a;a=b;b=c;x=pa;pa=pb;pb=x;x=va;va=vb;vb=x;}                    /* a bestimmt die Abspielrate, die hoehere */
  A=&ins[a->ins];B=&ins[b->ins];la=A->len;lb=B->len;d=pa-pb;rt=mgRate(d);tka=70937/n2p(pa);tkb=70937/n2p(pb);
  N=lb;for(i=d;i>=12;i-=12)N*=2;N=N/8192*semi[i]*2+(N%8192)*semi[i]/4096;if(la>N)N=la;N=(N+1)&~1;if(N>131070)N=131070;
  ga=A->vol*(a->vol?a->vol:16)*va/1024;gb=B->vol*(b->vol?b->vol:16)*vb/1024;envOf(A,ea);envOf(B,eb);
  w=wkBuf(N);if(!w)return 0;
  for(i=0;i<N;i++){s32 y=0;if(i<la)y=A->data[i]*(ga*mgEnv(ea,i,tka)>>6);if(j<lb){int u=B->data[j],v=j+1<lb?B->data[j+1]:0;y+=(u+((v-u)*(int)(f>>8)>>8))*(gb*mgEnv(eb,j,tkb)>>6);f+=rt;j+=f>>16;f&=0xffff;}
    y>>=7;x=y<0?-y:y;if(x>pk)pk=x;w[i]=y;}                                   /* +-127*64*64/128 = 8128 je Stimme */
  /* bis 127*32 = eine volle Stimme ohne Verlust, darueber sanft begrenzen */
  x=pk;if(x>4064)x=4064+(x-4064)/2;vol=x>=4064?64:(x*2+126)/127;if(vol<1)vol=1;if(x<4064)x=vol*127/2;if(x<1)x=1;
  s=freeIns();if(!s){FreeMem(w,N*2);return 0;}
  o=(s8*)AllocMem(N,CHIP);if(!o){noChip(N);FreeMem(w,N*2);return 0;}
  for(i=0;i<N;i++){int y=w[i]*127/x;o[i]=y>127?127:y<-127?-127:y;}FreeMem(w,N*2);
  {Ins q=*A;char*n=q.name;int l;q.data=0;q.len=q.ls=q.ll=0;q.vol=vol;q.env=q.atk=q.dcy=q.rls=q.decS=q.decT=q.rel=q.own=q.pool=0;q.sus=64;q.vDel=q.vSpd=q.vDep=0;l=slen(ins[bI(mgC[k].a.ins)].name);if(l>9)l=9;mset(n,0,22);mcpy(n,ins[bI(mgC[k].a.ins)].name,l);n[l++]='+';mcpy(n+l,ins[bI(mgC[k].b.ins)].name,mn64(slen(ins[bI(mgC[k].b.ins)].name),21-l));
    Disable();ins[s]=q;Enable();edPut(s,o,N,0,0);}
  mgC[k].s=s;mgC[k].a=*a;return s;}
static void mgName(char*b,const Cell*c){char n[4];note3(c->note,n);b=add(b,insName(c->ins));b=add(b," ");add(b,n);}
static void mgGo(int t,int u){int a,i,k,r,np,n=0,m=0,drm=song.drum[t]==2&&u==t+1,va,vb,fa,last=0;char*p=tlB;const char*bad=0;Cell x,y;static u8 nt[MAXROWS/ROWS];
  if(!drm&&(song.drum[t]||song.drum[u])){status(TX("A drum track and a normal track cannot be merged","Eine Drumspur und eine normale Spur lassen sich nicht verbinden"));return;}
  mgN=0;va=song.mix[t];vb=song.mix[u];if(drm)vb=va;fa=va>vb?va:vb;if(!fa)fa=64;va=va*64/fa;vb=vb*64/fa;mset(nt,0,sizeof nt);
  for(a=0;a<song.rows;a++){int h1,h2;cellAt(a,t,&x);cellAt(a,u,&y);h1=isHit(&x);h2=isHit(&y);if(cellFull(&x)||cellFull(&y))nt[a/ROWS]=1;if(h2)m++;if(!h1||!h2)continue;n++;
    if(!bad){if((bad=mgBad(x.ins)))k=x.ins;else if((bad=mgBad(y.ins)))k=y.ins;if(bad){p=add(p,insName(k));p=add(p," ");p=add(p,bad);add(p,TX(", so it cannot become part of a joint sample",", deshalb geht kein gemeinsames Sample"));}}
    mgFind(&x,&y,1);}
  if(!m){status(TX("The other track has no notes","Auf der anderen Spur sind keine Noten"));return;}if(bad){status(tlB);return;}
  if(mgN>MGN){p=tlB;p=add(p,num(mgN));p=add(p,TX(" different combinations of sound, pitch and volume. At most 16 are possible, since each needs its own sample. Use fewer different volumes or pitches"," verschiedene Kombinationen aus Klang, Tonhöhe und Lautstärke. Höchstens 16 gehen, jede braucht ein eigenes Sample. Nimm weniger verschiedene Lautstärken oder Tonhöhen"));status(tlB);return;}
  if(drm){for(k=i=0;i<KIT;i++)k+=!song.kit[i].ins;if(mgN>k){p=tlB;p=add(p,num(mgN));p=add(p,TX(" new drum samples are needed, but the drum editor has only "," neue Drum-Samples sind nötig, im Drum-Editor sind aber nur "));p=add(p,num(k));add(p,TX(" free rows. Clear some rows first"," Zeilen frei. Bitte erst Zeilen leeren"));status(tlB);return;}}
  for(i=k=0;i<MAXROWS/ROWS;i++)k+=nt[i];for(i=r=0;i<NTP;i++)r+=!tpUsed(i);if(k>r){status(TX("No free parts left","Keine freien Parts mehr"));return;}
  p=tlB;p=add(p,TX("Merge track ","Spur "));p=add(p,num(u+1));p=add(p,TX(" into track "," in Spur "));p=add(p,num(t+1));p=add(p,TX("?\n","  einrechnen?\n"));p=add(p,num(n));p=add(p,TX(" hits at the same time become "," gleichzeitige Anschläge werden "));p=add(p,num(mgN));p=add(p,TX(" joint samples.\nA sound still ringing is cut off by the next note.\nThis cannot be undone."," gemeinsame Samples.\nKlingt ein Ton noch, schneidet die nächste Note ihn ab.\nDas lässt sich nicht zurücknehmen."));
  if(!yes(tlB,TX("Merge|Cancel","Verbinden|Abbrechen")))return;
  stopPlay();status(TX("Calculating the samples...","Rechne die Samples..."));
  for(k=0;k<mgN;k++){Cell ka=mgC[k].a;if(!mgMake(k,va,vb)){for(i=0;i<k;i++)freeSample(mgC[i].s);syncWins();return;}mgC[k].b.pad=mgC[k].a.note;mgC[k].a=ka;}             /* pad = Note, mit der das neue Sample spielt */
  /* neue Parts zu je 64 Zeilen; gleiche teilen sich den Inhalt */
  np=song.np;nUndo=nRedo=0;
  for(i=0;i*ROWS<song.rows;i++){int tp;if(!nt[i])continue;tp=newTp();if(tp==NONE)break;mset(cells[tp],0,sizeof cells[tp]);tpHold=tp;
    for(r=0;r<ROWS;r++){Cell*z=&cells[tp][r];int h1,h2;a=i*ROWS+r;if(a>=song.rows)break;cellAt(a,t,&x);cellAt(a,u,&y);h1=isHit(&x);h2=isHit(&y);*z=x;
      if(h1&&h2){k=mgFind(&x,&y,0);z->note=mgC[k].b.pad;z->ins=mgC[k].s;z->vol=0;last=3;if(!z->fx&&!z->par){z->fx=y.fx;z->par=y.par;}}
      else if(h2){*z=y;last=2;}else if(h1)last=1;else{z->note=0;if((x.note==NOTEOFF&&last==1)||(y.note==NOTEOFF&&last==2))z->note=NOTEOFF;if(!z->fx&&!z->par){z->fx=y.fx;z->par=y.par;}}
      if(h1!=h2){k=h1?va:vb;if(k<64){int v=((z->vol?z->vol:16)*k+32)/64;z->vol=v<1?1:v>=16?0:v;}}if(!z->note)z->ins=z->vol=0;z->pad=0;}
    for(k=np;k<song.np;k++){const u8*g=(const u8*)cells[song.part[k].tp],*h=(const u8*)cells[tp];int w=sizeof cells[0];while(w&&*g==*h){g++;h++;w--;}if(!w)break;}
    if(k<song.np){mset(cells[tp],0,sizeof cells[tp]);tp=song.part[k].tp;}tpHold=-1;
    r=mn64(ROWS,song.rows-i*ROWS);Disable();k=addPart(i*ROWS,r,0,t,tp,0);Enable();if(k<0)break;{int j;for(j=0;j<np;j++)if(song.part[j].trk==t&&song.part[j].st<=i*ROWS&&song.part[j].st+song.part[j].len>i*ROWS)mcpy(song.part[k].name,song.part[j].name,PNAME);}}
  tpHold=-1;Disable();for(i=np-1;i>=0;i--)if(song.part[i].trk==t||song.part[i].trk==u)delPart(i);
  song.tins[t]=song.tins[u]=0;song.ttrn[t]=song.ttrn[u]=0;song.tflt[t]=song.tflt[u]=song.tfx[t]=song.tfx[u]=0;song.dly[t].on=song.dly[u].on=0;song.mix[t]=fa;song.mix[u]=64;song.pump[u].src=0;song.toff[u]=0;sel=-1;partsChanged();Enable();
  if(drm){song.drum[t]=1;for(k=0;k<mgN;k++)addPad(mgC[k].s,mgC[k].b.pad);}
  trk=t;dirty=1;Disable();apply(-1,0);if(view!=1)setView(1);drawView();drawInfo();mxDraw();syncWins();memRead();
  p=tlB;p=add(p,num(mgN));p=add(p,TX(" samples calculated, track "," Samples gerechnet, Spur "));p=add(p,num(u+1));p=add(p,TX(" is free. Chip RAM free: "," ist frei. Chip-RAM frei: "));p=add(p,num(memF[0]>>10));add(p," KB");status(tlB);}
static void mgMenu(void){static char l[TRACKS][40];int u,n=0,t=mst(trk);if(song.drum[t]==2){mgGo(t,t+1);return;}if(song.drum[t]){status(TX("This drum track already uses one track only","Diese Drumspur braucht schon nur eine Spur"));return;}
  popShut();for(u=0;u<NT;u++)if(u!=t&&!trkFree(u)&&!song.drum[u]&&!slave(u)){u8 i;char*p=l[u];p=add(p,TX("With track ","Mit Spur "));p=add(p,num(u+1));p=add(p,"  ");if(trkIns(u,&i,1))add(p,insName(i));item(l[u],C_MERGE,u,0);n++;}
  if(!n){status(TX("There is no second track with notes to merge","Es gibt keine zweite Spur mit Noten zum Verbinden"));return;}popOpen(INW+60,scrY()-10,170);}
/* ---- Loop zerschneiden und auf freie Drum-Pads legen ---- */
static int slP[17];
/* Anschlaege suchen: Stellen, an denen es deutlich lauter wird als kurz davor */
static int slHits(const s8*d,u32 a,u32 n){int W=n/400,i,k,c=1,mx=1,lst=0,q[4]={0,0,0,0};static u16 e[401];if(W<32)W=32;k=n/W;if(k>400)k=400;
  for(i=0;i<k;i++){s32 s=0;int j;const s8*x=d+a+i*W;for(j=0;j<W;j++)s+=x[j]<0?-x[j]:x[j];e[i]=s*8/W;if(e[i]>mx)mx=e[i];}
  slP[0]=0;for(i=1;i<k&&c<16;i++){int m;q[i&3]=e[i-1];m=(q[0]+q[1]+q[2]+q[3])/4;if(i<4)m=e[i-1];if(e[i]*10>m*16&&e[i]*8>mx&&(i-lst)*W*40>(int)n){int b=i;if(i>1&&e[i-1]*10>e[i-2]*13)b--;lst=i;slP[c++]=b*W;}}
  slP[c]=n;return c;}
static void slGo(int cnt){Ins*q=&ins[curIns];u32 a=eA,b=eB,n;int i,k,fr=0,fi=0;char*p=tlB;if(!q->len||!q->data||q->pool){status(q->pool?TX("Samples from a foreign song's pool cannot be edited","Samples aus dem Pool eines fremden Songs lassen sich nicht bearbeiten"):TX("This instrument has no sample yet","Dieses Instrument hat noch kein Sample"));return;}
  if(b<=a){a=0;b=q->len;}n=b-a;if(n<1024){status(TX("This sample is too short to slice","Dieses Sample ist zu kurz zum Zerschneiden"));return;}if(bakN==curIns)smpKeep(1);
  if(cnt)for(i=0;i<=cnt;i++)slP[i]=n/cnt*i+n%cnt*i/cnt;else{cnt=slHits(q->data,a,n);if(cnt<2){status(TX("No separate hits found. Choose 4, 8 or 16 equal parts","Keine einzelnen Anschläge gefunden. Nimm 4, 8 oder 16 gleiche Teile"));return;}}
  for(i=0;i<KIT;i++)fr+=!song.kit[i].ins;for(i=1;i<NINS;i++)fi+=!ins[i].len&&!ins[i].own&&!vB[i]&&!sid[i].on;
  if(fr<cnt||fi<cnt){p=add(p,num(cnt));p=add(p,TX(" parts need "," Teile brauchen "));p=add(p,num(cnt));p=add(p,fr<cnt?TX(" free rows in the drum editor, there are only "," freie Zeilen im Drum-Editor, es sind aber nur "):TX(" free instruments, there are only "," freie Instrumente, es sind aber nur "));p=add(p,num(fr<cnt?fr:fi));add(p,TX(". Choose fewer parts or clear some",". Nimm weniger Teile oder leere welche"));status(tlB);return;}
  memRead();if(memF[0]<n){noChip(n);return;}
  for(k=i=0;i<cnt;i++){u32 x=a+(slP[i]&~1),m=a+(slP[i+1]&~1)-x;int s;s8*d;Ins z=*q;if(m<2)continue;s=freeIns();if(!s)break;d=(s8*)AllocMem(m,CHIP);if(!d){noChip(m);break;}mcpy(d,q->data+x,m);{u32 f=m<64?m:32,j;for(j=0;j<f;j++)d[m-1-j]=d[m-1-j]*(int)j/(int)f;}      /* Ende kurz ausblenden, sonst knackt es */
      z.data=0;z.len=z.ls=z.ll=0;z.own=z.pool=0;z.env=0;z.decS=z.decT=z.rel=0;{int l=slen(q->name);if(l>17)l=17;mset(z.name,0,22);mcpy(z.name,q->name,l);z.name[l++]=' ';add(z.name+l,num(i+1));}
      Disable();ins[s]=z;Enable();edPut(s,d,m,0,0);addPad(s,25);k++;}
  dirty=1;syncWins();if(view==2&&drumSel())drumAll();else if(view==1)heads();p=tlB;p=add(p,num(k));p=add(p,TX(" parts are on the rows of the drum editor"," Teile liegen auf den Zeilen des Drum-Editors"));for(i=0;i<NT&&!song.drum[i];)i++;if(i==NT)add(p,TX(". To play them, make a drum track: Instrument > Drum track",". Zum Spielen eine Drumspur anlegen: Instrument > Drumspur"));status(tlB);}
static void slMenu(void){popShut();item(TX("At the hits (automatic)","An den Anschlägen (automatisch)"),C_SLICE,0,0);item(0,0,0,0);item(TX("4 equal parts","4 gleiche Teile"),C_SLICE,4,0);item(TX("8 equal parts","8 gleiche Teile"),C_SLICE,8,0);item(TX("16 equal parts","16 gleiche Teile"),C_SLICE,16,0);popOpen(scrX()-20,scrY()-20,170);}
