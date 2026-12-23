// build: /Zc:wchar_t-
// GSMakeProtectedCopy from gs.obj: make a "<name>$GSCopy" local and copy the parameter into it.

struct tagSYM;
struct tagSSR;

struct tagSYM {
    unsigned ty;                                   // 0x00
    tagSSR *ssr;                                   // 0x04
    char pad_8[0x24 - 8];
    tagSYM *field_24;                              // 0x24
    char pad_28[0x34 - 0x28];
    unsigned field_34;                             // 0x34
    tagSYM *field_38;                              // 0x38
};

#pragma pack(push, 1)
struct tagSSR {
    char pad_0[4];
    char *name;                                    // 0x04
    char pad_8[0x20 - 8];
    unsigned flags;                                // 0x20
    char pad_24[0x3b - 0x24];
    unsigned attr;                                 // 0x3b (packed)
};
#pragma pack(pop)

struct tagFUNC {
    char pad_0[0x18];
    void *symtab;                                  // 0x18
    char pad_1c[0xe4 - 0x1c];
    unsigned flags;                                // 0xe4
};

class Tuple {
public:
    void *vtable;                                  // 0x00
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    char pad_d[0x10 - 0xd];
    unsigned type;                                 // 0x10
    char pad_14[0x30 - 0x14];
    Tuple *dst;                                    // 0x30
    char pad_34[0x3c - 0x34];
    unsigned char field_3c;                        // 0x3c
    char pad_3d[0x49 - 0x3d];
    unsigned char field_49;                        // 0x49
};

