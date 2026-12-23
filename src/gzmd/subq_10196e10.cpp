// build: ltcg
// Initialise the stack variables with 0xcccccccc (rep stosd form), gzmd.obj.
struct tagFUNC;
struct tagSYM {
    char field_0[0x34];
    void *field_34;             // 0x34
};
struct tagSYMBOL {
    char field_0[4];
    tagSYM *base;               // 0x04
};

class TupleType {
public:
    unsigned bits;              // 0x0
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
typedef void (*Insert)(Tuple *, Tuple *);
class Tuple {
public:
    int field_0;                // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    char field_d[3];
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    int field_1c;               // 0x1c
    int line;                   // 0x20
    tagSYMBOL *sym;             // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;               // 0x38
    int field_3c;               // 0x3c
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakePhysReg(unsigned, TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, Tuple *, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;             // 0xe4
    char field_e8[4];
    tagSYM *field_2c;           // only for the base check below
};

extern TupleType g_103fa6dc, g_103fa6e0;
extern int Debug_stackfill;
extern char *g_1003ef50;
void assert(char *, int);
void __fastcall RtcMDReloadRCXFromHomeLocation(tagFUNC *, Tuple *);

// @ 0x10196e10 open 78% regalloc: missing 8-byte frame alignment (and esp,-8), tuple helper argument order and register roles differ
Tuple *__fastcall RtcMDInsertStackInitialization(tagFUNC *f, Tuple *where, unsigned long size)
{
    if (f->flags & 0x80000)
        return where;
    if ((int)size <= 0)
        assert(g_1003ef50, 0x2a);
    int count = (int)size / 4;
    if ((int)size % 4 != 0)
        assert(g_1003ef50, 0x2b);

    Tuple *base = where;
    if ((f->flags & 0xa00000) != 0) {
        if (where->kind != 0x17 && (where->opcode != 0x13b || where->dst->kind != 2 ||
            where->dst->sym->base != (tagSYM *)f->field_2c->field_34))
            base = where;
        else if (where->kind != 0x17)
            base = where->prev;
    } else
        base = where;

    Tuple *lea = Tuple::MakeUnary(0x13b, Tuple::MakePhysReg(8, g_103fa6dc), g_103fa6dc,
                                 Tuple::MakePhysReg(5, g_103fa6dc), Tuple::InsertAfter, base);
    Tuple *movc = Tuple::MakeUnary(0x13b, Tuple::MakePhysReg(2, g_103fa6dc), g_103fa6dc,
                                  Tuple::MakeIntConst(g_103fa6dc, count), Tuple::InsertAfter, lea);
    Tuple *moveax = Tuple::MakeUnary(0x13b, Tuple::MakePhysReg(0x11, g_103fa6e0), g_103fa6e0,
                                    Tuple::MakeIntConst(g_103fa6e0, Debug_stackfill), Tuple::InsertAfter, movc);
    Tuple *stos = Tuple::MakeBinary(0x20f, g_103fa6e0, Tuple::MakePhysReg(8, g_103fa6dc),
                                   Tuple::MakePhysReg(0x11, g_103fa6e0),
                                   Tuple::MakePhysReg(8, g_103fa6dc), Tuple::InsertAfter, moveax);
    Tuple::AppendSrc(stos, Tuple::MakePhysReg(2, g_103fa6dc));
    Tuple::AppendDst(stos, Tuple::MakePhysReg(2, g_103fa6dc));
    RtcMDReloadRCXFromHomeLocation(f, stos);
    if (f->flags & 0xa00000)
        return where;
    return stos;
}
