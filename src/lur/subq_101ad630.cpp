// @ 0x101ad630 open
// Final-value code on the exit path of a multi-exit loop (lur.obj): a label is put
// in front of the exit, the branch is moved onto it, and the induction variables
// get their closing values.

struct tagSYM;
struct tagSYMBOL;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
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
    int field_1c;
    unsigned short line;                             // 0x20
    unsigned short field_22;
    tagSYM *sym;                                     // 0x24
    union {
        __int64 value;                               // 0x28: of an integer constant
        struct { int field_28; tagSYM *indirectSym; };  // 0x2c
    };
    Tuple *src;                                      // 0x30
    Tuple *dst;                                      // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *test,
                             Tuple *setter, void (*insert)(Tuple *, Tuple *), Tuple *where);
    static void RemoveFromBranchList(Tuple *list, Tuple *t);
    static Tuple *AddToBranchList(Tuple *a, Tuple *b);
};

struct tagSEC;
struct tagLUR;

struct tagLOOP {
    tagLOOP *next;
    char pad_4[0x10];
    void *header;                                    // 0x14
    void *latch;                                     // 0x18
    char pad_1c[0x24];
    tagLUR *lur;                                     // 0x40
    tagSEC *secondaryIvs;                            // 0x44
};

// The loop unroller's record of the loop, as far as this function reads it.
struct tagLUR {
    char pad_0[0x44];
    Tuple *stride;                                   // 0x44
    Tuple *iv;                                       // 0x48
};

// A secondary induction variable.
struct tagSEC {
    Tuple *iv;                                       // 0x0
    Tuple *stride;                                   // 0x4
    char pad_8[4];
    int field_c;                                     // 0xc
    int field_10;                                    // 0x10
    tagSEC *next;                                    // 0x14
};

#pragma pack(push, 1)
struct LabelSymbol {
    char pad_0[0x37];
    Tuple *target;                                   // 0x37
};
#pragma pack(pop)

enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_JUMP = 0x547 };

tagSYMBOL *__fastcall newlabel();
int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);

static __forceinline void setSourceLine(Tuple *t, unsigned line)
{
    __assume(line <= 0xffff);
    t->line = (unsigned short)line;
}

// `iv = iv + k` after `after`, with the line of `line`; returns the store.
void __fastcall LurGenFinalValueCode(tagLOOP *loop, Tuple *br, Tuple *exitLabel, Tuple *val, int n)
{
    if (n == 0 && loop->secondaryIvs == 0)
        return;
    {
        tagSYMBOL *lab = newlabel();
        Tuple *label = Tuple::MakeLabel(lab);
        Tuple::InsertBefore(exitLabel, label);
        setSourceLine(label, exitLabel->line);
        Tuple::RemoveFromBranchList(((LabelSymbol *)br->src->sym)->target, br);
        br->src->sym = label->indirectSym;
        Tuple::AddToBranchList(label, br);
        Tuple *last = label;
        if (val != 0 && n > 0) {
            Tuple *c = Tuple::MakeIntConst(val->type, (__int64)n * loop->lur->stride->value);
            Tuple *t = Tuple::MakeTmpBinary(OP_ADD, val->type, Tuple::Copy(val, MEMPOOL_DEFAULT), c,
                                            Tuple::InsertAfter, last);
            setSourceLine(t, br->line);
            Tuple *value = t->dst;
            last = Tuple::MakeUnary(OP_ASSIGN, value->type, Tuple::Copy(val, MEMPOOL_DEFAULT),
                                    Tuple::Copy(value, MEMPOOL_DEFAULT), Tuple::InsertAfter, t);
            setSourceLine(last, t->line);
        }
        for (tagSEC *cc = loop->secondaryIvs; cc; cc = cc->next) {
            if (!LurCanRenameSecondaryIV(cc))
                continue;
            Tuple *iv = cc->iv;
            __int64 k = (cc->field_10 == 0 ? n + 1 : n) * cc->stride->value;
            Tuple *kc = Tuple::MakeIntConst(iv->type, k);
            Tuple *t = Tuple::MakeTmpBinary(OP_ADD, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), kc,
                                            Tuple::InsertAfter, last);
            setSourceLine(t, last->line);
            Tuple *value = t->dst;
            last = Tuple::MakeUnary(OP_ASSIGN, value->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                    Tuple::Copy(value, MEMPOOL_DEFAULT), Tuple::InsertAfter, t);
            last->line = t->line;
        }
        Tuple::MakeBranch(OP_JUMP, 0, exitLabel, 0, 0, Tuple::InsertAfter, last);
    }
}
