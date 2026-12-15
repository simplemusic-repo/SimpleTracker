/* ---------- Samplesuche ----------
   Namensliste aller Samples unterhalb eines Ordners. Im Speicher wie in der Datei:
   je Ordner 255, Name, 0 - danach je Sample drei Bytes Gruppen (oberstes zuerst, 0 = keine erkannt), Name, 0. Ende 254. */
#include "catpre.h"
static u8 srT_[256];                                       /* Umsetzung in Kleinbuchstaben */
static void srTab(void){int i;if(srT_['a'])return;for(i=0;i<256;i++)srT_[i]=(i>='A'&&i<='Z')||(i>=0xc0&&i<=0xde&&i!=0xd7)?i+32:i;}
#define LET(c) ((c)>='a'&&(c)<='z')
#define UPR(c) ((c)>='A'&&(c)<='Z')
/* Gruppen eines Namens: von links nach rechts, der laengste passende Namensteil gewinnt */
static u32 srCat(const char*s){u8 n[64];int L,p;u32 m=0;for(L=0;s[L]&&L<63;L++)n[L]=srT_[(u8)s[L]];n[L]=0;
#define EDGE(q) ((q)==0||(q)==L||!LET(n[(q)-1])||!LET(n[q])||(!UPR(s[(q)-1])&&UPR(s[q])))
  for(p=0;p<L;){const u8*c;int hit=0;if(!LET(n[p])){p++;continue;}
    for(c=(const u8*)ctP+ctI[n[p]-'a'];*c!=255;){int f=*c++,k=0;while(c[k]&&c[k]==n[p+k])k++;
      if(!c[k]&&(!(f&32)||EDGE(p))&&(!(f&64)||EDGE(p+k))){hit=k;if((f&31)!=31)m|=1UL<<(f&31);break;}
      while(c[k])k++;c+=k+1;}
    p+=hit?hit:1;}
  return m;}
/* Suche: bis zu vier Woerter, jedes muss im Namen oder im Ordnernamen stehen. cat: -1 alle, NCT = ohne Gruppe */
#define SRMAX 4096
static u32*srR; static u16*srD; static int srN,srFull;     /* Treffer: Stelle des Namens, Nummer des Ordners */
static u32*srDir; static int srND;                         /* Anfang der Ordnernamen */
static int srHas(const u8*s,const u8*w){int a=w[0];for(;*s;s++)if(srT_[*s]==a){int k=1;while(w[k]&&srT_[s[k]]==w[k])k++;if(!w[k])return 1;}return 0;}
static void srFind(const u8*b,const char*q,int cat,int enger){u8 w[4][32];int nw=0,i,d=-1,dm=0,all;u32 cm=cat<0||cat>=NCT?0:1UL<<cat;const u8*p=b;
  while(*q&&nw<4){int k=0;while(*q==' ')q++;while(*q&&*q!=' '){if(k<31)w[nw][k++]=srT_[(u8)*q];q++;}w[nw][k]=0;if(k)nw++;}
  all=(1<<nw)-1;
  if(enger){int n=0;for(i=0;i<srN;i++){const u8*s=b+srR[i],*o=b+srDir[srD[i]];int k;for(k=0;k<nw;k++)if(!srHas(s,w[k])&&!srHas(o,w[k]))break;if(k==nw){srR[n]=srR[i];srD[n++]=srD[i];}}srN=n;return;}   /* nur weitergetippt: in den bisherigen Treffern */
  srN=srFull=0;
  for(;;){if(*p==254)return;if(*p==255){p++;d++;for(dm=i=0;i<nw;i++)if(srHas(p,w[i]))dm|=1<<i;while(*p++);continue;}
    {u32 m=(u32)p[0]<<16|p[1]<<8|p[2];const u8*s=p+3;int ok=cat<0||(cat>=NCT?!m:(m&cm)!=0);
      if(ok&&dm!=all)for(i=0;i<nw;i++)if(!(dm>>i&1)&&!srHas(s,w[i])){ok=0;break;}
      if(ok){if(srN==SRMAX){srFull=1;return;}srR[srN]=s-b;srD[srN++]=d;}
      p=s;while(*p++);}}}
