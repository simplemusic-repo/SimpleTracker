/* ---------- Varianten eines Klangs: Filter, Chorus, Verzerrer, Hall, Akkord ----------
   Der Amiga kann nichts davon beim Abspielen. Deshalb bekommt die Note ein eigenes Instrument mit fertig gerechnetem Sample
   (vB = Vorlage, vT = Rezept in rec[]). So klingt der Song in jedem MOD- und TFMX-Player gleich und kostet keine Rechenzeit. */
#define NFT 6
static const char*const ftN[NFT]={T2("No filter","Kein Filter"),T2("Low-pass light","Tiefpass leicht"),T2("Low-pass medium","Tiefpass mittel"),T2("Low-pass strong","Tiefpass stark"),T2("High-pass light","Hochpass leicht"),T2("High-pass strong","Hochpass stark")};
static const char*const ftS[NFT]={""," LP1"," LP2"," LP3"," HP1"," HP2"};
static const char*const fxN[NFX]={T2("No effect","Kein Effekt"),T2("Chorus light","Chorus leicht"),T2("Chorus strong","Chorus stark"),T2("Distortion light","Verzerrer leicht"),T2("Distortion strong","Verzerrer stark"),T2("Reverb small room","Hall kleiner Raum"),T2("Reverb large hall","Hall großer Saal"),T2("Slightly detuned","Leicht verstimmt")};
static const char*const fxS[NFX]={""," Cho"," Ch2"," Dst"," Ds2"," Rev"," Rv2"," Det"};
static const char*const chN[NCHD]={T2("No chord","Kein Akkord"),T2("Major","Dur"),T2("Minor","Moll"),T2("Major 7 (dominant)","Dur 7 (Dominante)"),T2("Minor 7","Moll 7"),T2("Major 7 (maj7)","Dur maj7"),"Sus 4",T2("Diminished","Vermindert"),T2("Fifth","Quinte"),T2("Octave","Oktave")};
static const char*const chS[NCHD]={""," Maj"," Min"," 7"," m7"," M7"," sus"," dim"," 5th"," Oct"};
static const u8 ftA[NFT]={0,150,84,42,36,90};
/* p = 0 nur Spitze messen, sonst schreiben (g = Verstaerkung, 256 = 1) */
static int fltRun(const s8*s,s8*d,u32 n,u32 ls,u32 ll,int ty,int g){s32 a=ftA[ty],l1=0,l2=0,x,o;int pk=1,hp=ty>3,v;u32 k=0,e=ll?ls+ll:n;int r=ll?1:0;
  for(;;){
    for(;k<e;k++){x=s[k]<<7;l1+=((x-l1)*a)>>8;if(hp){x-=l1;l2+=((x-l2)*a)>>8;o=x-l2;}else{l2+=((l1-l2)*a)>>8;o=l2;}
      if(d){v=(o*g)>>15;d[k]=v>127?127:v<-127?-127:v;}else{if(o<0)o=-o;if(o>pk)pk=o;}}
    if(!r--)break;k=ls;}                                   /* Schleife ein zweites Mal, damit Ende und Anfang zusammenpassen */
  if(d)for(k=e;k<n;k++)d[k]=0;
  return pk;}
/* ---- Rechenwerk auf 16 Bit: b = Puffer, n/ls/ll werden angepasst ---- */
typedef struct {s16*b;u32 n,ls,ll,cap;} Wk;
/* cnt Stimmen mit Verhaeltnis rt (16.16) uebereinander */
static void wkVoices(const Wk*s,s16*d,u32 N,const u32*rt,const u8*amp,int cnt){int k;u32 t,e=s->ll?s->ls+s->ll:s->n;for(t=0;t<N;t++)d[t]=0;
  for(k=0;k<cnt;k++){u32 i=0,f=0,si=rt[k]>>16,sf=rt[k]&0xffff;int a=amp[k];const s16*x=s->b;
    for(t=0;t<N;t++){int u,v;if(i>=e){if(!s->ll)break;i-=s->ll;}u=x[i];v=i+1<e?x[i+1]:s->ll?x[s->ls]:0;d[t]+=((u+((v-u)*(int)(f>>2)>>14))*a)>>6;f+=sf;i+=si+(f>>16);f&=0xffff;}}}
