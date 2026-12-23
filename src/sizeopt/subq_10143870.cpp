// SzoShortenToWord (sizeopt.obj): with /Os, shorten 32-bit instructions to 16 bits when the encoding is smaller.
// 2005 skeleton: MSVC-2005-Decomp/c2/sizeopt.c line 305 (10be0ae0).

struct tagBLOCK;
struct tagFUNC;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(unsigned b) : bits(b) {}
    __forceinline unsigned base() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned size() const { return bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x4
    unsigned long opcode;                           // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    unsigned char allocationFlags;                  // 0xe
    unsigned char field_f;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    tagSYM *sym;                                    // 0x24
    union {
        __int64 value;
        struct {
            int offset;
            union { int field_2c; tagSYM *valueSym; };
        };
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};

struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                                     // 0x18
};

struct tagFUNC {
    char pad_0[0x48];
    unsigned long firstLine;                        // 0x48
};

extern __declspec(thread) unsigned long tls_dcb0, tls_dcbc;
extern __declspec(thread) tagFUNC *tls_dccc;
int __fastcall SzoInstrChangeable(Tuple *, int);
int __fastcall SmdResizeWorthIt(Tuple *, int);
void __fastcall SzoResizeInstr(Tuple *, int);

// @ 0x10143870 open 73% regalloc: whole loop and both dst resize checks in place; the original has an ebp frame with the 0x10/8 size limits in two stack slots and puts SmdResizeWorthIt/SzoResizeInstr (cold) in separate blocks, this build keeps the limits as immediates and inlines the calls
void __fastcall SzoShortenToWord(tagBLOCK *b)
{
    Tuple *t = b->end->prev;
    while (t != b->first) {
        Tuple *src;
        Tuple *dst;
        unsigned cls = t->type.base();
        unsigned mask = 0xfff;
        unsigned sizeLimit = (cls == 0xc || cls == 0xd || cls == 0xe) ? 0x10u : 8u;
        if (t->kind != 0xd && (t->kind <= 0x10 || t->kind > 0x1b) && cls != 5 && cls != 0xf &&
            (t->type.bits & mask) <= sizeLimit &&
            ((src = t->src) == 0 || ((src->type.bits & mask) <= 8 && (src->type.bits & 0x1f000) != 0x5000))) {
            unsigned line = t->line;
            tls_dcbc = line;
            if (line != 0)
                tls_dcb0 = line + tls_dccc->firstLine;
            dst = t->dst;
            if (dst != 0 && ((1 << dst->kind) & 6) && dst->sym->def != 0 && (t->type.bits & mask) > 2 &&
                SzoInstrChangeable(t, 2) && SmdResizeWorthIt(t, 2))
                SzoResizeInstr(t, 2);
            dst = t->dst;
            if (dst != 0 && ((1 << dst->kind) & 6) && dst->sym->def != 0 && (t->type.bits & mask) > 4 &&
                SzoInstrChangeable(t, 4) && SmdResizeWorthIt(t, 4))
                SzoResizeInstr(t, 4);
        }
        t = t->prev;
    }
}