#ifndef SRHOST
static u8*srBuf; static u32 srLen,srCap; static char srRoot[170],srBase[170],srT[28],srO[28]; static int srC=-1,srOC,srOn,srWant,srNew,srTop,srSel;
#define SRX 384                  /* linke Kante des Suchbereichs */
static const char srF[]="PROGDIR:Samples.idx";
static void srFree(void){if(srBuf)FreeMem(srBuf,srCap);srBuf=0;srLen=srCap=0;}
static void srExit(void){srFree();if(srR)FreeMem(srR,SRMAX*4);if(srD)FreeMem(srD,SRMAX*2);if(srDir)FreeMem(srDir,srND*4);srR=0;srD=0;srDir=0;}
static void srInfo(const char*s){int o=cwin;if(!wn[SMP].w)return;to(SMP);rect(SRX,wn[SMP].ih-84,wn[SMP].iw-SRX-6,12,PANEL);txw(UI,SRX+1,wn[SMP].ih-84,wn[SMP].iw-SRX-8,s,TXT);to(o);}
/* Aufbau pruefen und Ordner zaehlen; 0 = unbrauchbar */
static int srCheck(void){u32 p=0;int n,k;for(n=0,k=0;k<2;k++){p=0;n=0;for(;;){if(p>=srLen)return 0;if(srBuf[p]==254)break;if(srBuf[p]==255){p++;if(k)srDir[n]=p;n++;}else{if(!n)return 0;p+=3;}while(p<srLen&&srBuf[p])p++;p++;}
    if(!k){if(srDir)FreeMem(srDir,srND*4);srDir=0;srND=0;if(!n)return 0;srDir=(u32*)AllocMem(n*4,ANY);if(!srDir)return 0;srND=n;}}
  if(!srR)srR=(u32*)AllocMem(SRMAX*4,ANY);if(!srD)srD=(u16*)AllocMem(SRMAX*2,ANY);return srR&&srD;}
static int srLoad(void){u8 h[186];u32 f=Open((u32)srF,1005),l;int ok=0;if(!f)return 0;srFree();
  if(Read(f,h,186)==186&&g32(h)==0x53544958&&g16(h+4)==1){h[185]=0;srCap=srLen=g32(h+12);l=srLen&&srLen<0x400000?Lock((u32)(h+16),-2):0;
    if(l){UnLock(l);srBuf=(u8*)AllocMem(srCap,ANY);if(srBuf&&Read(f,srBuf,srLen)==(s32)srLen&&srCheck()){ok=1;mcpy(srRoot,h+16,170);}}}
  Close(f);if(!ok){if(!srBuf)srCap=0;srFree();}return ok;}
