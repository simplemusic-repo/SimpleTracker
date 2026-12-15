"""ELF (ld -r) -> Amiga-Hunk"""
import sys,struct
secs=[(".text","CODE"),(".data","DATA"),(".bss","BSS")]
def hunk(o):
    d=open(o,'rb').read(); sh,=struct.unpack_from('>I',d,32); n,si=struct.unpack_from('>HH',d,48)
    S=[list(struct.unpack_from('>10I',d,sh+40*i)) for i in range(n)]
    st=S[si][4]; nm=lambda b,o: d[b+o:d.index(b'\0',b+o)].decode()
    N=[nm(st,s[0]) for s in S]; idx={N.index(a):i for i,(a,_) in enumerate(secs)}
    sy=next(s for s in S if s[1]==2); syms=[struct.unpack_from('>IIIBBH',d,sy[4]+16*i) for i in range(sy[5]//16)]
    FL={'CODE':(0x3e9,0),'DATA':(0x3ea,0),'BSS':(0x3eb,0),'DATA_C':(0x3ea,1),'CODE_C':(0x3e9,1),'BSS_C':(0x3eb,1)}
    body=[];sizes=[]
    for k,(a,t) in enumerate(secs):
        s=S[N.index(a)]; ty,chip=FL[t]; L=(s[5]+3)//4; sizes.append(L|(0x40000000 if chip else 0)); b=struct.pack('>II',ty,L)
        if ty!=0x3eb:
            data=bytearray(d[s[4]:s[4]+s[5]].ljust(L*4,b'\0')); rel={}
            for r in S:
                if r[1]==4 and r[7]==N.index(a):
                    for q in range(r[4],r[4]+r[5],12):
                        of,inf,ad=struct.unpack_from('>IIi',d,q); y=syms[inf>>8]
                        if inf&255 in(4,5):
                            assert y[5]==N.index(a); v=y[1]+ad-of; struct.pack_into('>i' if inf&255==4 else '>h',data,of,v); continue
                        if inf&255!=1 or y[5] not in idx: raise Exception(('reloc',a,hex(of),inf&255,nm(S[sy[6]][4],y[0])))
                        struct.pack_into('>I',data,of,(y[1]+ad)&0xffffffff); rel.setdefault(idx[y[5]],[]).append(of)
            b+=data
            if rel:
                b+=struct.pack('>I',0x3ec)
                for h,v in sorted(rel.items()): b+=struct.pack(f'>II{len(v)}I',len(v),h,*sorted(v))
                b+=struct.pack('>I',0)
        body.append(b+struct.pack('>I',0x3f2))
    return struct.pack('>IIIII',0x3f3,0,len(secs),0,len(secs)-1)+struct.pack(f'>{len(secs)}I',*sizes)+b''.join(body)

open(sys.argv[2],'wb').write(hunk(sys.argv[1]))
