# erzeugt fonts.h (Amiga-Schriften aus freien X11-Bitmaps) und icons.h
import subprocess,re,sys
from PIL import Image,ImageDraw
X='/usr/share/fonts/X11/'
F=[('ui',X+'75dpi/helvR10-ISO8859-1.pcf.gz'),('bold',X+'75dpi/helvB10-ISO8859-1.pcf.gz'),('small',X+'75dpi/helvR08-ISO8859-1.pcf.gz'),
   ('big',X+'75dpi/helvB14-ISO8859-1.pcf.gz'),('fix',X+'misc/6x13-ISO8859-1.pcf.gz')]
o=['/* erzeugt von gen.py - nicht von Hand aendern */']
for nm,f in F:
    raw=subprocess.run(f'zcat {f} | pcf2bdf',shell=True,capture_output=True).stdout.decode('latin-1')
    asc=int(re.search(r'FONT_ASCENT (\d+)',raw)[1]);desc=int(re.search(r'FONT_DESCENT (\d+)',raw)[1]);H=asc+desc
    G={}
    for m in re.finditer(r'ENCODING (\d+).*?DWIDTH (\d+).*?BBX (-?\d+) (-?\d+) (-?\d+) (-?\d+).*?BITMAP\n(.*?)ENDCHAR',raw,re.S):
        c,dw,w,h,bx,by=map(int,m.groups()[:6]);rows=[(int(r,16),len(r)*4) for r in m[7].split()]
        G[c]=(dw,w,h,bx,by,rows)
    # knapp machen: Zeilen oberhalb/unterhalb der benutzten abschneiden
    chars=list(range(32,256));bits=[[] for _ in range(H)];loc=[];sp=[];kern=[]
    pos=0
    for c in chars+[-1]:
        g=G.get(c) if c>=0 else G.get(63)
        if g is None: g=(G[32][0],0,0,0,0,[])
        dw,w,h,bx,by,rows=g
        if 128<=c<160: w=0;rows=[];h=0;bx=0
        loc.append((pos,w));sp.append(dw-bx);kern.append(bx)   # Vorschub = kern + space
        top=asc-by-h
        for y in range(H):
            r=0
            if top<=y<top+h: v,n=rows[y-top]; r=v>>(n-w) if w else 0
            bits[y].append((r,w))
        pos+=w
    mod=((pos+15)//16)*2
    data=b''
    for y in range(H):
        v=0
        for r,w in bits[y]: v=(v<<w)|r
        v<<=mod*8-pos; data+=v.to_bytes(mod,'big')
    o.append(f'static const u8 fd_{nm}[]={{'+','.join(map(str,data))+'};')
    o.append(f'static const u16 fl_{nm}[]={{'+','.join(f'{a},{b}' for a,b in loc)+'};')
    o.append(f'static const s16 fs_{nm}[]={{'+','.join(map(str,sp))+'};')
    o.append(f'static const s16 fk_{nm}[]={{'+','.join(map(str,kern))+'};')
    o.append(f'#define FD_{nm} {{fd_{nm},fl_{nm},fs_{nm},fk_{nm},{mod},{H},{asc},{G[77][0]},sizeof fd_{nm}}}')
    print(nm,'Hoehe',H,'Basis',asc,'Bytes',len(data),file=sys.stderr)
open('fonts.h','w',encoding='ascii').write('\n'.join(o)+'\n')
# ---- Icons 20x18, Stifte wie im Programm, 255 = durchsichtig
T,A,B,G_,Y,R,D,S=6,10,12,13,14,15,11,5
W,HH=20,18
ic=[]
def icon(n,fn):
    im=Image.new('L',(W,HH),255);fn(ImageDraw.Draw(im));ic.append((n,im))
def page(d,x=4,y=1):
    d.polygon([(x,y),(x+7,y),(x+11,y+4),(x+11,y+15),(x,y+15)],outline=T);d.line([(x+7,y),(x+7,y+4),(x+11,y+4)],fill=T)
def new(d): page(d);d.line([(9,8),(9,14)],fill=G_,width=2);d.line([(7,11),(12,11)],fill=G_,width=2)
def opn(d):
    d.polygon([(1,4),(2,3),(7,3),(8,5),(15,5),(15,8),(15,15),(1,15)],outline=T,fill=Y);d.polygon([(4,8),(18,8),(15,15),(1,15)],outline=T,fill=Y)
def disk(d):
    d.rectangle([2,2,16,16],outline=T,fill=B);d.rectangle([5,2,13,7],outline=T,fill=255);d.rectangle([10,3,11,6],fill=T);d.rectangle([4,10,14,16],outline=T,fill=255);d.line([(6,12),(12,12)],fill=D);d.line([(6,14),(12,14)],fill=D)
def sav(d): disk(d)
def sva(d):
    disk(d);d.rectangle([11,9,19,17],fill=255);d.line([(12,15),(18,9)],fill=Y,width=3);d.line([(11,17),(13,16)],fill=T)
def und(d):
    d.arc([5,4,17,15],190,90,fill=A,width=2);d.polygon([(1,7),(9,7),(5,12)],fill=A)
def cop(d):
    d.rectangle([2,1,11,11],outline=T);d.rectangle([7,6,17,16],outline=T,fill=255);
    for y in(9,11,13):d.line([(9,y),(15,y)],fill=B)
def pas(d):
    d.rectangle([2,3,13,16],outline=T,fill=Y);d.rectangle([5,1,10,4],outline=T,fill=255);d.rectangle([8,8,17,17],outline=T,fill=255)
    for y in(10,12,14):d.line([(10,y),(15,y)],fill=B)
def dele(d):
    d.line([(4,3),(15,14)],fill=R,width=3);d.line([(15,3),(4,14)],fill=R,width=3)
def spl(d):
    d.rectangle([1,6,8,12],outline=T,fill=G_);d.rectangle([11,6,18,12],outline=T,fill=G_);d.line([(9,1),(9,17)],fill=A,width=2)
def arw(d): d.polygon([(5,1),(5,14),(8,11),(10,16),(12,15),(10,10),(14,10)],outline=T,fill=255)
def pen(d):
    d.polygon([(2,16),(4,11),(13,2),(16,5),(7,14)],outline=T,fill=Y);d.line([(11,4),(14,7)],fill=T);d.polygon([(2,16),(3,13),(5,15)],fill=T);d.line([(13,3),(15,5)],fill=R,width=1)
def cut(d):
    d.line([(6,1),(12,11)],fill=T,width=2);d.line([(13,1),(7,11)],fill=T,width=2);d.ellipse([2,10,8,16],outline=R,width=2);d.ellipse([11,10,17,16],outline=R,width=2)
def glu(d):
    d.rectangle([8,1,11,4],outline=T,fill=R);d.polygon([(8,4),(11,4),(14,8),(5,8)],outline=T,fill=R);d.rectangle([5,8,14,16],outline=T,fill=Y);d.rectangle([7,10,12,13],fill=255)
def vtr(d):
    d.rectangle([1,2,9,5],fill=B);d.rectangle([11,2,18,5],fill=B);d.rectangle([4,7,14,10],fill=G_);d.rectangle([1,12,6,15],fill=Y);d.rectangle([8,12,18,15],fill=Y)
def vno(d):
    d.rectangle([1,1,6,16],outline=T)
    for y in(4,7,10,13):d.line([(1,y),(4,y)],fill=T)
    d.rectangle([8,3,12,5],fill=B);d.rectangle([11,8,17,10],fill=B);d.rectangle([8,13,14,15],fill=B)
def vpa(d):
    for i,y in enumerate((2,6,10,14)):
        for x,w in((1,4),(8,4),(14,4)):d.rectangle([x,y,x+w,y+1],fill=A if i==2 else T)
def smp(d):
    for x,h in zip(range(1,19,2),(2,5,8,4,7,3,5,2,1)):d.line([(x,9-h),(x,9+h)],fill=G_)
    d.line([(0,9),(19,9)],fill=T)
def ins(d):
    d.rectangle([1,3,18,14],outline=T)
    for x in(5,9,13):d.line([(x,8),(x,14)],fill=T)
    for x in(4,8,12):d.rectangle([x,4,x+2,9],fill=T)
def snd(d):
    for x,y in((3,5),(9,10),(15,7)):d.line([(x,1),(x,16)],fill=T);d.rectangle([x-2,y,x+2,y+3],fill=B)
def mac(d):
    page(d,1,1)
    for y in(7,9,11,13):d.line([(3,y),(9,y)],fill=D)
    d.polygon([(13,6),(19,11),(13,16)],fill=G_)
def sidi(d):
    d.rectangle([1,4,18,13],fill=T)
    for x in(3,7,11,15):d.rectangle([x,1,x+1,3],fill=D);d.rectangle([x,14,x+1,16],fill=D)
    d.line([(4,10),(4,7),(7,7),(7,10),(10,10),(10,7),(13,7),(13,10),(15,10)],fill=Y)
def stp(d):
    import math
    for k in range(8):
        a=k*math.pi/4;d.line([(9,9),(round(9+8*math.cos(a)),round(9+8*math.sin(a)))],fill=T,width=3)
    d.ellipse([3,3,15,15],fill=T);d.ellipse([7,7,11,11],fill=255)
def insp(d):
    d.rectangle([1,2,18,15],outline=T);d.rectangle([2,3,7,14],fill=A);d.line([(8,3),(8,14)],fill=T)
    for y in(5,8,11):d.line([(3,y),(6,y)],fill=T);d.line([(11,y),(16,y)],fill=D)
def mixi(d):
    for x,h,c in((2,9,G_),(6,13,G_),(10,6,G_),(14,11,G_)):
        d.rectangle([x,2,x+2,16],fill=T);d.rectangle([x,17-h,x+2,16],fill=c)
        if h>10:d.rectangle([x,17-h,x+2,18-h],fill=R)
for n,f in(('NEW',new),('OPEN',opn),('SAVE',sav),('SAVEAS',sva),('UNDO',und),('COPY',cop),('PASTE',pas),('DEL',dele),('SPLIT',spl),('ARROW',arw),('PEN',pen),('CUT',cut),('GLUE',glu),('VTR',vtr),('VNO',vno),('VPA',vpa),('SMP',smp),('INS',ins),('SND',snd),('MAC',mac),('MIX',mixi),('SID',sidi),('INSP',insp),('SET',stp)): icon(n,f)
# Transport
icon('TOP',lambda d:(d.rectangle([3,3,5,14],fill=T),d.polygon([(16,3),(16,14),(7,8.5)],fill=T)))
icon('REW',lambda d:(d.polygon([(9,3),(9,14),(2,8.5)],fill=T),d.polygon([(17,3),(17,14),(10,8.5)],fill=T)))
icon('FF',lambda d:(d.polygon([(2,3),(2,14),(9,8.5)],fill=T),d.polygon([(10,3),(10,14),(17,8.5)],fill=T)))
icon('LOOP',lambda d:(d.rounded_rectangle([2,4,17,14],4,outline=T,width=2),d.polygon([(8,1),(8,8),(13,4.5)],fill=T)))
icon('STOP',lambda d:d.rectangle([4,3,15,14],fill=T))
icon('PLAY',lambda d:d.polygon([(5,2),(5,15),(16,8.5)],fill=G_,outline=T))
icon('REC',lambda d:d.ellipse([4,3,15,14],fill=R,outline=T))
h=['/* erzeugt von gen.py: je Icon Laeufe y,x,Breite,Stift; 255 = Ende */','enum {'+','.join('I_'+n for n,_ in ic)+'};','static const u8 iconData[]={']
off=[];k=0
for n,im in ic:
    b=[]
    for y in range(HH):
        x=0
        while x<W:
            p=im.getpixel((x,y));x0=x
            while x<W and im.getpixel((x,y))==p:x+=1
            if p!=255:b+= [y,x0,x-x0,p]
    b.append(255);off.append(k);k+=len(b);h.append(','.join(map(str,b))+',')
h.append('0};');h.append('static const u16 iconOff[]={'+','.join(map(str,off))+'};')
open('icons.h','w').write('\n'.join(h)+'\n')
pal={6:(20,20,20),10:(255,170,40),12:(90,140,220),13:(80,180,90),14:(235,190,70),15:(215,80,70),11:(120,120,120),5:(0,0,0),255:(200,204,212)}
sh=Image.new('RGB',(W*12+26,HH*3+8),pal[255])
for i,(n,im) in enumerate(ic):
    for y in range(HH):
        for x in range(W):sh.putpixel((i%12*(W+2)+x+1,i//12*(HH+2)+y+1),pal[im.getpixel((x,y))])
sh.resize((sh.width*4,sh.height*4),0).save('icons.png')
