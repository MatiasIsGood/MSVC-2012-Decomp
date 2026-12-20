// OpenMP lowering: helpers that walk and rewrite the instruction list.
// Passing a TupleType by value builds the stack temporary the original shows
// (push ecx / mov [esp], eax), so TupleType here has the copy constructor of
// tuple.h; fleet/tuple_s060.h's TupleType does not, which is why this file
// declares its own Tuple rather than including the fleet header.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;

struct tagSYM {
    TupleType type;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *leaf,
                               void(__fastcall *insert)(Tuple *, Tuple *), Tuple *t);
    static Tuple *UseLeaf(Tuple *t);
};

// @ 0x101d9660 exact
Tuple *__fastcall OmpFindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode != 0x599)
            break;
    }
    return t;
}

// OmpDoBarrier (0x101d7cc0) is in doordered_ltcg.cpp.

// @ 0x101d7b20 open 87% schedule: the original pre-pushes the outer call's stack arguments around the inner call
void __fastcall OmpAddIntConstArg(Tuple *t, TupleType type, __int64 value)
{
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, type, Tuple::MakeIntConst(type, value), Tuple::InsertBefore, t);
    Tuple::InsertSrc2(t, Tuple::UseLeaf(tmp->dst));
}

// OmpDoOrdered (0x101d86d0) is in doordered_ltcg.cpp.
