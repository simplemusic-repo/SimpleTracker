# erzeugt sidpre.h: 256 Presets in sechs Gruppen
import itertools
K='wave pw pwd pwr osc2 arp flt cut res fen ftm drop dur sp atk okt'.split()
D=dict(wave=2,pw=50,pwd=0,pwr=2,osc2=0,arp=0,flt=0,cut=100,res=0,fen=100,ftm=10,drop=0,dur=0,sp=1,atk=0,okt=1)
P=[]
def p(g,n,env,vib=(0,0,0),**k):
    d=dict(D);d.update(k);assert len(n.encode('latin-1'))<=21,n;P.append((g,n,d,env,vib))
W=[('Puls schmal',dict(wave=2,pw=14,pwd=8,pwr=2)),("Puls",dict(wave=2,pw=28,pwd=14,pwr=2)),('Rechteck',dict(wave=2,pw=50,pwd=0)),('Säge',dict(wave=1)),('Dreieck',dict(wave=0)),
   ('Dreieck-Puls',dict(wave=4,pw=40,pwd=20,pwr=2)),('Säge-Puls',dict(wave=5,pw=55,pwd=22,pwr=2)),('PWM',dict(wave=2,pw=50,pwd=40,pwr=3))]
ab=dict(zip([w[0] for w in W],['Puls eng','Puls','Rechteck','Säge','Dreieck','Drei-Puls','Säge-Puls','PWM']))
# Bass: 8 Wellen x 6
for n,w in W:
    n=ab[n]
    p('Bass','Bass %s rund'%n,(0,0,64,6),okt=0,flt=1,cut=42,res=15,**w)
    p('Bass','Bass %s Biss'%n,(0,22,34,6),okt=0,flt=1,cut=34,res=55,fen=145,ftm=12,**w)
    p('Bass','Bass %s Acid'%n,(0,30,40,4),okt=0,flt=1,cut=28,res=88,fen=158,ftm=20,**w)
    p('Bass','Bass %s fett'%n,(0,0,64,8),okt=0,osc2=2,flt=1,cut=62,res=20,**w)
    p('Bass','Bass %s Sub'%n,(0,18,48,8),okt=0,osc2=3,flt=1,cut=50,res=10,**w)
    p('Bass','Bass %s Slap'%n,(0,14,18,3),okt=0,atk=1,flt=1,cut=58,res=35,fen=130,ftm=6,**w)
# Lead: 8 x 6
for n,w in W:
    n=ab[n]
    p('Lead','Lead %s Solo'%n,(1,14,48,14),(12,5,8),flt=1,cut=92,res=10,**w)
    p('Lead','Lead %s breit'%n,(2,0,64,18),osc2=1,**w)
    p('Lead','Lead %s Quinte'%n,(1,20,44,12),osc2=4,flt=1,cut=86,res=20,**w)
    p('Lead','Lead %s nasal'%n,(1,10,50,10),(10,6,6),flt=2,cut=66,res=45,**w)
    p('Lead','Lead %s Sync'%n,(0,25,40,12),osc2=6,flt=1,cut=90,res=35,fen=120,ftm=24,**w)
    p('Lead','Lead %s hoch'%n,(1,16,42,14),(8,6,10),okt=2,atk=1,**w)
# Pads: 8 x 4
for n,w in W:
    n=ab[n]; w2=dict(w)
    if w.get('pwd'): w2['pwr']=1
    p('Pad','Pad %s weich'%n,(40,0,64,60),osc2=1,flt=1,cut=58,res=8,**w2)
    p('Pad','Pad %s schwebt'%n,(30,60,50,80),osc2=2,flt=1,cut=74,res=35,**w2)
    p('Pad','Pad %s Hauch'%n,(60,0,64,90),osc2=1,flt=3,cut=56,res=15,**w2)
    p('Pad','Pad %s tief'%n,(35,0,64,50),osc2=3,flt=1,cut=48,res=20,**w2)
