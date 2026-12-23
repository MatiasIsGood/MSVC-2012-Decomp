// build: ltcg
// lur.obj: LurSimplePreprocessDo - a do-loop dividing or remaining by a loop-invariant
// positive constant IV has its type retyped to unsigned.

struct tagBLOCK;
struct tagLOOP;
struct tagLUR;
struct Tuple;

enum TyBaseType { TyInteger = 2 };

class TupleType {
public:
    union {
        unsigned bits;
        struct { unsigned width : 12; unsigned base : 5; unsigned rest : 15; };
    };
    TupleType() : bits(0) {}
    TupleType(TyBaseType base, unsigned short width) { Init(base, width, 0xfff); }
    void Init(TyBaseType, unsigned short, unsigned);
    void SetType(TupleType t) { bits = (bits & 0xfffe0000) | (t.bits & 0x1ffff); }
};

#pragma pack(push, 1)
struct Tuple {
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    int opcode;             // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    char field_e[2];        // 0x0e
    TupleType type;         // 0x10
    char field_14[0x14];    // 0x14
    __int64 ival;           // 0x28
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
};
struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    char field_4[0x18];     // 0x04
    Tuple *first;           // 0x1c
    Tuple *end;             // 0x20
};
struct tagLUR {
    char field_0[0x38];     // 0x00
    Tuple *init;            // 0x38
    char field_3c[4];       // 0x3c
    Tuple *limit;           // 0x40
    Tuple *step;            // 0x44
    Tuple *iv;              // 0x48
};
struct tagLOOP {
    char field_0[0x14];     // 0x00
    tagBLOCK *header;       // 0x14
    tagBLOCK *latch;        // 0x18
    char field_1c[0x24];    // 0x1c
    tagLUR *lur;            // 0x40
    char field_44[8];       // 0x44
    unsigned char flags_4c; // 0x4c
};
#pragma pack(pop)

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short width, unsigned mask)
{
    bits = ((base & 31) << 12) | (width & mask);
}

// @ 0x10086d00 open 85% regalloc: iv/ty swap stack slots and the zero register (esi vs edi), the retype mask is kept in a register here, and the profile orders the blocks differently
void __fastcall LurSimplePreprocessDo(tagLOOP *lp)
{
    tagLUR *lur = lp->lur;
    TupleType ty;
    Tuple *iv;
    tagBLOCK *b;
    Tuple *t;

    if (lur == 0)
        return;
    if (!(lp->flags_4c & 2))
        return;
    iv = lur->iv;
    if ((iv->type.bits & 0x1f000) != 0x1000)
        return;
    if (!(lur->init->kind == 7 && lur->init->ival >= 0 && lur->step->ival > 0)) {
        if (lur->limit->kind != 7)
            return;
        if (lur->limit->ival < 0)
            return;
        if (lur->step->ival >= 0)
            return;
    }
    ty = TupleType(TyInteger, (unsigned short)(iv->type.bits & 0xfff));
    for (b = lp->header; b != (tagBLOCK *)lp->latch->next; b = b->next) {
        for (t = b->first->next; t != b->end; t = t->next) {
            if ((t->flags & 1) == 0)
                continue;
            if (t->opcode < 0x534)
                continue;
            if (t->opcode <= 0x535) {
                if ((t->type.bits & 0x1f000) != 0x1000)
                    continue;
                if (((iv->type.bits ^ t->type.bits) & 0xfff) != 0)
                    continue;
                Tuple *c = t->src;
                if (!((Tuple::CmpLeafs(c, iv) == 0 && c->next->kind == 7 && c->next->ival > 0) ||
                      (Tuple::CmpLeafs(c->next, iv) == 0 && c->kind == 7 && c->ival > 0)))
                    continue;
            } else if (t->opcode == 0x537) {
                if ((t->type.bits & 0x1f000) != 0x1000)
                    continue;
                if (((iv->type.bits ^ t->type.bits) & 0xfff) != 0)
                    continue;
            } else
                continue;
            t->type.SetType(ty);
            t->dst->type.SetType(ty);
            t->src->type.SetType(ty);
            t->src->next->type.SetType(ty);
        }
    }
}
