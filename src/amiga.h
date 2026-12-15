/* Schlanke Systemaufrufe ohne SDK */
typedef void*P;
static P SysBase,DosBase,IntBase,GfxBase;
#define C "cc","memory"
#define NI __attribute__((noinline))
#define LIB(b) register P _a6 asm("a6")=(b)
#define R(t,n,r,v) register t n asm(r)=(t)(v)
#define RET register u32 _d0 asm("d0")
#define J(o) "jsr %%a6@(" #o ":W)"
NI static u32 AllocMem(u32 n,u32 f){LIB(SysBase);R(u32,d0,"d0",n);R(u32,d1,"d1",f);asm volatile(J(-198):"+r"(d0),"+r"(d1):"r"(_a6):"a0","a1",C);return d0;}
NI static void FreeMem(P p,u32 n){LIB(SysBase);R(P,a1,"a1",p);R(u32,d0,"d0",n);asm volatile(J(-210):"+r"(d0),"+r"(a1):"r"(_a6):"a0","d1",C);}
NI static u32 AvailMem(u32 f){LIB(SysBase);R(u32,d1,"d1",f);RET;asm volatile(J(-216):"=r"(_d0),"+r"(d1):"r"(_a6):"a0","a1",C);return _d0;}
NI static P OpenLibrary(const char*s,u32 v){LIB(SysBase);R(const char*,a1,"a1",s);R(u32,d0,"d0",v);asm volatile(J(-552):"+r"(d0),"+r"(a1):"r"(_a6):"a0","d1",C);return (P)d0;}
#define F_A1(name,o) NI static u32 name(P x){LIB(SysBase);R(P,a1,"a1",x);RET;asm volatile(J(o):"=r"(_d0),"+r"(a1):"r"(_a6):"a0","d1",C);return _d0;}
#define F_A0(name,o) NI static u32 name(P x){LIB(SysBase);R(P,a0,"a0",x);RET;asm volatile(J(o):"=r"(_d0),"+r"(a0):"r"(_a6):"a1","d1",C);return _d0;}
#define F_D0(name,o) NI static u32 name(u32 x){LIB(SysBase);R(u32,d0,"d0",x);asm volatile(J(o):"+r"(d0):"r"(_a6):"a0","a1","d1",C);return d0;}
F_A1(CloseLibrary,-414) F_A1(FindTask,-294) F_A1(ReplyMsg,-378) F_A1(CloseDevice,-450) F_A1(AddPort,-354)
F_A0(WaitPort,-384) F_A0(GetMsg,-372)
F_D0(Wait,-318) F_D0(AllocSignal,-330) F_D0(FreeSignal,-336)
NI static void Signal(P t,u32 m){LIB(SysBase);R(P,a1,"a1",t);R(u32,d0,"d0",m);asm volatile(J(-324):"+r"(d0),"+r"(a1):"r"(_a6):"a0","d1",C);}
NI static void AddIntServer(u32 n,P i){LIB(SysBase);R(P,a1,"a1",i);R(u32,d0,"d0",n);asm volatile(J(-168):"+r"(d0),"+r"(a1):"r"(_a6):"a0","d1",C);}
NI static void RemIntServer(u32 n,P i){LIB(SysBase);R(P,a1,"a1",i);R(u32,d0,"d0",n);asm volatile(J(-174):"+r"(d0),"+r"(a1):"r"(_a6):"a0","d1",C);}
NI static P SetIntVector(u32 n,P i){LIB(SysBase);R(P,a1,"a1",i);R(u32,d0,"d0",n);asm volatile(J(-162):"+r"(d0),"+r"(a1):"r"(_a6):"a0","d1",C);return (P)d0;}
NI static void Disable(void){LIB(SysBase);asm volatile(J(-120)::"r"(_a6):"d0","d1","a0","a1",C);}
NI static void Enable(void){LIB(SysBase);asm volatile(J(-126)::"r"(_a6):"d0","d1","a0","a1",C);}
NI static u32 OpenDevice(const char*s,u32 u,P io,u32 f){LIB(SysBase);R(const char*,a0,"a0",s);R(u32,d0,"d0",u);R(P,a1,"a1",io);R(u32,d1,"d1",f);asm volatile(J(-444):"+r"(d0),"+r"(d1),"+r"(a0),"+r"(a1):"r"(_a6):C);return d0;}
#define D1(name,o) NI static u32 name(u32 x){LIB(DosBase);R(u32,d1,"d1",x);RET;asm volatile(J(o):"=r"(_d0),"+r"(d1):"r"(_a6):"a0","a1",C);return _d0;}
#define D2(name,o) NI static u32 name(u32 x,u32 y){LIB(DosBase);R(u32,d1,"d1",x);R(u32,d2,"d2",y);RET;asm volatile(J(o):"=r"(_d0),"+r"(d1):"r"(_a6),"r"(d2):"a0","a1",C);return _d0;}
#define D3(name,o) NI static s32 name(u32 x,P y,u32 z){LIB(DosBase);R(u32,d1,"d1",x);R(P,d2,"d2",y);R(u32,d3,"d3",z);RET;asm volatile(J(o):"=r"(_d0),"+r"(d1):"r"(_a6),"r"(d2),"r"(d3):"a0","a1",C);return _d0;}
D1(Close,-36) D1(UnLock,-90) D1(CreateDir,-120) D1(DeleteFile,-72)
D2(Open,-30) D2(Lock,-84) D2(Examine,-102) D2(ExNext,-108) D2(Rename,-78)
D3(Read,-42) D3(Write,-48)
NI static P OpenScreen(P n){LIB(IntBase);R(P,a0,"a0",n);RET;asm volatile(J(-198):"=r"(_d0),"+r"(a0):"r"(_a6):"a1","d1",C);return (P)_d0;}
NI static P OpenWindow(P n){LIB(IntBase);R(P,a0,"a0",n);RET;asm volatile(J(-204):"=r"(_d0),"+r"(a0):"r"(_a6):"a1","d1",C);return (P)_d0;}
NI static void CloseScreen(P n){LIB(IntBase);R(P,a0,"a0",n);asm volatile(J(-66):"+r"(a0):"r"(_a6):"a1","d0","d1",C);}
NI static void CloseWindow(P n){LIB(IntBase);R(P,a0,"a0",n);asm volatile(J(-72):"+r"(a0):"r"(_a6):"a1","d0","d1",C);}
NI static P OpenFont(P n){LIB(GfxBase);R(P,a0,"a0",n);RET;asm volatile(J(-72):"=r"(_d0),"+r"(a0):"r"(_a6):"a1","d1",C);return (P)_d0;}
NI static void LoadRGB4(P vp,const u16*t,int n){LIB(GfxBase);R(P,a0,"a0",vp);R(const u16*,a1,"a1",t);R(s32,d0,"d0",n);asm volatile(J(-192):"+r"(a0),"+r"(a1),"+r"(d0):"r"(_a6):"d1",C);}
NI static void SetAPen(P rp,int n){LIB(GfxBase);R(P,a1,"a1",rp);R(s32,d0,"d0",n);asm volatile(J(-342):"+r"(a1),"+r"(d0):"r"(_a6):"a0","d1",C);}
NI static void RectFill(P rp,int x0,int y0,int x1,int y1){LIB(GfxBase);R(P,a1,"a1",rp);R(s32,d0,"d0",x0);R(s32,d1,"d1",y0);R(s32,d2,"d2",x1);R(s32,d3,"d3",y1);asm volatile(J(-306):"+r"(a1),"+r"(d0),"+r"(d1):"r"(_a6),"r"(d2),"r"(d3):"a0",C);}
NI static void WaitBlit(void){LIB(GfxBase);asm volatile(J(-228)::"r"(_a6):"d0","d1","a0","a1",C);}
NI static void BltBitMap(P s,int sx,int sy,P d,int dx,int dy,int w,int h,int mint,int mask){LIB(GfxBase);R(P,a0,"a0",s);R(s32,d0,"d0",sx);R(s32,d1,"d1",sy);R(P,a1,"a1",d);R(s32,d2,"d2",dx);R(s32,d3,"d3",dy);R(s32,d4,"d4",w);R(s32,d5,"d5",h);R(s32,d6,"d6",mint);R(s32,d7,"d7",mask);R(P,a2,"a2",0);
 asm volatile(J(-30):"+r"(a0),"+r"(a1),"+r"(d0),"+r"(d1):"r"(_a6),"r"(d2),"r"(d3),"r"(d4),"r"(d5),"r"(d6),"r"(d7),"r"(a2):C);}