# Arps: 14 Akkorde x 4 Klaenge
A=['Dur','Moll','Oktave','Quinte','Dur Okt','Moll Okt','Sus4','Dur7','Moll7','Maj7','Verm.','Überm.','Dur 6','Moll 6']
T=[('Puls',(0,40,36,12),dict(wave=2,pw=25,pwd=12,pwr=2,sp=1)),('Säge',(0,25,28,10),dict(wave=1,flt=1,cut=60,res=50,fen=130,ftm=14,sp=2)),
   ('PWM',(2,0,64,20),dict(wave=2,pw=50,pwd=38,pwr=3,sp=3,flt=1,cut=90,res=10)),('Chip',(0,14,10,5),dict(wave=4,pw=45,sp=1,okt=2))]
for i,a in enumerate(A):
    for n,e,w in T: p('Arp','Arp %s %s'%(a,n),e,arp=i+1,**w)
# Plucks: 8 x 4
for n,w in W:
    n=ab[n]
    p('Pluck','Pluck %s kurz'%n,(0,12,0,4),flt=1,cut=80,res=10,fen=115,ftm=6,**w)
    p('Pluck','Pluck %s Harfe'%n,(0,55,0,20),osc2=1,**w)
    p('Pluck','Pluck %s Klick'%n,(0,18,0,6),atk=1,okt=2,**w)
    p('Pluck','Pluck %s Filt'%n,(0,28,0,8),flt=1,cut=30,res=72,fen=165,ftm=10,**w)
