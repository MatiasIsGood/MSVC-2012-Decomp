// @ 0x1015d730 open 75%
// SduHoistTuple from sdsu.obj: give t's result a home of its own (a user variable
// for aggregates, else a non-tree temp) so the tree edge to its single use is cut.
// Logic from the 2005 source of the same name, with the 2012 helper calls.

struct SSR;
struct SYM;

struct TY {
    unsigned size : 12;
    unsigned cls  : 5;
    unsigned rest : 15;
};

class Tuple {
public:
    char pad_0[0x10];
    TY type;         // 0x10
    char pad_14[0x10];
    SYM *sym;        // 0x24
    char pad_28[0xc];
    Tuple *dst;      // 0x34
};

struct SYM {
    char pad_0[0xb];
    unsigned char fl7; // 0x0b
};

struct MODULE {
    char pad_0[0x18];
    SSR **symtab;      // 0x18
};

extern __declspec(thread) MODULE *tls_dcd0;

void *__fastcall newnametab(SSR **symtab, int kind, unsigned size,
    int a1, int a2, int a3, int a4, int a5);
Tuple *__fastcall MakeUserVar(void *ssr);
Tuple *__fastcall MakeTmpVar(TY ty);
Tuple *__fastcall FindUse(Tuple *t, Tuple **useLeaf);
void __fastcall ReplaceDst(Tuple *t, Tuple *dst, Tuple *nl);
Tuple *__fastcall UseLeaf(Tuple *nl);
SYM *__fastcall SymMakeEquiv(SYM *sym, TY ty, unsigned size, int zero);
void __fastcall ReplaceSrc(Tuple *user, Tuple *old, Tuple *nl);
void __fastcall InsertBefore(Tuple *pos, Tuple *nl);
void __fastcall Unlink(Tuple *t);
void __fastcall Free(Tuple *t);

void __fastcall SduHoistTuple(Tuple *t)
{
    Tuple *dl = t->dst;
    TY ty = t->type;
    Tuple *nl;
    Tuple *user;
    union { Tuple *p; __int64 align8; } useLeaf;
    SYM *s;

    if (ty.cls == 6 || ty.cls == 7) {
        void *ssr = newnametab(tls_dcd0->symtab, 6, ty.size, 1, 0, 4, 0, 0);
        nl = MakeUserVar(ssr);
    } else {
        nl = MakeTmpVar(dl->type);
    }
    s = nl->sym;
    s->fl7 |= 4;
    user = FindUse(t, &useLeaf.p);
    ReplaceDst(t, dl, nl);
    nl = UseLeaf(nl);
    if (useLeaf.p != 0) {
        nl->sym = SymMakeEquiv(nl->sym, useLeaf.p->type, useLeaf.p->type.size, 0);
        nl->type = useLeaf.p->type;
        if (user == 0) {
            InsertBefore(useLeaf.p, nl);
            Unlink(useLeaf.p);
            Free(useLeaf.p);
        } else {
            ReplaceSrc(user, useLeaf.p, nl);
        }
    }
}