static int srPut(const u8*s,int n){if(srLen+n+1>srCap){u32 c=srCap?srCap*2:65536;u8*b=(u8*)AllocMem(c,ANY);if(!b)return 0;if(srBuf){mcpy(b,srBuf,srLen);FreeMem(srBuf,srCap);}srBuf=b;srCap=c;}mcpy(srBuf+srLen,s,n);srLen+=n;return 1;}
/* alle Ordner unterhalb von root lesen. Dauert beim ersten Mal, danach liegt die Liste neben dem Programm */
static int srBuild(const char*root){Dir t;char*qu,b[80],rel[170];u32 qh=0,qt=1,files=0,f;int i,nd=0,ok=1;const u32 QN=40000;u8 h[186];
  mset(&t,0,sizeof t);t.e=(Ent*)AllocMem(MAXENT*sizeof(Ent),ANY);t.x=(u16*)AllocMem(MAXENT*2,ANY);qu=(char*)AllocMem(QN,ANY);srFree();mcpy(srRoot,root,slen(root)+1);
  if(!t.e||!t.x||!qu)ok=0;else{qu[0]=0;
    while(ok&&qh<qt){int L=slen(qu+qh),R=slen(srRoot),first=1;char*q;mcpy(rel,qu+qh,L+1);qh+=L+1;if(R+L+2>(int)sizeof t.path)continue;if(L)join(t.path,srRoot,rel);else mcpy(t.path,srRoot,R+1);
      q=add(b,num(files));q=add(q," Samples");srInfo(b);q=add(b,TX("Reading ","Lese "));add(q,L?(L>50?rel+L-50:rel):srRoot);status(b);to(MAIN);
      if(!readDir(&t))continue;
      for(i=0;i<t.n&&ok;i++){Ent*e=&t.e[t.x[i]];int k=slen(e->n)+1;
        if(e->dir){if(qt+L+k+2<QN&&L+k+2<(int)sizeof rel){if(L){mcpy(qu+qt,rel,L);qu[qt+L]='/';mcpy(qu+qt+L+1,e->n,k);qt+=L+k+1;}else{mcpy(qu+qt,e->n,k);qt+=k;}}continue;}
        if(first){static const u8 ff=255;first=0;nd++;ok=srPut(&ff,1)&&(L?srPut((u8*)rel,L+1):srPut((const u8*)".",2));}
        {u32 m=srCat(e->n);u8 c[3];c[0]=m>>16;c[1]=m>>8;c[2]=m;if(c[0]>253)c[0]=253;ok=ok&&srPut(c,3)&&srPut((u8*)e->n,k);files++;}}}
    {static const u8 en=254;ok=ok&&srPut(&en,1);}}
  if(t.e)FreeMem(t.e,MAXENT*sizeof(Ent));if(t.x)FreeMem(t.x,MAXENT*2);if(qu)FreeMem(qu,QN);
  if(ok&&!files){srFree();status(TX("No samples found here","Hier liegen keine Samples"));return 0;}
  if(!ok||!srCheck()){srFree();status(TX("Not enough memory for the search","Zu wenig Speicher für die Suche"));return 0;}
  mset(h,0,186);p32(h,0x53544958);p16(h+4,1);p16(h+6,nd);p32(h+8,files);p32(h+12,srLen);mcpy(h+16,srRoot,170);
  f=Open((u32)srF,1006);if(f){int w=Write(f,h,186)==186&&Write(f,srBuf,srLen)==(s32)srLen;Close(f);if(!w)DeleteFile((u32)srF);}
  status("");return 1;}
static void srField(void){int o=cwin,w=wn[SMP].iw-SRX-8;if(!wn[SMP].w)return;to(SMP);
  if(edWin==SMP)field(SMP,srT,24,SRX,24,w);else{frame(SRX,24,w,18,DARK,LIGHT);rect(SRX+1,25,w-2,16,FLD);txw(UI,SRX+5,27,w-10,srT[0]?srT:TX("Click here or press Tab","Hier klicken oder Tab"),srT[0]?LCD:DIM);}
  zone(C_SRFLD,0,SRX,24,w,18,0);to(o);}
static void srCats(void){int i,o=cwin;if(!wn[SMP].w)return;to(SMP);for(i=-1;i<=NCT;i++)btn(C_SRCAT,i,SRX+(i+1)%2*90,48+(i+1)/2*20,88,19,i<0?TX("All","Alle"):i<NCT?tr(ctN[i]):TX("Other","Sonstige"),i<0?!srOn:srC==i);to(o);}
static void srCount(void){char b[40],*p=b;if(!srOn){srInfo("");return;}p=add(p,num(srN));if(srFull)p=add(p,"+");add(p,TX(" found"," gefunden"));srInfo(b);}
static void srPanel(void){int h=wn[SMP].ih;to(SMP);rect(SRX-5,4,1,h-8,DARK);rect(SRX-4,4,1,h-8,LIGHT);tx(BOLD,SRX+1,8,TX("Search","Suche"),TXT);srField();srCats();srCount();
  btn(C_SRNEW,0,SRX,h-64,178,19,TX("Read folders again","Ordner neu einlesen"),0);tx(SMALL,SRX+1,h-40,TX("Type a part of the name,","Teil des Namens eintippen,"),DIM);tx(SMALL,SRX+1,h-30,TX("several words narrow it down.","mehrere Wörter grenzen ein."),DIM);tx(SMALL,SRX+1,h-20,TX("Tab: type or play notes","Tab: tippen oder Noten spielen"),DIM);}
/* zurueck zur Ordneransicht */
static void srOff(void){srT[0]=0;srC=-1;srWant=0;if(srOn){srOn=0;lSmp.n=dr[0].n;lSmp.sel=srSel;lSmp.top=srTop;lSmp.sel=clampi(lSmp.sel,0,lSmp.n?lSmp.n-1:0);lSmp.top=clampi(lSmp.top,0,lSmp.n>lSmp.rows?lSmp.n-lSmp.rows:0);}
  if(wn[SMP].w){smpHead();srField();srCats();srCount();lsDraw(&lSmp);}to(MAIN);}
