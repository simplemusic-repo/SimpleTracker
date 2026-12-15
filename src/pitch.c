/* ---------- Tonhoehe eines Samples erkennen (nur Ganzzahlen) ----------
   Das Sample wird mit sich selbst verglichen, um l Werte verschoben. Passt es wieder zusammen, ist l die Periode.
   Ergebnis in 1/256 Werten, 0 = keine klare Tonhoehe (Drums, Geraeusche). */
#define PLMAX 1100
/* genau: jeder Wert; -1024..1024, 1024 = genau gleich */
static int nsdf(const s8*x,int W,int l){s32 r=0,m=0;const s8*y=x+l;int i;for(i=0;i<W;i++){s16 a=x[i],b=y[i];r+=a*b;m+=a*a+b*b;}m>>=10;return m>0?(r>>5)*64/m:0;}
/* grob: jeder vierte Wert, die Energie aus der laufenden Summe e4. So bleibt es auf einem 68020 bei etwa einer Sekunde */
static int nsdf4(const s8*x,const s32*e4,int W,int l){s32 r=0,m=e4[W]+e4[l+W]-e4[l];const s8*y=x+l;int i;for(i=W>>2;i;i--){s16 a=*x,b=*y;r+=a*b;x+=4;y+=4;}m>>=10;return m>0?r*2/m:0;}
static int pitchOf(const s8*x,u32 n,u32 ls,u32 ll){static s16 v[PLMAX+2];static s32 e4[PLMAX+1030];int a,W,L,l,mx=0,best=0,k,j,d,q;
  if(ll&&n<3400){static s8 t[3400];u32 i,k=0;for(i=0;i<3400;i++){t[i]=x[k];if(++k>=ls+ll)k=ls;}x=t;n=3400;ls=ll=0;}                  /* kurze Schleife mehrmals hintereinander */
  if(n<900)return 0;a=ll>2000?ls:n/4;if(a>(int)n-900)a=0;W=((int)n-a)/2;if(W>1024)W=1024;L=(int)n-a-W-2;if(L>PLMAX)L=PLMAX;if(L<200)return 0;x+=a;W&=~3;
  for(l=0;l<4;l++)e4[l]=0;for(l=0;l<W+L;l++)e4[l+4]=e4[l]+x[l]*x[l];
  for(l=7;l<=L;l++)v[l]=nsdf4(x,e4,W,l);
  for(l=8;l<L;l++)if(v[l]>v[l-1]&&v[l]>=v[l+1]&&v[l]>mx)mx=v[l];
  if(mx<700)return 0;                                                              /* zu unruhig */
  for(l=8;l<L;l++)if(v[l]>v[l-1]&&v[l]>=v[l+1]&&v[l]*8>mx*7){best=l;break;}if(!best)return 0;
  /* an einem Vielfachen nachmessen, das macht die Messung genauer */
  for(k=1;(k+1)*best+k+4<L&&k<40;k++){}
  for(;k>0;k--){int c=k*best,m=-2000;j=0;d=k/2+2;if(d>best/3)d=best/3;if(d<2)d=2;for(l=c-d-1;l<=c+d+1;l++)if(l>6&&l<=L)v[l]=nsdf(x,W,l);for(l=c-d;l<=c+d;l++)if(l>7&&l<L&&v[l]>m){m=v[l];j=l;}if(m*20>mx*17&&v[j]>=v[j-1]&&v[j]>=v[j+1])break;}
  if(!k){k=1;j=best;}q=v[j-1]-2*v[j]+v[j+1];d=q?(v[j-1]-v[j+1])*128/q:0;
  return (j*256+d)/k;}
/* Abstand in Cent von der Periode p (1/256) zum naechsten C der Referenz 8287 Hz (C-2 = 65,4 / 130,8 ... Hz); -600..599, hoch = positiv */
static int centsC(int p){u32 r=(u32)p,c=126720/4;int o=0,s,k;                      /* 8287/65,41 = 126,7 Werte je Schwingung */
  c=32433;while(r>c*2){r>>=1;o--;}while(r<=c){r<<=1;o++;}                          /* r in (c, 2c]: Ton liegt 0..12 Halbtoene unter dem C darueber */
  for(s=0;s<12;s++)if(r*4096/(c>>2)>=(u32)semi[s]*4&&r*4096/(c>>2)<(u32)semi[s+1]*4)break;if(s>11)s=11;
  {int q=(int)(r*4096/(c>>2))/4;k=(q-semi[s])*100/(semi[s+1]-semi[s]);}k=-(s*100+k);return k<-600?k+1200:k;}
