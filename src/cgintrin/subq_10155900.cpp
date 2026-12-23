// @ 0x10155900 open 71% regalloc: the four flag branches and their helper calls are placed, but the original duplicates them per branch with its own registers and cold layout; the branch bodies are only partly decoded
// Rewrites the indirect operands of an MMX/SSE intrinsic call (cgintrin.obj).
struct tagSYM;
struct tagSYMBOL;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    char field_e[2];
    TupleType type;                // 0x10
    char field_14[4];
    Tuple *prev;                   // 0x18
    unsigned field_1c;             // 0x1c
    char field_20[4];
    tagSYM *sym;                   // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static void ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void PrependDst(Tuple *, Tuple *);
    static void UnlinkSrc(Tuple *, Tuple *);
};
extern TupleType g_103fa5e8;
extern int g_1001b240;
void assert(int);
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *LoForceOprToType(Tuple *, Tuple *, TupleType, void (__fastcall *)(Tuple *, Tuple *));

static __forceinline Tuple *ForcedIndir(Tuple *instr, Tuple *base, Tuple *pas, unsigned long op,
                                        Tuple **tmpOut)
{
    Tuple *tmp = LoMakeTmpVarReg(g_103fa5e8);
    *tmpOut = tmp;
    Tuple *x = Tuple::MakeUnary(0x13b, g_103fa5e8, tmp,
                                LoForceOprToType(base, instr, g_103fa5e8, Tuple::InsertBefore),
                                Tuple::InsertBefore, instr);
    Tuple *ind = Tuple::MakeIndir(op, instr->type, pas != 0 ? pas->sym : 0, 0, tmp, 0, 0xff, 0);
    return ind;
}

void __fastcall CgiMMIntrinHandleIndirs(int kind, int flags, Tuple *a, Tuple *b, int c, Tuple ** const d)
{
    Tuple *tmp;
    if ((flags & 0x80) != 0) {
        Tuple *base = a->src;
        Tuple *pas = b->src->next;
        if (pas != 0 && pas->kind != 0xb)
            pas = pas->next;
        Tuple *ind = ForcedIndir(a, base, pas, 0x4fe, &tmp);
        Tuple::ReplaceSrc(a, base, ind);
    } else if ((flags & 0x100) != 0) {
        Tuple *base = a->dst;
        Tuple *pas = a->dst->next;
        if (pas != 0 && pas->kind != 0xb)
            pas = pas->next;
        Tuple *ind = ForcedIndir(a, base, pas, 0x4fe, &tmp);
        if (pas != 0) {
            Tuple::RemoveDst(a, pas);
            Tuple::RemoveSrc(a, base);
            Tuple::PrependDst(a, ind);
        }
    } else if ((flags & 4) != 0) {
        Tuple *base = a->src->next;
        Tuple *pas = b->src->next->next;
        if (pas != 0 && pas->kind != 0xb)
            pas = pas->next;
        Tuple *ind = ForcedIndir(a, base, pas, 0x4ff, &tmp);
        Tuple::UnlinkSrc(a, base);
        Tuple::RemoveSrc(a, pas);
        Tuple::PrependDst(a, ind);
    } else if ((flags & 0x400000) != 0) {
        Tuple *base = a->src;
        Tuple *arg = base->next->next;
        Tuple *pas = arg->next;
        if (pas != 0 && pas->kind != 0xb)
            pas = pas->next;
        Tuple *ind = ForcedIndir(a, base, pas, 0x4ff, &tmp);
        Tuple::UnlinkSrc(a, arg);
        Tuple::RemoveSrc(a, pas);
        Tuple::PrependDst(a, ind);
    }
}



