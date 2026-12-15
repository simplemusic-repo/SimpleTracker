/* Texte: TX(englisch,deutsch) im Code, T2 in festen Listen; tr waehlt dann beim Zeichnen. cfg[11]: 0 = English, 1 = Deutsch */
static u8 cfg[16];
#define TX(e,d) (cfg[11]?d:e)
#define T2(e,d) "\1" e "\0" d
static const char*tr(const char*s){if(*s==1){s++;if(cfg[11]){while(*s)s++;s++;}}return s;}
/* ---------- Bildschirm, Schriften, Zeichnen: nur ueber graphics/intuition, laeuft darum auf RTG und nativ ---------- */
#include "fonts.h"
#include "icons.h"
enum {BG,BG2,GRID,PANEL,LIGHT,DARK,TXT,BTX,FLD,LCD,ACC,DIM,TC};       /* Stifte, TC..TC+3 = Spurfarben */
#define NTH 7
static const struct {const char*n;u32 c[16];} theme[NTH]={
 {"Studio",   {0xcccccc,0xbbbbbb,0x999999,0x8899aa,0xbbccdd,0x111111,0x000000,0x111111,0x112233,0x99ddff,0xffbb44,0x556677,0x77aadd,0x88cc99,0xeecc77,0xee9999}},
 {T2("Classic","Klassik"),  {0x141414,0x222220,0x4a4a44,0xaaaa99,0xe6e6d8,0x000000,0x000000,0xf2f2e6,0x111111,0xffdd77,0xffdd77,0x66665a,0xa9c3d6,0xa8cfa0,0xd9cc94,0xd6a799}},
 {T2("Graphite","Graphit"),  {0x25272b,0x2d3035,0x44484f,0x3c4047,0x5d636d,0x0c0d0f,0xe8eaed,0xe8eaed,0x131417,0x7cd0ff,0xffb340,0x9098a3,0x5f9be0,0x63b878,0xd0ac4c,0xcf6f66}},
 {T2("Forest","Wald"),     {0x14201a,0x1b2b23,0x355245,0x27402f,0x47705a,0x07100b,0xe0f5e4,0xe0f5e4,0x0a140e,0xa9f77a,0xf0d860,0x86ab92,0x6fb6a8,0x7fc46a,0xc9c05c,0xc98f62}},
 {T2("Amber","Bernstein"),{0x211710,0x2c1f16,0x55402e,0x453324,0x75573e,0x0d0805,0xffeccd,0xffeccd,0x140d08,0xffaa28,0xffcf66,0xb59672,0xc99a5c,0xa9a862,0xe0a53c,0xd0744a}},
 {T2("Silver","Silber"),   {0xe4e7ec,0xd5dae2,0xb2bac6,0xc6ccd6,0xf7f9fc,0x1a1e26,0x10131a,0x1a1e26,0x343b4a,0xd8ecff,0xff9f43,0x68717f,0x8db8ee,0x93d6a4,0xf0d27c,0xf0a39c}},
 {"Sand",     {0xefe6d6,0xe2d6c1,0xc2b296,0xd3c3a6,0xf8efdd,0x241b10,0x1c140a,0x241b10,0x4a3a26,0xffe9b8,0xe8843c,0x7d6c52,0x9fbfd0,0xabc78b,0xe6c466,0xdf9a7c}}};
static P scr; static int SW,SH,rtg,depth;
/* Schriften */
typedef struct {const u8*d;const u16*l;const s16*s,*k;u16 mod,h,asc,w;u32 n;} FD;
enum {UI,BOLD,SMALL,BIG,FIX,NF};
static const FD fd[NF]={FD_ui,FD_bold,FD_small,FD_big,FD_fix};
static u8 tf[NF][52]; static u8*fchip[NF]; static int curF=-1; static P curRp;
static int fontInit(void){int i;for(i=0;i<NF;i++){const FD*f=&fd[i];u8*t=tf[i];
    fchip[i]=(u8*)AllocMem(f->n,CHIP);if(!fchip[i])return 0;mcpy(fchip[i],f->d,f->n);
    t[8]=12;*(const char**)(t+10)="simpletracker.font";p16(t+18,52);
    p16(t+20,f->h);t[22]=0;t[23]=i==FIX?0x40:0x60;p16(t+24,f->w);p16(t+26,f->asc);p16(t+28,1);p16(t+30,0);t[32]=32;t[33]=255;
    *(u8**)(t+34)=fchip[i];p16(t+38,f->mod);*(const u16**)(t+40)=f->l;*(const s16**)(t+44)=f->s;*(const s16**)(t+48)=f->k;}
  return 1;}
