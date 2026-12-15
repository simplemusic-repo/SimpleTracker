/* ---------- Vorhoeren und Spielen auf der Tastatur ----------
   Jede Stimme merkt sich, welche Taste auf ihr klingt. Klaenge mit Schleife enden beim Loslassen,
   beim Durchklicken (keine Taste) nach gut einer Sekunde. */
typedef struct {int key,held,n,i,at,end;} Hear;      /* key -1 = keine Taste; held: Bilder bis zum Loslassen, 0 = laeuft aus; end: ab hier still */
static Hear hr[TRACKS]; static int recOn,frames;
static int hrLoops(int i){return i<NINS&&(ins[i].ll||ins[i].own);}
static int hrTail(int i){const Ins*q=&ins[i];return i>=NINS?0:q->env?q->rls+4:q->own?25:q->rel?130/q->rel+4:3;}
/* Bilder, bis ein Sample ohne Schleife zu Ende ist */
static int hrLen(int n,int i){u32 l;if(i>=NINS)return 0;l=ins[i].len>>4;return (int)(l*(u32)n2p(n-1+ins[i].trans)/4434)+3;}
static int hrMine(int v){return vo[v].note==((hr[v].n-1)&63)&&vo[v].mac==macros[hr[v].i&127];}   /* oder hat der Song die Stimme inzwischen? */
static void hrOff(int v){Hear*h=&hr[v];h->held=0;h->key=-1;h->end=frames+hrTail(h->i);Disable();if(hrMine(v))vo[v].keyUp=1;Enable();}
static void hrOn(int v,int k,int n,int i){Cell a;u8 b[16];int m,c;Hear*h=&hr[v];mset(&a,0,sizeof a);a.note=n;a.ins=i;m=rowCmds(&a,v,b,0);
  Disable();for(c=0;c<m;c++)patCmd(b+c*4);Enable();
  h->key=k;h->n=n;h->i=i;h->at=frames;h->held=hrLoops(i)||(k>=0&&i<NINS&&ins[i].env&&ins[i].rls)?(k>=0?3000:60+(i<NINS&&ins[i].env?ins[i].atk:0)):0;
  h->end=h->held?0x7fffffff:frames+hrLen(n,i);}
/* Waehrend der Song laeuft, nur Spuren ohne Parts oder stumme: alle anderen holt er sich zurueck */
static int hrFree(int t){int i;if(!playing||mute&(1<<t))return 1;if(slave(t))return 0;for(i=0;i<song.np;i++)if(song.part[i].trk==t)return 0;return 1;}
/* Stimme fuer die naechste Taste: erst still, dann losgelassen, zuletzt die am laengsten gehaltene. Die Stereoseite der
   gewaehlten Spur geht vor (ausser bei Drums), damit eine einstimmige Melodie nicht hin und her springt. */
#define SIDE(v) ((v)==1||(v)==2)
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
static void hear(int n,int i){hrOn(trk,-1,n,i);}
static void hearK(int k,int n,int i,int drum){hrOn(hrPick(n,i,drum),k,n,i);}
static void hearUp(int k){int v;for(v=0;v<TRACKS;v++)if(hr[v].key==k){if(hr[v].held)hrOff(v);else hr[v].key=-1;}}
static void hearTick(void){int v;for(v=0;v<TRACKS;v++)if(hr[v].held&&!--hr[v].held)hrOff(v);}