# Drums: 40
N=(0,0,64,0)
def dr(n,**k): p('Drums',n,N,**k)
dr('Bassdrum weich',wave=0,drop=70,dur=14,okt=0);dr('Bassdrum hart',wave=0,drop=100,dur=12,atk=1,okt=0);dr('Bassdrum kurz',wave=2,drop=100,dur=6,okt=0);dr('Bassdrum lang',wave=0,drop=85,dur=28,okt=0);dr('Bassdrum Klick',wave=2,drop=60,dur=9,atk=1,okt=0)
dr('Bassdrum tief',wave=0,drop=40,dur=20,okt=0,flt=1,cut=40,res=30);dr('Bassdrum Disko',wave=1,drop=100,dur=11,okt=0,flt=1,cut=50,res=30);dr('Bassdrum Techno',wave=4,pw=60,drop=100,dur=18,okt=0)
dr('Snare',wave=2,atk=2,dur=11,flt=2,cut=76,res=25);dr('Snare knackig',wave=2,atk=2,dur=7,pw=30);dr('Snare lang',wave=0,atk=2,dur=20,flt=3,cut=50,res=10);dr('Snare trocken',wave=3,dur=6,flt=2,cut=70,res=40)
dr('Snare tief',wave=0,atk=2,dur=13,okt=0,flt=1,cut=78,res=20);dr('Snare hell',wave=3,dur=9,flt=3,cut=80,res=20);dr('Snare Gate',wave=3,dur=15,flt=1,cut=84,res=45);dr('Snare Rock',wave=2,atk=2,dur=15,drop=30)
dr('HiHat zu',wave=3,dur=3,flt=3,cut=94,res=10);dr('HiHat spitz',wave=3,dur=2,flt=3,cut=100,res=30);dr('HiHat weich',wave=3,dur=4,flt=2,cut=92,res=20);dr('HiHat Metall',wave=2,osc2=5,okt=2,dur=3,flt=3,cut=92,res=30)
dr('HiHat offen',wave=3,dur=16,flt=3,cut=92,res=10);dr('HiHat offen lang',wave=3,dur=28,flt=3,cut=96,res=20);dr('HiHat offen Metall',wave=2,osc2=5,okt=2,dur=18,flt=3,cut=88,res=40);dr('Shaker',wave=3,dur=6,flt=2,cut=98,res=60)
dr('Tom hoch',wave=0,drop=35,dur=14,okt=2);dr('Tom mitte',wave=0,drop=35,dur=17);dr('Tom tief',wave=0,drop=40,dur=22,okt=0,atk=1);dr('Tom Puls',wave=2,pw=35,drop=45,dur=15,flt=1,cut=60,res=30);dr('Tom Synth',wave=1,drop=70,dur=18,flt=1,cut=62,res=55)
dr('Clap',wave=3,dur=10,flt=2,cut=62,res=70);dr('Clap kurz',wave=3,dur=5,flt=2,cut=66,res=80);dr('Rimshot',wave=2,pw=20,osc2=5,okt=2,dur=3);dr('Kuhglocke',wave=2,osc2=4,okt=2,dur=12,flt=2,cut=80,res=50)
dr('Becken',wave=3,dur=45,flt=3,cut=86,res=15);dr('Becken Metall',wave=1,osc2=5,okt=2,dur=40,flt=3,cut=84,res=30);dr('Laser',wave=1,osc2=6,drop=100,dur=22,flt=1,cut=90,res=50);dr('Laser kurz',wave=2,pw=30,drop=100,dur=8,okt=2)
dr('Glocke',wave=0,osc2=5,dur=60);dr('Explosion',wave=3,okt=0,dur=70,flt=1,cut=40,res=40,fen=150,ftm=50);dr('Wind',wave=3,dur=80,flt=2,cut=50,res=88,fen=70,ftm=60)
EN=[('Puls eng', 'Narrow'), ('Drei-Puls', 'Tri-Pls'), ('Säge-Puls', 'Saw-Pls'), ('Rechteck', 'Square'), ('Dreieck', 'Tri'), ('Säge', 'Saw'), ('Puls', 'Pulse'), ('Pl.', 'Pl.'), ('rund', 'Round'), ('Biss', 'Bite'), ('fett', 'Fat'), ('breit', 'Wide'), ('Quinte', 'Fifth'), ('nasal', 'Nasal'), ('hoch', 'High'), ('weich', 'Soft'), ('schwebt', 'Float'), ('Hauch', 'Breath'), ('tief', 'Low'), ('Dur Okt', 'Maj Oct'), ('Moll Okt', 'Min Oct'), ('Dur 6', 'Maj Inv'), ('Moll 6', 'Min Inv'), ('Dur7', 'Dom7'), ('Moll7', 'Min7'), ('Dur', 'Major'), ('Moll', 'Minor'), ('Oktave', 'Octave'), ('Verm.', 'Dim'), ('Überm.', 'Aug'), ('kurz', 'Short'), ('Harfe', 'Harp'), ('Klick', 'Click'), ('Bassdrum', 'Kick'), ('hart', 'Hard'), ('lang', 'Long'), ('Disko', 'Disco'), ('knackig', 'Snappy'), ('trocken', 'Dry'), ('hell', 'Bright'), ('zu', 'Closed'), ('spitz', 'Sharp'), ('offen', 'Open'), ('Metall', 'Metal'), ('mitte', 'Mid'), ('Kuhglocke', 'Cowbell'), ('Becken', 'Cymbal'), ('Glocke', 'Bell')]
def en(n):
    """englischer Name, Wort fuer Wort"""
    w=[];
    while n:
        for a,b in EN:
            if n==a or n.startswith(a+' '): w.append(b);n=n[len(a):].lstrip();break
        else: h=n.split(' ',1);w.append(h[0]);n=h[1] if len(h)>1 else ''
    n=' '.join(w);assert len(n)<=21,n;return n
G=['Bass','Lead','Pad','Arp','Pluck','Drums'];P.sort(key=lambda q:G.index(q[0]))
assert len(P)==256,len(P);assert len({q[1] for q in P})==256;assert len({(tuple(q[2].values()),q[3],q[4]) for q in P})==256
o=['/* erzeugt von sidgen.py */','#define NSG 6','#define NSP 256','static const char*const sidG[NSG]={%s};'%','.join('"%s"'%g for g in G)]
a=[0]
for g in G:a.append(a[-1]+sum(q[0]==g for q in P))
o.append('static const s16 sidA[NSG+1]={%s};'%','.join(map(str,a)))
o.append('static const struct {const char*n;Sid s;u8 e[4],v[3];} sidP[NSP]={')
for g,n,d,e,v in P:o.append(' {T2("%s","%s"),{1,%s},{%d,%d,%d,%d},{%d,%d,%d}},'%(en(n),n,','.join(str(d[k]) for k in K),*e,*v))
o.append('};');open('sidpre.h','w',encoding='utf-8').write('\n'.join(o)+'\n');assert len({en(q[1]) for q in P})==256;print(a,[en(q[1]) for q in P][::9])
