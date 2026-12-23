// GSOptCheckOffsetAndScale (gs.obj): decompose an address operand into symbol, offset and scale.
// Recursive over the definition of a register operand; the constants found are folded into *poffset / *pscale.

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
        __int64 value;                              // 0x28
        struct {
            int offset;
            union { int field_2c; tagSYM *valueSym; };
        };
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
};

struct tagSYM {
    unsigned type;                                  // 0
    char pad_4[0x14];
    Tuple *field_18;                                // 0x18
};

__int64 __fastcall FixIval(TupleType, __int64);

// @ 0x1009b0d0 open 84% regalloc: whole shape in place (switch dispatch matches, both allshl and the allmul on offset); the ADD type-check block, the second opcode switch in the mul path and the pscale allmul tail are not reproduced, and the frame differs (original sub esp,0xc + push ebx)
int __fastcall GSOptCheckOffsetAndScale(Tuple *t, tagSYM **psym, unsigned __int64 *poffset, unsigned __int64 *pscale)
{
    unsigned char kind = t->kind;
    if (kind == 7) {
        *poffset = t->value;
        return 1;
    }
    if (kind == 2) {
        *psym = t->sym;
        return 1;
    }
    if (!((1 << kind) & 6))
        return 0;
    Tuple *def = t->sym->field_18;
    if (!def)
        return 0;
    switch (def->opcode) {
    case 0x514:
        *psym = t->sym;
        return 1;
    case 0x52c:
        if (!((1 << def->dst->type.base()) & 0x1e) || !((1 << def->src->type.base()) & 0x1e))
            return 0;
        if (!GSOptCheckOffsetAndScale(def->src, psym, poffset, pscale))
            return 0;
        *pscale = (unsigned __int64)FixIval(def->type, (__int64)(*pscale * *poffset));
        return 1;
    case 0x52e: {
        Tuple *a = def->src;
        Tuple *b = a->next;
        Tuple *k;
        if (a->kind == 7)
            k = a;
        else
            k = b;
        if (k->kind != 7)
            return 0;
        if (!GSOptCheckOffsetAndScale(k, psym, poffset, pscale))
            return 0;
        *poffset *= (unsigned __int64)k->value;
        if (*psym == 0) {
            *poffset = (unsigned __int64)FixIval(def->type, (__int64)*poffset);
        } else {
            if ((__int64)k->value < 0) {
                *poffset += (unsigned __int64)k->value;
            } else if ((unsigned __int64)k->value < 0x40) {
                *poffset <<= k->value;
                if (*psym != 0)
                    *pscale <<= k->value;
            }
            *pscale = (unsigned __int64)FixIval(def->type, (__int64)(*pscale * (unsigned __int64)k->value));
        }
        return 1;
    }
    }
    return 0;
}