static void fontExit(void){int i;for(i=0;i<NF;i++)if(fchip[i]){if(*(u32*)(tf[i]+14))StripFont(tf[i]);FreeMem(fchip[i],fd[i].n);}}
static int cw(int f,int c){c=(u8)c<32?0:(u8)c-32;return fd[f].s[c]+fd[f].k[c];}
static int slen(const char*s){int n=0;while(s[n])n++;return n;}
static int tw(int f,const char*s){s=tr(s);int w=0;while(*s)w+=cw(f,*s++);return w;}
static int fit(int f,const char*s,int w){s=tr(s);int n=0;while(s[n]&&(w-=cw(f,s[n]))>=0)n++;return n;}       /* Zeichen, die in w Pixel passen */
/* Fenster: alles zeichnet in das aktuelle, Koordinaten ab Innenkante */
enum {MAIN,SMP,SNG,LST,SND,MAC,SET,DLY,SID,MXW,ASK,POP,TIP,NW,VIEW=NW};       /* VIEW: die Ansicht im Hauptfenster, um den Inspektor (INW) nach rechts versetzt */
static int INW;
#define VW (SW-INW)
typedef struct {P w,rp;int ox,oy,iw,ih;} Win;
static Win wn[NW+1]; static P rp; static int ox,oy,cwin;
static void to(int i){cwin=i;rp=wn[i].rp;ox=wn[i].ox;oy=wn[i].oy;}
/* Schneller Weg fuer den Amiga-Chipsatz: CPU schreibt direkt in die vier Bitebenen. Nur wo kein anderes Fenster liegt;
   auf RTG (nat=0) und unter Fenstern zeichnet das System. tpl = Ziel, normal der Bildschirm. */
static int nat,tbpr,sbpr,tmem; static u8*tpl[4],*spl[4]; static u16 gl[NF][224][16];
#define BLITTER while(*(volatile u16*)0xdff002&0x4000)
static void natInit(void){int f,c,r;const u8*bm=*(u8**)((u8*)scr+88);nat=0;if(rtg||bm[5]!=4||bm[4]&~0xf)return;   /* pad/Flags pruefen: nur gewoehnliche Ebenen */
  sbpr=tbpr=g16(bm);for(f=0;f<4;f++)spl[f]=tpl[f]=*(u8**)(bm+8+f*4);
  for(f=0;f<NF;f++)for(c=0;c<224;c++){int b=fd[f].l[c*2],w=fd[f].l[c*2+1],i;for(r=0;r<fd[f].h;r++){const u8*d=fd[f].d+r*fd[f].mod;u32 v=0;for(i=0;i<w;i++)if(d[(b+i)>>3]&0x80>>((b+i)&7))v|=0x8000>>i;gl[f][c][r]=v;}}
  nat=1;}
/* Fensterkoordinaten -> Bildschirm; 0 = das System muss zeichnen */
static int direct(int*x,int*y,int w,int h){int i;const u8*q;if(!nat)return 0;if(tmem)return 1;q=wn[cwin].w;*x+=ox+(s16)g16(q+4);*y+=oy+(s16)g16(q+6);
  if(*x<0||*y<0||*x+w>SW||*y+h>SH)return 0;
  for(i=1;i<NW;i++)if(i!=cwin&&(q=wn[i].w)){int l=(s16)g16(q+4),t=(s16)g16(q+6);if(*x<l+(s16)g16(q+8)&&*x+w>l&&*y<t+(s16)g16(q+10)&&*y+h>t)return 0;}
  return 1;}
