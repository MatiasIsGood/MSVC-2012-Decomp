// @ 0x10171010 open 76% regalloc: every call and block is present but leaf/size/b/d live in other registers and slots; the Init argument and frame size differ
// Makes a memory-reference leaf address bytes [off, off+size) of what it addressed (optimize.obj).
struct tagSYM;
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
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    unsigned lflags;               // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union { tagSYM *sym; struct { unsigned char mark; char markPad[3]; }; };  // 0x24
    void *pas;                     // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    unsigned char align;           // 0x3c
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *Copy(Tuple *, int);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};
struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                    // 0x18
};
void DetachInstrMemRefRegs(Tuple *);
Tuple *UseLeaf(Tuple *);
void *ItfNewPAS(void *, long, int);
void ChangeLeafType(Tuple *);
void Init(int, int, void *, long);
tagSYM *SymMakeEquiv(tagSYM *, int, long);
Tuple *OptCleanupHelper(Tuple *, int, int);
void UnlinkSrc(Tuple *, Tuple *);
void AppendSrc(Tuple *, Tuple *);
extern __declspec(thread) int tls_f6f8;   // optimisation phase

void OptModifyAddr(Tuple *leaf, int size, long off)
{
    switch (leaf->kind) {
    case 2:                    // TK_SYM
        leaf->sym = SymMakeEquiv(leaf->sym, size, off);
        break;
    case 6: {                  // TK_INDIR
        Tuple *b = leaf->src;
        TupleType bt = b->type;
        Tuple *d;
        Tuple *k;
        Tuple *n;
        Tuple *s;
        int savedPhase;
        unsigned low;
        int al;

        if (!((1 << b->kind) & 6) || (d = b->sym->def) == 0 || d->mark != 2) {
            k = Tuple::MakeIntConst(bt, off);
            n = Tuple::MakeTmpBinary(0x52c, bt, b, k, 0, 0);
            if (!((1 << n->kind) & 0xffe)) {
                DetachInstrMemRefRegs(n);
                n->mark = 2;
            }
        } else {
            if (d->opcode == 0x510) {
                s = d->src;
                UnlinkSrc(d, s);
                k = Tuple::MakeIntConst(bt, off);
                n = Tuple::MakeTmpBinary(0x52c, bt, s, k, 0, 0);
                if (!((1 << n->kind) & 0xffe)) {
                    DetachInstrMemRefRegs(n);
                    n->mark = 2;
                }
                AppendSrc(d, n);
            } else {
                k = Tuple::MakeIntConst(bt, off);
                d = Tuple::MakeTmpBinary(0x52c, bt, d, k, 0, 0);
                if (!((1 << d->kind) & 0xffe)) {
                    DetachInstrMemRefRegs(d);
                    d->mark = 2;
                }
            }
            savedPhase = tls_f6f8;
            tls_f6f8 = 3;
            n = OptCleanupHelper(d, 0, 1);
            tls_f6f8 = savedPhase;
        }
        if (!((1 << n->kind) & 0xffe)) {
            d = n->dst;
            if ((1 << d->kind) & 0xffe) {
                if (d->lflags & 0x10)
                    d = Tuple::Copy(d, 0);
                d->lflags |= 0x10;
            }
            n = d;
        }
        leaf->pas = ItfNewPAS(leaf->pas, off, size);
        n->lflags |= 0x80;
        leaf->src = n;
        low = (1u << (leaf->align - 1)) | off;
        low = ~(low - 1) & low;
        al = 0;
        while ((low >>= 1) != 0)
            al++;
        leaf->align = al + 1;
        break;
    }
    }
    Init((leaf->type.bits >> 12) & 0x1f, size, 0, off);
    ChangeLeafType(leaf);
}