/* Laenge einer Schleife suchen, in die alle Stimmen ganze Schwingungen machen. cy = Verhaeltnisse in 1/4096, det = Verstimmung um ganze Schwingungen (Chorus) */
static int wkFit(int P,const u16*cy,int cnt,int lo,int hi){int m,best=0,be=1<<30,a=(lo*256+P-1)/P,b=hi*256/P;if(a<2)a=2;if(b<a)b=a;
  for(m=a;m<=b;m++){int k,e=0;for(k=1;k<cnt;k++){int q=m*cy[k]&4095,r;if(q>2048)q=4096-q;r=q*64/m;if(r>e)e=r;}e+=m/2;if(e<be){be=e;best=m;}}return best;}
static u32 wkRat(int cyc,int P,int L){u32 q=(u32)cyc*P;return (q/L<<8)+(q%L<<8)/L;}
static s16*wkBuf(u32 n){s16*p=(s16*)AllocMem(n*2,ANY);if(!p)status(TX("Not enough memory to calculate this sound","Zu wenig Speicher, um diesen Klang zu rechnen"));return p;}
/* Akkord (mask: Bit i = Halbton i, 0 = Grundton) oder Chorus (det 1/2) */
static int wkMulti(Wk*w,u32 mask,int det,int P){u16 cy[8];u8 am[8];u32 rt[8];int cnt=0,i;u32 N=w->n;s16*d;
  if(det){cnt=3;if(P>110000)P=0;                                /* Arpeggio: die Schleife bleibt, wie sie ist */
    for(i=0;i<3;i++){cy[i]=4096;am[i]=i?44:56;}}else for(i=0;i<25&&cnt<6;i++)if(mask>>i&1){cy[cnt]=semi[i%12]<<(i/12);am[cnt++]=64;}
  if(!det)for(i=0;i<cnt;i++)am[i]=cnt>4?20:cnt>3?26:cnt>2?32:42;
  if(w->ll){u32 L,F,A,t;int m;
    if(P){m=det?clampi((det==1?11000:5200)*256/P,40,240):wkFit(P,cy,cnt,w->ll<2500?2048:w->ll<5000?w->ll:5000,9000);L=((u32)m*P+256)>>8;L&=~1;for(i=0;i<cnt;i++)rt[i]=wkRat(det?m+(i==1)-(i==2):(m*cy[i]+2048)>>12,P,L);}
    else{L=w->ll;while(L<3000)L*=2;L&=~1;for(i=0;i<cnt;i++)rt[i]=det?65536+(i==1?500:i==2?-500:0)*det:(u32)cy[i]<<4;}
    F=L/3>1200?1200:L/3;A=w->ls>F?w->ls:F;A=(A+1)&~1;N=A+L;d=wkBuf(N);if(!d)return 0;wkVoices(w,d,N,rt,am,cnt);
    for(t=0;t<F;t++){int a=d[N-F+t],b=d[A-F+t];d[N-F+t]=a+(b-a)*(int)t/(int)F;}                  /* Ende in den Anfang ueberblenden */
    FreeMem(w->b,w->cap*2);w->b=d;w->n=w->cap=N;w->ls=A;w->ll=L;return 1;}
  for(i=0;i<cnt;i++)rt[i]=det?65536+(i==1?330:i==2?-330:0)*det:(u32)cy[i]<<4;
  d=wkBuf(N);if(!d)return 0;wkVoices(w,d,N,rt,am,cnt);FreeMem(w->b,w->cap*2);w->b=d;w->cap=N;return 1;}
