/* ---------- Filter je Note ----------
   Der Amiga hat keinen Filter je Stimme. Deshalb bekommt eine gefilterte Note ein eigenes Instrument mit
   fertig gefiltertem Sample (vB = Vorlage, vT = Filter). So klingt der Song in jedem MOD- und TFMX-Player gleich. */
#define NFT 6
static const char*const ftN[NFT]={T2("No filter","Kein Filter"),T2("Low-pass light","Tiefpass leicht"),T2("Low-pass medium","Tiefpass mittel"),T2("Low-pass strong","Tiefpass stark"),T2("High-pass light","Hochpass leicht"),T2("High-pass strong","Hochpass stark")};
static const char*const ftS[NFT]={""," LP1"," LP2"," LP3"," HP1"," HP2"};
static const u8 ftA[NFT]={0,150,84,42,36,90};
/* p = 0 nur Spitze messen, sonst schreiben (g = Verstaerkung, 256 = 1) */
static int fltRun(const s8*s,s8*d,u32 n,u32 ls,u32 ll,int ty,int g){s32 a=ftA[ty],l1=0,l2=0,x,o;int pk=1,hp=ty>3,v;u32 k=0,e=ll?ls+ll:n;int r=ll?1:0;
  for(;;){
    for(;k<e;k++){x=s[k]<<7;l1+=((x-l1)*a)>>8;if(hp){x-=l1;l2+=((x-l2)*a)>>8;o=x-l2;}else{l2+=((l1-l2)*a)>>8;o=l2;}
      if(d){v=(o*g)>>15;d[k]=v>127?127:v<-127?-127:v;}else{if(o<0)o=-o;if(o>pk)pk=o;}}
    if(!r--)break;k=ls;}                                   /* Schleife ein zweites Mal, damit Ende und Anfang zusammenpassen */
  if(d)for(k=e;k<n;k++)d[k]=0;
  return pk;}
static int varRender(int s){int b=vB[s],t=vT[s],g,pk,i,po=1;Ins*q=&ins[b],*v=&ins[s];u32 n=q->len,k;s8*d;if(!n||!q->data||q->pool)return 0;
  d=(s8*)AllocMem(n,CHIP);if(!d){noChip(n);return 0;}
  for(k=0;k<n;k++){i=q->data[k];if(i<0)i=-i;if(i>po)po=i;}
  pk=fltRun(q->data,0,n,q->ls,q->ll,t,0);g=((po<<7)*256)/pk;if(g>640)g=640;if(g<128)g=128;      /* Lautheit halten, hoechstens 2,5-fach */
  fltRun(q->data,d,n,q->ls,q->ll,t,g);edPut(s,d,n,q->ls,q->ll);
  Disable();{Ins c=*q;c.data=d;*v=c;}if(q->own)mcpy(mrel[s],mrel[b],sizeof mrel[0]);Enable();
  i=slen(v->name);if(i>17)i=17;mcpy(v->name+i,ftS[t],5);setMacro(s);return 1;}
/* nicht mehr benutzte Varianten freigeben; die Zuordnung bleibt, dann klingt die Vorlage */
static void varGc(void){static u8 us[NINS];int i,r,n=0;for(i=1;i<NINS;i++)if(vB[i]&&ins[i].len)n++;if(!n)return;mset(us,0,sizeof us);
  for(i=0;i<NTP;i++){const Cell*c=cells[i];for(r=0;r<PROWS;r++,c++)if(c->ins&&c->ins<NINS)us[c->ins]=1;}
  for(i=1;i<NINS;i++)if(vB[i])for(r=0;r<TRACKS;r++)if(song.tflt[r]==vT[i])us[i]=1;                  /* Filter einer Spur */
  for(i=1;i<NINS;i++)if(vB[i]&&ins[i].len&&!us[i]&&i!=curIns&&i!=bakN){freeSample(i);mset(&ins[i],0,sizeof(Ins));ins[i].vol=64;setMacro(i);}}
static int freeIns1(void){int v,k;for(v=1;v<NINS;v++){if(ins[v].len||ins[v].own||sid[v].on||vB[v])continue;for(k=0;k<KIT&&song.kit[k].ins!=v;)k++;if(k<KIT)continue;for(k=0;k<TRACKS&&song.tins[k]!=v;)k++;if(k<TRACKS)continue;for(k=0;k<song.np&&song.part[k].ins!=v;)k++;if(k==song.np)return v;}return 0;}
static int freeIns(void){int v=freeIns1(),i;if(v)return v;varGc();for(i=1;i<NINS;i++)if(vB[i]&&!ins[i].len)vB[i]=vT[i]=0;
  v=freeIns1();if(!v)status(TX("No free instrument left","Kein freies Instrument mehr"));return v;}
static int varMake(int b,int t){int s;if(!b||!ins[b].len||ins[b].pool){status(TX("This sound cannot be filtered","Dieser Klang lässt sich nicht filtern"));return 0;}
  for(s=1;s<NINS;s++)if(vB[s]==b&&vT[s]==t)break;if(s<NINS&&ins[s].len)return s;
  if(s==NINS){s=freeIns();if(!s)return 0;}vB[s]=b;vT[s]=t;if(!varRender(s)){vB[s]=vT[s]=0;return 0;}return s;}
/* Vorlage geaendert (anderes Sample, ADSR, Lautstaerke ...): Varianten nachziehen */
static void varSync(void){int s;for(s=1;s<NINS;s++)if(vB[s]&&ins[s].len&&insCh[vB[s]]&&!varRender(s)&&!ins[vB[s]].len)freeSample(s);mset(insCh,0,sizeof insCh);}
