// The final-value code on the exit path of a multi-exit loop (lur.obj).
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *prev;                    // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    void *field_24;                 // 0x24
    union {
        __int64 ival;               // 0x28
        struct { unsigned ivalLo; void *field_2c; };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, TupleType type, Tuple *where, Tuple *a, Tuple *b, Insert insert, Tuple *last);
    static Tuple *MakeLabel(void *label);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct tagLUR {
    unsigned char field_0[0x44];
    Tuple *step;                    // 0x44: the constant the induction variable grows by
    Tuple *iv;                      // 0x48
};

// A secondary induction variable of the loop.
struct tagSEC {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    unsigned field_8;
    unsigned field_c;               // 0x0c
    unsigned field_10;              // 0x10
    tagSEC *next;                   // 0x14
};

struct tagLOOP {
    unsigned char field_0[0x40];
    tagLUR *lur;                    // 0x40
    tagSEC *secondary;              // 0x44
};

#pragma pack(push, 1)
struct LabSsr { char pad[0x37]; Tuple *tuple; };
#pragma pack(pop)

// The line number of t. The assumption makes c2 read it as an unsigned (movzx), as the original does.
static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(line <= 0xffff);
    return line;
}

void *__fastcall newlabel();
void __fastcall RemoveFromBranchList(Tuple *tuple, Tuple *br);
void __fastcall AddToBranchList(Tuple *label, Tuple *br);
__int64 __cdecl allmul(__int64, __int64);

// The body src/lur/small.cpp matches: it leaves ecx alone, which the caller below relies on.
__declspec(noinline) int LurCanRenameSecondaryIV(tagSEC *sec)
{
    if (sec->field_c || sec->field_10)
        return 1;
    return 0;
}

// @ 0x101ad630 open 88% regalloc: the final-value code is reconstructed (label creation, branch-list relink, two stride+assign sequences with MakeTmpBinary/MakeUnary), but c2 assigns edi/esi/ebx differently and spills one stack slot less than the original
void __fastcall LurGenFinalValueCode(tagLOOP *loop, Tuple *br, Tuple *where, Tuple *val, int n)
{
    Tuple *last = 0;
    if (n != 0 || loop->secondary != 0) {
        void *lab = newlabel();
        Tuple *lt = Tuple::MakeLabel(lab);
        Tuple::InsertBefore(where, lt);
        lt->line = LineOf(where);
        RemoveFromBranchList(((struct LabSsr *)br->src->field_24)->tuple, br);
        br->src->field_24 = lt->field_2c;
        AddToBranchList(lt, br);
        last = lt;
        if (val != 0 && n > 0) {
            __int64 step = loop->lur->step->ival;
            Tuple *c = Tuple::MakeIntConst(val->type, (__int64)n * step);
            Tuple *t = Tuple::MakeTmpBinary(0x52c, val->type, Tuple::Copy(val, MEMPOOL_DEFAULT), c,
                                            Tuple::InsertAfter, last);
            t->line = LineOf(br);
            last = Tuple::MakeUnary(0x510, t->dst->type, Tuple::Copy(val, MEMPOOL_DEFAULT),
                                    Tuple::Copy(t->dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, t);
            last->line = LineOf(t);
        }
        Tuple *t1 = last;
        for (tagSEC *cc = loop->secondary; cc; cc = cc->next) {
            if (!LurCanRenameSecondaryIV(cc))
                continue;
            Tuple *iv = cc->iv;
            __int64 k = (__int64)(cc->field_10 == 0 ? n + 1 : n) * cc->step->ival;
            Tuple *c = Tuple::MakeIntConst(iv->type, k);
            Tuple *t = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), c,
                                            Tuple::InsertAfter, last);
            t->line = LineOf(t1);
            last = Tuple::MakeUnary(0x510, t->dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                    Tuple::Copy(t->dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, t);
            last->line = LineOf(t);
        }
    }
    Tuple::MakeBranch(0x547, TupleType(), where, 0, 0, Tuple::InsertAfter, last);
}