static void srSet(int c){if(c==srC&&c>=0)c=-1;if(c<0&&!srT[0]){srOff();return;}srC=c;srWant=1;}
static int srPre(const char*a,const char*b){while(*a)if(*a++!=*b++)return 0;return 1;}
/* aus der Hauptschleife, wenn keine Taste mehr wartet */
static void srRun(void){int en;srWant=0;if(!wn[SMP].w)return;if(!srT[0]&&srC<0){srOff();return;}srTab();
  if(!srBuf&&!srLoad()){const char*r=srBase[0]?srBase:dr[0].path;if(!r[0]){status(TX("Open the folder with your samples first","Erst den Ordner mit den Samples öffnen"));srT[0]=0;srC=-1;srField();srCats();to(MAIN);return;}
    if(!srBuild(r)){char b[80];mcpy(b,stB,79);b[79]=0;srOff();status(b);return;}}
  if(!srOn){srSel=lSmp.sel;srTop=lSmp.top;}
  en=srOn&&!srFull&&srC==srOC&&srO[0]&&srPre(srO,srT);srFind(srBuf,srT,srC,en);mcpy(srO,srT,sizeof srT);srOC=srC;
  if(!srOn){srOn=1;smpHead();}lSmp.n=srN;lSmp.top=lSmp.sel=0;srNew=1;srCats();srCount();lsDraw(&lSmp);to(MAIN);}
static void srAgain(void){char r[170];const char*s=dr[0].path;if(!srBuf)srLoad();if(srOn||(srRoot[0]&&srPre(srRoot,s)))s=srRoot;else if(!s[0]&&srBase[0])s=srBase;
  if(!s[0]){status(TX("Open the folder with your samples first","Erst den Ordner mit den Samples öffnen"));return;}mcpy(r,s,slen(s)+1);srTab();srO[0]=0;srOn=0;lSmp.n=0;
  if(srBuild(r)){char b[80],*p;p=add(b,TX("Samples read from ","Samples eingelesen aus "));add(p,srRoot);status(b);}else{srT[0]=0;srC=-1;}
  lSmp.n=dr[0].n;lSmp.top=lSmp.sel=0;if(srT[0]||srC>=0){srWant=1;srSel=srTop=0;srOn=0;}smpHead();srField();srCats();srCount();lsDraw(&lSmp);to(MAIN);}
static void srFocus(int on){if(on)edWin=SMP;else if(edWin==SMP)edWin=-1;srField();to(MAIN);}
/* Tasten im Sample-Fenster; 1 = erledigt */
static int srKey(int k,int q){int n,c;
  if(k==0x42){srFocus(edWin!=SMP);return 1;}
  if(edWin==SMP){if(k==0x45){if(srT[0]){srT[0]=0;srWant=1;srField();}else srFocus(0);to(MAIN);return 1;}
    if(k>=0x4c&&k<=0x4f){}else if(k==0x44||k==0x43){srFocus(0);if(!srOn)return 1;}
    else{n=slen(srT);if(k==0x41){if(!n)return 1;srT[n-1]=0;}else if(k==0x46)srT[0]=0;else{if(q&0xc8)return 0;c=keyChar(k,q);if((c&127)<32||c==127)return 1;if(n>=24)return 1;srT[n]=c;srT[n+1]=0;}srWant=1;srField();to(MAIN);return 1;}}
  if(!srOn)return 0;
  if((k==0x4c||k==0x4d)&&srNew&&srN){srNew=0;lsSel(&lSmp,0);pickSmp(0);return 1;}
  if(k==0x4e||k==0x4f){if(srC>=0){c=(srC+(k==0x4e?1:NCT))%(NCT+1);srC=-1;srSet(c);}else{lsSel(&lSmp,lSmp.sel+(k==0x4e?lSmp.rows:-lSmp.rows));srNew=0;pickSmp(0);}return 1;}
  if(k==0x41){srOff();return 1;}
  if(k==0x44||k==0x43){okWin(SMP);return 1;}
  return 0;}
#endif
