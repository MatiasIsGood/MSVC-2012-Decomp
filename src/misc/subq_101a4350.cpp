// @ 0x101a4350 open 87%
// misc.obj: MscCxxGetSDMUSrc - the source tuple of an SDMU instruction; when
// the symbol is a C++ one its definition tree is replicated first.

class Tuple;
struct tagSYM {
    char field_0[8];
    int field_8;                   // 0x08
    char field_c[0xc];
    Tuple *field_18;               // 0x18: heads a list of tuples
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    union { Tuple *prev; Tuple *ud_link; };   // 0x18
    void *block;                   // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    tagSYM *field_24;              // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    int field_3c;                  // 0x3c

    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
};

Tuple *MakeTmpVar(TupleType type);
void InsertBefore(Tuple *, Tuple *);
void FreeList(Tuple *);
Tuple *SduReplicateDeftree(Tuple *def, Tuple *src, Tuple **first, Tuple **last);

static __forceinline int IsRegKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

Tuple *__fastcall MscCxxGetSDMUSrc(Tuple *t, Tuple *where)
{
    Tuple *first, *last;
    Tuple *tmp = 0;
    if (t->kind != 6 && IsRegKind(t->kind) && t->field_24->field_18) {
        Tuple *copy = SduReplicateDeftree(t->field_24->field_18->dst, t->field_24->field_18, &first, &last);
        if (IsRegKind(copy->kind) && copy->field_24->field_8 == 3 && copy->field_24->field_18 == 0 &&
            first == last && first->opcode == 0x510)
            Tuple::InsertListAfter(t->field_24->field_18, first, 0);
        else
            FreeList(copy);
    } else {
        Tuple *src = t->src;
        if (!src || !IsRegKind(src->kind) || src->field_24->field_18 == 0)
            return t;
        if (t->dst && (!IsRegKind(t->dst->kind) || t->dst->field_24->field_18 == 0))
            return t;
        tmp = MakeTmpVar(t->type);
        Tuple::MakeUnary(0x510, t->type, tmp, t, InsertBefore, where);
    }
    return tmp;
}