static int wkPeak(const Wk*w){u32 i;int p=1,v;for(i=0;i<w->n;i++){v=w->b[i];if(v<0)v=-v;if(v>p)p=v;}return p;}
static void wkDist(Wk*w,int hard){int pk=wkPeak(w),g=4096*64/pk*(hard?9:3),t,v;u32 i;for(i=0;i<w->n;i++){v=w->b[i]*g>>6;if(v>4096)v=4096;if(v<-4096)v=-4096;t=v*v>>12;w->b[i]=v*(12288-t)>>13;}}
/* vier Kammfilter und ein Allpass; ohne Schleife wird Platz fuer den Nachhall angehaengt */
static int wkReverb(Wk*w,int big){static const u16 q[2][5]={{211,271,331,389,113},{401,509,613,719,167}};static s16 c[4][720],ap[170];int p[5],k,r,fb=big?53:45,mix=big?30:26,x,y;u32 i,n=w->n,N=n,e;s16*d;
  if(!w->ll){N=n+(big?7000:2600);if(N>120000)N=120000;N&=~1;if(N<n)N=n;}
  if(N>w->cap){d=wkBuf(N);if(!d)return 0;for(i=0;i<n;i++)d[i]=w->b[i];for(;i<N;i++)d[i]=0;FreeMem(w->b,w->cap*2);w->b=d;w->cap=N;}
  else for(i=n;i<N;i++)w->b[i]=0;
  d=wkBuf(N);if(!d)return 0;mset(c,0,sizeof c);mset(ap,0,sizeof ap);for(k=0;k<5;k++)p[k]=0;e=w->ll?w->ls+w->ll:N;r=w->ll?3:0;i=0;
  for(;;){for(;i<e;i++){int s=0;x=w->b[i];for(k=0;k<4;k++){int v=c[k][p[k]];s+=v;v=(x>>1)+(v*fb>>6);c[k][p[k]]=v>32000?32000:v<-32000?-32000:v;if(++p[k]>=q[big][k])p[k]=0;}
      s>>=1;y=ap[p[4]];{int v=s+(y>>1);v=v>32000?32000:v<-32000?-32000:v;ap[p[4]]=v;s=y-(v>>1);}if(++p[4]>=q[big][4])p[4]=0;y=x+(s*mix>>5);d[i]=y>32000?32000:y<-32000?-32000:y;}
    if(!r--)break;i=w->ls;}                              /* Schleife mehrmals, bis der Hall eingeschwungen ist */
  if(!w->ll){u32 t=N-n;for(i=0;i<t;i++)if(i>t/2)d[n+i]=d[n+i]*(int)(t-i)/(int)(t-t/2);}else for(i=e;i<N;i++)d[i]=0;
  FreeMem(w->b,w->cap*2);w->b=d;w->cap=w->n=N;return 1;}
static u32 chMask(int c){if(c<NCHD)return chM[c];c-=32;return c>=0&&c<NOWN?1|(u32)(song.chd[c][0]<<16|song.chd[c][1]<<8|song.chd[c][2])<<1:1;}
static void varName(int s){const Rec*r=&rec[vT[s]];char x[16],*p=x;const char*t;int i,n;for(t=r->c>=32?" Ch":chS[r->c<NCHD?r->c:0];*t;)*p++=*t++;if(r->c>=32){*p++=(r->c-31)/10+'0';if(p[-1]=='0')p--;*p++='0'+(r->c-31)%10;}for(t=fxS[r->x];*t;)*p++=*t++;for(t=ftS[r->f];*t;)*p++=*t++;*p=0;n=p-x;
  i=slen(ins[vB[s]].name);if(i>21-n)i=21-n;mcpy(ins[s].name,ins[vB[s]].name,i);mcpy(ins[s].name+i,x,n+1);}
static int varRender(int s){int b=vB[s],g,pk,i,po=1;Rec r=rec[vT[s]];Ins*q=&ins[b],*v=&ins[s];u32 n=q->len,ls=q->ls,ll=q->ll,k;s8*d;if(!n||!q->data||q->pool)return 0;
  for(k=0;k<n;k++){i=q->data[k];if(i<0)i=-i;if(i>po)po=i;}
  if(r.x==7&&!r.c&&!r.f){d=(s8*)AllocMem(n,CHIP);if(!d){noChip(n);return 0;}mcpy(d,q->data,n);}
  else if((!r.x||r.x==7)&&!r.c){d=(s8*)AllocMem(n,CHIP);if(!d){noChip(n);return 0;}
    pk=fltRun(q->data,0,n,ls,ll,r.f,0);g=((po<<7)*256)/pk;if(g>640)g=640;if(g<128)g=128;      /* Lautheit halten, hoechstens 2,5-fach */
    fltRun(q->data,d,n,ls,ll,r.f,g);}
  else{Wk w;int P=0,ok=1;w.b=wkBuf(n);if(!w.b)return 0;w.n=w.cap=n;w.ls=ls;w.ll=ll;for(k=0;k<n;k++)w.b[k]=q->data[k]<<5;if(ll)P=pitchOf(q->data,n,ls,ll);
    if(r.c)ok=wkMulti(&w,chMask(r.c),0,P);if(ok&&(r.x==1||r.x==2))ok=wkMulti(&w,0,r.x,P);if(ok&&(r.x==3||r.x==4))wkDist(&w,r.x==4);if(ok&&(r.x==5||r.x==6))ok=wkReverb(&w,r.x==6);
    n=w.n&~1;ls=w.ls;ll=w.ll;d=ok?(s8*)AllocMem(n,CHIP):0;if(!d){if(ok)noChip(n);FreeMem(w.b,w.cap*2);return 0;}
    if(po<100)po=100;pk=wkPeak(&w);g=((po<<14)+pk-1)/pk;for(k=0;k<n;k++){i=(w.b[k]*(g>>2)+2048)>>12;d[k]=i>127?127:i<-127?-127:i;}FreeMem(w.b,w.cap*2);
    if(r.f){s8*t=(s8*)AllocMem(n,ANY);if(!t){status(TX("Not enough memory to calculate this sound","Zu wenig Speicher, um diesen Klang zu rechnen"));FreeMem(d,n);return 0;}mcpy(t,d,n);pk=fltRun(t,0,n,ls,ll,r.f,0);g=((po<<7)*256)/pk;if(g>640)g=640;if(g<128)g=128;fltRun(t,d,n,ls,ll,r.f,g);FreeMem(t,n);}}
  edPut(s,d,n,ls,ll);
  Disable();{Ins c=*q;c.data=d;c.len=n;c.ls=ls;c.ll=ll;if(r.x==7)c.fine=c.fine>120?c.fine:c.fine+2;*v=c;}if(q->own)mcpy(mrel[s],mrel[b],sizeof mrel[0]);Enable();
  varName(s);setMacro(s);return 1;}