static void lockL(void){if(!tmem){LockLayerRom(*(P*)rp);BLITTER;}} static void unlockL(void){if(!tmem)UnlockLayerRom(*(P*)rp);}
static void natRect(int x,int y,int w,int h,int c){
  int p,a=x>>5,n=((x+w-1)>>5)-a,i,r;u32 m0=~0UL>>(x&31),m1=~0UL<<(31-((x+w-1)&31)),o=y*tbpr+a*4;if(!n)m0&=m1;
  lockL();
  for(p=0;p<4;p++){u32*d=(u32*)(tpl[p]+o),s=c>>p&1?~0UL:0;
    for(r=h;r;r--){u32*e=d;*e=(*e&~m0)|(s&m0);e++;if(n){for(i=n-1;i;i--)*e++=s;*e=(*e&~m1)|(s&m1);}d=(u32*)((u8*)d+tbpr);}}
  unlockL();}
static void natText(int f,int x,int y,const char*s,int n,int c){
  static u32 mb[16][34];int h=fd[f].h,b=x&31,i,r,p,e=0,a=x>>5;
  for(i=0;i<n;i++){int k=(u8)s[i]<32?0:(u8)s[i]-32,w=fd[f].l[k*2+1],q=b+fd[f].k[k];if(w&&q>=0){int wi=q>>5,sh=q&31;if(wi>31)break;while(e<=wi+1){for(r=0;r<h;r++)mb[r][e]=0;e++;}
      for(r=0;r<h;r++){u32 v=(u32)gl[f][k][r]<<16;if(v){mb[r][wi]|=v>>sh;if(sh+w>32)mb[r][wi+1]|=v<<(32-sh);}}}
    b+=fd[f].s[k]+fd[f].k[k];}
  if(a+e>(tbpr>>2))e=(tbpr>>2)-a;
  lockL();
  for(p=0;p<4;p++){u8*d=tpl[p]+y*tbpr+a*4;int on=c>>p&1;for(r=0;r<h;r++,d+=tbpr){u32*q=(u32*)d;const u32*m=mb[r];for(i=e;i>0;i--,q++){u32 v=*m++;if(v){if(on)*q|=v;else *q&=~v;}}}}
  unlockL();}
static void rect(int x,int y,int w,int h,int c){if(w<=0||h<=0||!rp)return;
  if(nat){int X=x,Y=y;if(direct(&X,&Y,w,h)){natRect(X,Y,w,h,c);return;}}
  SetAPen(rp,c);RectFill(rp,x+ox,y+oy,x+ox+w-1,y+oy+h-1);}
static void font(int f){if(curRp!=rp||curF!=f){SetFont(rp,tf[f]);curRp=rp;curF=f;}}
static void txn(int f,int x,int y,const char*s,int n,int c){if(n<=0||!rp)return;
  if(nat){int X=x,Y=y,w=0,i;for(i=0;i<n;i++)w+=cw(f,s[i]);if(direct(&X,&Y,w+2,fd[f].h)){natText(f,X,Y,s,n,c);return;}}
  font(f);SetDrMd(rp,0);SetAPen(rp,c);Move(rp,x+ox,y+oy+fd[f].asc);Text(rp,s,n);}
