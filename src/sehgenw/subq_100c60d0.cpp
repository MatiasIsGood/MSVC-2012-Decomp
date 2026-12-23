// @ 0x100c60d0 open 75% regalloc: original saves ebx (idx) and has a 4-byte frame pad; TLS base +8 is not kept separate; the MakeCall type is passed through a stack temp
// WvmEhMakeCrtCall(Tuple *dst, int idx, TUPINSERTFN insert, Tuple *where) from sehgenw.obj,
// following the 2005 reference (MSVC-2005-Decomp/c2/sehgenw.c): call the CRT/EH helper
// ssrCxxEHTokens[idx], insert the call after `where`, and define `dst` when it is a register.
struct Tuple;
struct tagSYMBOL;
struct SYMBase;
struct SYM;

struct TupleType {
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa154;                    // the void type, 0x8000
typedef void (__fastcall *TUPINSERTFN)(Tuple *, Tuple *);
extern TUPINSERTFN InsertAfter;

struct TLSSTATE {
    char field_0[0x12960];
    tagSYMBOL *ssrCxxEHTokens[1];
};
struct ThreadState { int field_0[2]; TLSSTATE state; };
extern __declspec(thread) ThreadState tls_0;

struct SYMBase { char field_0[0x10]; SYM *equivNext; };
struct SYM { char field_0[0xc]; SYMBase *base; char field_10[8]; Tuple *def; };

class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;         // 0x0c
    char field_d[3];
    TupleType type;             // 0x10
    char field_14[0x10];
    SYM *sym;                   // 0x24
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char,
                           TUPINSERTFN, Tuple *);
};

void SymSetSyDef(SYM *, Tuple *);

Tuple *__fastcall WvmEhMakeCrtCall(Tuple *dst, int idx, TUPINSERTFN insert, Tuple *where)
{
    TupleType ty = dst ? dst->type : g_103fa154;
    tagSYMBOL *token = tls_0.state.ssrCxxEHTokens[idx];
    Tuple *target = Tuple::MakeCodeAddr(0x505, token);
    Tuple *call = Tuple::MakeCall(0x545, ty, dst, target, 0, InsertAfter, where);
    if (dst && dst->kind == 1) {
        SYM *s = dst->sym;
        if (s->base->equivNext == 0)
            s->def = call;
        else
            SymSetSyDef(s, call);
    }
    return call;
}