struct TupleType {
    unsigned bits;
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

extern "C" {
void *__cdecl memset(void *, int, unsigned);
int __cdecl sprintf_s(char *, unsigned, const char *, ...);
}
char *getmem(unsigned pool, unsigned size);
void *newnametab(int pool, tagSYM *symtab, int a, int size, int b, int c, int d, unsigned e, int g);
void EquivType();
tagSYM *SymMakeUserVar(void *ssr);
tagSYM *SymMakeEquiv(tagSYM *sym, unsigned type, unsigned size, long off);
extern unsigned *SymExtractOpcode;
Tuple *MakeSym(unsigned op, unsigned type, tagSYM *s);
Tuple *MakeUnary(unsigned op, unsigned type, Tuple *src, void (__fastcall *ins)(Tuple *, Tuple *), Tuple *where);
Tuple *MakeTmpUnary(unsigned op, unsigned type, Tuple *src, void (__fastcall *ins)(Tuple *, Tuple *), Tuple *where);
Tuple *MakeMbUnary(unsigned op, unsigned type, Tuple *dst, Tuple *src, Tuple *count, void (__fastcall *ins)(Tuple *, Tuple *), Tuple *where);
Tuple *MakeIntConst(unsigned type, __int64 value);
Tuple *MakeExcept(unsigned op, Tuple *a);
Tuple *MakeIndir(unsigned op, unsigned type, tagSYM *sym, long off, Tuple *base, Tuple *index, unsigned reg, unsigned char size);
Tuple *MakeIntrinsic(unsigned op, unsigned type, int a, Tuple *b, Tuple *c, Tuple *d, int e, unsigned f,
                     void (__fastcall *ins)(Tuple *, Tuple *), Tuple *where);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
Tuple *AppendDst(Tuple *t, Tuple *a);
Tuple *AppendSrc(Tuple *t, Tuple *a);
void __fastcall GSMakeArrayPadIfNeeded(tagFUNC *f, tagSSR *ssr);
int __fastcall PogoMdIntrinIsCall(int op);
int __fastcall CgiIntrinProducesFlow(int op);
Tuple *__fastcall PogoSetCallIntrInfo(Tuple *call, int info);
int __fastcall LoGetCorrectOprAlignment(unsigned type, int align);
void p2type();
extern unsigned g_103e79b4, g_103e79b8;
extern char g_10016808[], g_10016810[];
struct TlsGs {
    char pad_0[0x10734];
    int field_10734;                               // 0x10734
    char pad_10738[0x1074c - 0x10738];
    int field_1074c;                               // 0x1074c
};
extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;
static __forceinline TlsGs *Tls() { return (TlsGs *)((void **)__readfsdword(0x2c))[tls_index]; }

// @ 0x1016e610 open 61% regalloc: prologue registers differ (original: sym in ebx, leaf in esi), frame 4 bytes short, TLS reloaded per use there; the rare Intrinsic/alignment path is approximated from the listing
void __fastcall GSMakeProtectedCopy(tagFUNC *f, Tuple *where, tagSYM *sym, Tuple *leaf, Tuple *unused, Tuple **effect)
{
    unsigned attrLow = sym->ssr->attr & 0x1f;
    unsigned cls = (leaf->type >> 0xc) & 0x1f;
    int size;
    tagSYM *cs;
    tagSYM *cp;
    tagSYM *eq;
    Tuple *src;
    unsigned ty;
    char *nm;

    f->flags |= 1;
    if (cls == 6 || cls == 7)
        size = sym->ty & 0xfff;
    else
        size = leaf->type & 0xfff;
    cs = (tagSYM *)newnametab(0, (tagSYM *)f->symtab, attrLow, size, 1, 0, 1, sym->ssr->flags & 0x44000000, 0);
    if (sym->ssr->name != 0) {
        char *suffix = "GSCopy";
        unsigned n = 0;
        char *p = sym->ssr->name;
        while (*p++)
            n++;
        p = suffix;
        while (*p++)
            n++;
        n += 2;
        nm = (char *)getmem(0, n);
        sprintf_s(nm, n, "%s$%s", sym->ssr->name, suffix);
        cs->ssr->name = nm;
    }
    cp = SymMakeUserVar(cs);
    sym->field_38 = cp;
    ty = cp->ty;
    eq = SymMakeEquiv(cp, ty, ty & 0xfff, 0);
    src = MakeSym(SymExtractOpcode[eq->ty >> 0xc], ty, eq);
    if (((ty >> 0xc) & 0x1f) == 6 || ((ty >> 0xc) & 0x1f) == 7) {
        if (size < 0x1000) {
            Tuple *sz = MakeIntConst(0x2004, ty & 0xfff);
            MakeMbUnary(0x525, ty, src, leaf, sz, InsertBefore, where);
        } else {
            Tuple *a1, *a2, *a3, *call;
            src = MakeSym(SymExtractOpcode[eq->ty >> 0xc], g_103e79b4, eq);
            a1 = MakeTmpUnary(0x50d, g_103e79b4, src, InsertBefore, where);
            src = MakeSym(SymExtractOpcode[sym->ty >> 0xc], g_103e79b4, sym);
            a2 = MakeTmpUnary(0x50d, g_103e79b4, src, InsertBefore, where);
            a3 = MakeTmpUnary(0x50d, g_103e79b4, MakeIntConst(0x2004, size), InsertBefore, where);
            call = MakeIntrinsic(0xac, g_103e79b4, 0, a1->dst, a2->dst, a3->dst, 0, 0, InsertBefore, where);
            if (PogoMdIntrinIsCall(0xac) != 0 || CgiIntrinProducesFlow(0xac) != 0)
                PogoSetCallIntrInfo(call, 0)->field_49 |= 0x20;
            if (leaf != where) {
                Tuple *p1 = MakeTmpUnary(0x50d, g_103e79b4,
                                        MakeIntConst(g_103e79b4, LoGetCorrectOprAlignment(8, 8)),
                                        InsertBefore, where);
                Tuple *p2 = MakeTmpUnary(0x50d, g_103e79b4,
                                        MakeIntConst(g_103e79b4, LoGetCorrectOprAlignment(size, 8)),
                                        InsertBefore, where);
                AppendSrc(p1, p2->dst);
                AppendSrc(call, p1->dst);
            }
            if (Tls()->field_10734 != 0) {
                if (PogoMdIntrinIsCall(0xac) != 0 || CgiIntrinProducesFlow(0xac) != 0) {
                    Tls()->field_1074c = 1;
                    PogoSetCallIntrInfo(call, 0)->field_49 |= 0x20;
                }
            }
        }
    } else {
        MakeUnary(0x510, ty, src, InsertBefore, where);
    }
    {
        unsigned lty = leaf->type;
        if (lty != g_103e79b8) {
            Tuple *ef = MakeExcept(0x577, *(Tuple **)&g_103e79b8);
            ef->field_3c |= 2;
            AppendDst(ef, leaf);
            InsertBefore(where, ef);
            return;
        }
        if (*effect == 0) {
            Tuple *ef = MakeExcept(0x577, *(Tuple **)&g_103e79b8);
            ef->field_3c |= 2;
            *effect = ef;
        }
        AppendDst(*effect, leaf);
        GSMakeArrayPadIfNeeded(f, sym->ssr);
    }
}