static void tx(int f,int x,int y,const char*s,int c){s=tr(s);txn(f,x,y,s,slen(s),c);}
static void txw(int f,int x,int y,int w,const char*s,int c){s=tr(s);txn(f,x,y,s,fit(f,s,w),c);}                /* auf Breite gekuerzt */
static void txc(int f,int x,int y,int w,const char*s,int c){int k=tw(f,s);if(k>w)txw(f,x,y,w,s,c);else tx(f,x+(w-k)/2,y,s,c);}
static void frame(int x,int y,int w,int h,int a,int b){rect(x,y,w-1,1,a);rect(x,y,1,h-1,a);rect(x,y+h-1,w,1,b);rect(x+w-1,y,1,h,b);}
static void bevel(int x,int y,int w,int h,int c,int in){rect(x+1,y+1,w-2,h-2,c);frame(x,y,w,h,in?DARK:LIGHT,in?LIGHT:DARK);}
static void xorr(int x,int y,int w,int h){if(w<=0||h<=0)return;SetDrMd(rp,2);SetAPen(rp,255);RectFill(rp,x+ox,y+oy,x+ox+w-1,y+oy+h-1);SetDrMd(rp,0);}
static void tri(int x,int y,int n,int dir,int c){int i;for(i=0;i<n;i++)if(dir==0)rect(x+n-1-i,y+i,1+2*i,1,c);else if(dir==1)rect(x+i,y+i,2*n-1-2*i,1,c);
  else if(dir==2)rect(x+n-1-i,y+n-1-i,1,1+2*i,c);else rect(x+i,y+i,1,2*n-1-2*i,c);}               /* 0 hoch 1 runter 2 links 3 rechts */
static void icon(int i,int x,int y,int dim){const u8*d=iconData+iconOff[i];for(;*d!=255;d+=4)rect(x+d[1],y+d[0],d[2],1,dim?DIM:d[3]);}
/* Farben laden; hinten im 256er-Bereich liegen die Farben der Abspiellinie (XOR) */
static void useTheme(int n){static u32 t[2+51+2+10+2+49+2];u32*p=t;int i;const u32*c=theme[n].c;
#define RGB(v) {u32 _v=(v);*p++=(_v>>16&255)*0x1010101;*p++=(_v>>8&255)*0x1010101;*p++=(_v&255)*0x1010101;}
  *p++=16<<16;for(i=0;i<16;i++)RGB(c[i]);
  *p++=3<<16|17;RGB(0xee4444);RGB(0x000000);RGB(0xffffff);
  if(depth>4){*p++=16<<16|240;for(i=0;i<16;i++)RGB(c[BTX]);}
  *p=0;
  if(g16((u8*)GfxBase+20)>=39)LoadRGB32((u8*)scr+44,t);
  else{static u16 o[32];for(i=0;i<32;i++){u32 v=i<16?c[i]:i==17?0xee4444:i==19?0xffffff:0;o[i]=(v>>12&0xf00)|(v>>8&0xf0)|(v>>4&15);}LoadRGB4((u8*)scr+44,o,depth>4?32:20);}
}
/* passende RTG-Aufloesung suchen; 0 = keine. Native Monitore haben Kennungen unter 0x00100000 */
static u32 findMode(int w,int h,int*bw,int*bh){u32 id=~0UL,best=0;long bs=0x7fffffff;static u8 d[96];
  if(g16((u8*)GfxBase+20)<36)return 0;
  while((id=NextDisplayInfo(id))!=~0UL){int mw,mh,md;long s;
    if(id<0x100000)continue;
    mset(d,0,sizeof d);if(GetDisplayInfoData(0,d,88,0x80001000,id)<34)continue;
    md=g16(d+16);mw=(s16)g16(d+30)-(s16)g16(d+26)+1;mh=(s16)g16(d+32)-(s16)g16(d+28)+1;
    if(md!=8||mw<640||mh<480)continue;
    s=(mw>w?mw-w:(w-mw)*4)+(mh>h?mh-h:(h-mh)*4);
    if(s<bs){bs=s;best=id;*bw=mw;*bh=mh;}}
  return best;}
