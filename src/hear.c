/* ---------- Vorhoeren und Spielen auf der Tastatur ----------
   Jede Stimme merkt sich, welche Taste auf ihr klingt. Klaenge mit Schleife enden beim Loslassen.
   Vorhoeren ohne Klaviatur ist immer kurz, auch bei langen Samples. */
typedef struct {int key,held,n,i,at,end,quick;u8 sq;} Hear;      /* key -1 = keine Taste; held: Bilder bis zum Loslassen, 0 = laeuft aus; end: ab hier still;
   quick: schnell ausblenden statt mit der Ausklingzeit des Klangs */
static Hear hr[TRACKS]; static int recOn,frames;
static int hrLoops(int i){return i<NINS&&(ins[i].ll||ins[i].own);}
static int hrTail(int i){const Ins*q=&ins[i];return i>=NINS?0:q->env?q->rls+4:q->own?25:q->rel?130/q->rel+4:3;}
/* Bilder, bis ein Sample ohne Schleife zu Ende ist */
static int hrLen(int n,int i){u32 l;if(i>=NINS)return 0;l=ins[i].len>>4;return (int)(l*(u32)n2p(n-1+ins[i].trans)/4434)+3;}
static int hrMine(int v){return sqN[v]==hr[v].sq&&vo[v].note==((hr[v].n-1)&63)&&vo[v].mac==macros[hr[v].i&127];}   /* oder hat der Song die Stimme inzwischen? */
#define FADE 8
static void hrOff(int v){Hear*h=&hr[v];int t=hrTail(h->i),q=h->quick;h->held=0;h->key=-1;h->end=frames+(q?FADE+2:t);
  Disable();if(hrMine(v)){Voice*o=&vo[v];if(q){o->state=0;o->dmaW=-1;o->eSpd=o->vol/(FADE/2)+1;o->eFlag=o->eCnt=1;o->eTgt=0;}else o->keyUp=1;}Enable();}
static void hrOn(int v,int k,int n,int i){Cell a;u8 b[16];int m,c;Hear*h=&hr[v];mset(&a,0,sizeof a);a.note=n;a.ins=i;m=rowCmds(&a,v,b,0);
  Disable();for(c=0;c<m;c++)patCmd(b+c*4);Enable();
  h->quick=0;h->sq=sqN[v];h->key=k;h->n=n;h->i=i;h->at=frames;h->held=hrLoops(i)||(k>=0&&i<NINS&&ins[i].env&&ins[i].rls)?(k>=0?3000:60+(i<NINS&&ins[i].env?ins[i].atk:0)):0;
  h->end=h->held?0x7fffffff:frames+hrLen(n,i);}
/* Waehrend der Song laeuft, nur Spuren ohne Parts oder stumme: alle anderen holt er sich zurueck */
static int hrFree(int t){int i;if(!playing||mute&(1<<t))return 1;if(slave(t))return 0;for(i=0;i<song.np;i++)if(song.part[i].trk==t)return 0;return 1;}
/* Stimme fuer die naechste Taste: erst still, dann losgelassen, zuletzt die am laengsten gehaltene. Die Stereoseite der
   gewaehlten Spur geht vor (ausser bei Drums), damit eine einstimmige Melodie nicht hin und her springt. */
#define SIDE(v) (HC(v)==1||HC(v)==2)
static int hrPick(int n,int i,int drum){
  int v,b=trk,bs=-1;
  if(recOn)return trk;                                      /* aufgenommen wird eine Spur, also klingt auch nur eine */
  for(v=0;v<NT;v++){Hear*h=&hr[v];int on=frames<h->end&&hrMine(v),s,a=frames-h->at;if(!hrFree(v))continue;
    if(on&&h->n==n&&h->i==i)return v;                       /* derselbe Ton noch einmal */
    if(a>9000||a<0)a=9000;
    s=!on?30000+(v==trk):h->key<0?20000+a:a;
    if(!drum&&s>=20000&&SIDE(v)==SIDE(trk))s+=20000;
    if(s>bs){bs=s;b=v;}}
  return b;}
static void hearL(int n,int i){hrOn(trk,-1,n,i);}              /* ganz: Sample-Editor, Makro-Editor */
/* kurz: ein Drittel Sekunde, bei langsamem Anschlag etwas mehr, dann schnell weg */
static void hear(int n,int i){Hear*h=&hr[trk];int a=i<NINS&&ins[i].env?ins[i].atk/2:0;hrOn(trk,-1,n,i);h->quick=1;h->held=10+(a>12?12:a);}
static void hearK(int k,int n,int i,int drum){int f=i>0&&i<NINS&&!vB[i]?song.tflt[mst(trk)]:0,s=f?vFind(i,f):0;if(s)i=s;hrOn(hrPick(n,i,drum),k,n,i);}
static void hearUp(int k){int v;for(v=0;v<TRACKS;v++)if(hr[v].key==k){if(hr[v].held)hrOff(v);else hr[v].key=-1;}}
static void hearTick(void){int v;for(v=0;v<TRACKS;v++)if(hr[v].held&&!--hr[v].held)hrOff(v);}