/* nicht mehr benutzte Varianten freigeben; die Zuordnung bleibt, dann klingt die Vorlage */
static void varGc(void){static u8 us[NINS];int i,r,n=0;for(i=1;i<NINS;i++)if(vB[i]&&ins[i].len)n++;if(!n)return;mset(us,0,sizeof us);
  for(i=0;i<NTP;i++){const Cell*c=cells[i];for(r=0;r<PROWS;r++,c++)if(c->ins&&c->ins<NINS)us[c->ins]=1;}
  for(i=1;i<NINS;i++)if(vB[i])for(r=0;r<TRACKS;r++)if((song.tflt[r]||song.tfx[r])&&(!song.tflt[r]||song.tflt[r]==rec[vT[i]].f)&&(!song.tfx[r]||song.tfx[r]==rec[vT[i]].x))us[i]=1;     /* Filter und Effekte einer Spur */
  for(i=1;i<NINS;i++)if(vB[i]&&ins[i].len&&!us[i]&&i!=curIns&&i!=bakN){freeSample(i);mset(&ins[i],0,sizeof(Ins));ins[i].vol=64;setMacro(i);}}
static int freeIns1(void){int v,k;for(v=1;v<NINS;v++){if(ins[v].len||ins[v].own||sid[v].on||vB[v])continue;for(k=0;k<KIT&&song.kit[k].ins!=v;)k++;if(k<KIT)continue;for(k=0;k<TRACKS&&song.tins[k]!=v;)k++;if(k<TRACKS)continue;for(k=0;k<song.np&&song.part[k].ins!=v;)k++;if(k==song.np)return v;}return 0;}
static int freeIns(void){int v=freeIns1(),i;if(v)return v;varGc();for(i=1;i<NINS;i++)if(vB[i]&&!ins[i].len)vB[i]=vT[i]=0;
  v=freeIns1();if(!v)status(TX("No free instrument left","Kein freies Instrument mehr"));return v;}
static int varMake(int b,int t){int s;if(t<1||!b||!ins[b].len||ins[b].pool){status(ins[b].pool?TX("This sound comes from a foreign TFMX song and cannot be calculated","Dieser Klang stammt aus einem fremden TFMX-Song und lässt sich nicht umrechnen"):TX("This note has no sample yet","Diese Note hat noch kein Sample"));return 0;}
  for(s=1;s<NINS;s++)if(vB[s]==b&&vT[s]==t)break;if(s<NINS&&ins[s].len)return s;
  if(s==NINS){s=freeIns();if(!s)return 0;}vB[s]=b;vT[s]=t;if(!varRender(s)){vB[s]=vT[s]=0;return 0;}return s;}
/* Vorlage geaendert (anderes Sample, ADSR, Lautstaerke ...): Varianten nachziehen */
static void varSync(void){int s;for(s=1;s<NINS;s++)if(vB[s]&&ins[s].len&&insCh[vB[s]]&&!varRender(s)&&!ins[vB[s]].len)freeSample(s);mset(insCh,0,sizeof insCh);}
/* was der Klang kostet und was noch frei ist */
static void varMsg(const char*what,int s){char b[110],*p=b;int i,n=0;for(i=1;i<32;i++)if(!ins[i].len&&!ins[i].own)n++;memRead();p=add(p,what);p=add(p,": ");p=add(p,num((ins[s].len+1023)>>10));p=add(p,TX(" KB. Free: chip RAM "," KB. Frei: Chip-RAM "));p=add(p,num(memF[0]>>10));p=add(p,TX(" KB, MOD samples "," KB, MOD-Samples "));add(p,num(n));status(b);}