/* alle brauchbaren RTG-Aufloesungen (256 Farben), nach Groesse sortiert */
#define NMODE 30
static s16 md[NMODE][2]; static int nMd; static char mdN[NMODE][16];
static void listModes(void){u32 id=~0UL;int i,j;static u8 d[96];nMd=0;if(g16((u8*)GfxBase+20)<36)return;
  while((id=NextDisplayInfo(id))!=~0UL&&nMd<NMODE){int w,h;lg("id ",id);if(id<0x100000)continue;mset(d,0,sizeof d);if(GetDisplayInfoData(0,d,88,0x80001000,id)<34)continue;
    w=(s16)g16(d+30)-(s16)g16(d+26)+1;h=(s16)g16(d+32)-(s16)g16(d+28)+1;if(g16(d+16)!=8||w<640||h<480||w>2048||h>1600)continue;
    for(i=0;i<nMd&&(md[i][0]!=w||md[i][1]!=h);i++);if(i<nMd)continue;
    for(i=nMd;i>0&&(md[i-1][0]>w||(md[i-1][0]==w&&md[i-1][1]>h));i--){md[i][0]=md[i-1][0];md[i][1]=md[i-1][1];}md[i][0]=w;md[i][1]=h;nMd++;}
  for(i=0;i<nMd;i++){char*p=mdN[i];int k;for(k=0;k<2;k++){int v=md[i][k];char b[6];j=0;do b[j++]='0'+v%10;while(v/=10);while(j)*p++=b[--j];if(!k){*p++=' ';*p++='x';*p++=' ';}}*p=0;}}
static u8 ta[8];
static int openScr(int w,int h,int chips){
  static const u16 pens[]={DARK,LIGHT,TXT,LIGHT,DARK,TC,DARK,PANEL,TXT,TXT,PANEL,DARK,0xffff};u32 id,t[32];int n=0;
  *(const char**)ta="simpletracker.font";p16(ta+4,fd[UI].h);ta[6]=0;ta[7]=0x60;
  
#ifndef V_NOCHIP
  if(g16((u8*)GfxBase+20)>=39)SetChipRev(~0UL);
#endif
       /* AGA voll einschalten, macht sonst erst SetPatch */
  SW=w;SH=h;id=chips?0:findMode(w,h,&SW,&SH);rtg=id!=0;depth=rtg?8:4;
#ifdef BIGTEST
  SW=800;SH=600;id=0x29004;
#else
  if(!rtg){SW=640;SH=512;id=0x29004;}
#endif
#define TG(a,b) t[n++]=(a),t[n++]=(u32)(b)
  lg("best ",id);for(;;){n=0;TG(0x80000021,0);TG(0x80000022,0);TG(0x80000023,SW);TG(0x80000024,SH);TG(0x80000025,depth);TG(0x80000028,"Simple Tracker");
#ifndef V_NOFONT
    TG(0x8000002b,ta);
#endif
   TG(0x8000002d,15);
    TG(0x80000032,id);TG(0x80000036,0);TG(0x80000038,1);TG(0x80000039,1);
#ifndef V_NOPENS
    TG(0x8000003a,pens);
#endif
   TG(0x80000040,1);t[n]=0;
    scr=OpenScreenTagList(0,t);if(scr||!rtg)break;rtg=0;depth=4;SW=640;SH=512;id=0x29004;}
  return scr!=0;}
static P port0;
static int openWin(int i,int x,int y,int w,int h,const char*title){Win*q=&wn[i];u8 nw[48];int tool=i!=MAIN&&i<POP,bt=tool?fd[UI].h+3:0,bb=tool?2:0,bl=tool?4:0;
  w+=2*bl;h+=bt+bb;if(w>SW)w=SW;if(h>SH)h=SH;if(x<0)x=0;if(y<0)y=0;if(x+w>SW)x=SW-w;if(y+h>SH)y=SH-h;
  mset(nw,0,48);p16(nw,x);p16(nw+2,y);p16(nw+4,w);p16(nw+6,h);nw[8]=0xff;nw[9]=0xff;
  p32(nw+14,i==MAIN?0x31900:i>=POP?0x30800:0x3100e);*(const char**)(nw+26)=title;p32(nw+30,(u32)scr);p16(nw+46,15);
  q->w=OpenWindow(nw);if(!q->w)return 0;
  q->rp=*(P*)((u8*)q->w+50);q->ox=((u8*)q->w)[54];q->oy=((u8*)q->w)[55];q->iw=(s16)g16((u8*)q->w+8)-q->ox-((u8*)q->w)[56];q->ih=(s16)g16((u8*)q->w+10)-q->oy-((u8*)q->w)[57];
  if(i==MAIN){ModifyIDCMP(q->w,0x608);port0=*(P*)((u8*)q->w+86);}else{*(P*)((u8*)q->w+86)=port0;ModifyIDCMP(q->w,0x608);}
  if(curRp==q->rp)curRp=0;
  return 1;}
static void closeWin(int i){Win*q=&wn[i];if(!q->w)return;
  if(i!=MAIN){u8*m,*nx;Forbid();for(m=*(u8**)((u8*)port0+20);(nx=*(u8**)m);m=nx)if(*(P*)(m+44)==q->w){Remove(m);ReplyMsg(m);}
    *(P*)((u8*)q->w+86)=0;ModifyIDCMP(q->w,0);Permit();}
  if(curRp==q->rp)curRp=0;
  CloseWindow(q->w);q->w=0;q->rp=0;if(cwin==i)to(MAIN);}
/* klickbare Flaechen */
typedef struct {s16 x,y,w,h;u8 win,rep;s16 cmd,arg;} Zone;
static Zone zn[320]; static int nz;
static void zclr(int w){int i,k=0;for(i=0;i<nz;i++)if(zn[i].win!=w)zn[k++]=zn[i];nz=k;}
static void zcmd(int cmd){int i,k=0;for(i=0;i<nz;i++)if(zn[i].cmd!=cmd||zn[i].win!=cwin)zn[k++]=zn[i];nz=k;}
static void zone(int cmd,int arg,int x,int y,int w,int h,int rep){int i;Zone*z;for(i=0;i<nz;i++)if(zn[i].win==cwin&&zn[i].cmd==cmd&&zn[i].arg==arg)break;
  if(i==nz){if(nz==320)return;nz++;}z=&zn[i];z->x=x;z->y=y;z->w=w;z->h=h;z->win=cwin;z->rep=rep;z->cmd=cmd;z->arg=arg;}
static const Zone*zhit(int w,int X,int y){int i;for(i=nz-1;i>=0;i--){Zone*z=&zn[i];int x=w==MAIN&&z->win==VIEW?X-INW:X;if((z->win==w||(w==MAIN&&z->win==VIEW))&&x>=z->x&&x<z->x+z->w&&y>=z->y&&y<z->y+z->h)return z;}return 0;}
/* Knopf mit Text, Wertfeld mit Pfeilen, Auswahlfeld */
static void btn(int cmd,int arg,int x,int y,int w,int h,const char*s,int on){bevel(x,y,w,h,on?ACC:PANEL,on);txc(UI,x+2,y+(h-fd[UI].h+1)/2,w-4,s,on?DARK:TXT);zone(cmd,arg,x,y,w,h,0);}
static void spinVal(int x,int y,int w,const char*v){rect(x+1,y+1,w-15,15,FLD);txc(UI,x+2,y+3,w-17,v,LCD);}
static void spin(int cmd,int x,int y,int w,const char*v){frame(x,y,w,17,DARK,LIGHT);spinVal(x,y,w,v);
  rect(x+w-14,y+1,13,15,PANEL);rect(x+w-14,y+1,1,15,DARK);rect(x+w-13,y+8,12,1,DARK);tri(x+w-11,y+3,4,0,TXT);tri(x+w-11,y+11,4,1,TXT);
  zone(cmd,1,x+w-14,y,14,8,1);zone(cmd,-1,x+w-14,y+8,14,9,1);zone(cmd,0,x,y,w-14,17,0);}
static void drop(int cmd,int arg,int x,int y,int w,const char*v,int on){bevel(x,y,w,17,PANEL,0);txw(UI,x+5,y+3,w-21,v,on?TXT:TXT);tri(x+w-13,y+7,4,1,TXT);zone(cmd,arg,x,y,w,17,0);}
