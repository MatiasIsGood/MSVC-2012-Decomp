// @ 0x1009a350 open 65% regalloc: the operand-flag/memref path, the 0x50d call/intrinsic dispatch, 0x514 success, the 0x52c recursion with GSOptCheckOffsetAndScale + allmul + FixIval are reconstructed; the original reuses its parameter slots for the locals (frame 0x14 vs our 0x20), keeps the memref and dst in registers, and has 67 bytes of cold code

struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    unsigned base() const { return (bits >> 12) & 0x1f; }
    unsigned size() const { return bits & 0xfff; }
};
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char allocationFlags;  // 0x0e
    unsigned char field_f;          // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    unsigned operandFlags;          // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    tagSYM *sym;                    // 0x24
    union { __int64 value; struct { int offset; int field_2c; }; };  // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
};
struct tagSYM {
    unsigned type;                  // 0x00
    char pad_4[0x14];
    Tuple *def;                     // 0x18
};

int GSOptCheckOffsetAndScale(Tuple *, tagSYM **, unsigned __int64 *, unsigned __int64 *);
int GSOptCheckCallUseIsSafe(Tuple *, Tuple *, tagSYM **, unsigned __int64 *, unsigned __int64 *, int *);
int GSOptCheckIntrinUseIsSafe(Tuple *, Tuple *, tagSYM **, unsigned __int64 *, unsigned __int64 *);
Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
Tuple *__fastcall FindMemRef(Tuple *instr, Tuple *leaf, Tuple **out);
__int64 __fastcall FixIval(TupleType, __int64);
__int64 allmul(__int64, __int64);

// Checks that a use of a value can be tracked back to one base symbol with a constant offset and scale.
int __fastcall GSOptCheckUseIsSafe(Tuple *t, Tuple *use, tagSYM **pbase, unsigned __int64 *poffset,
                                   unsigned __int64 *pscale, int *pflag)
{
    if (use->operandFlags & 0x80) {
        Tuple *mem = 0;
        FindMemRef(t, use, &mem);
        if (mem != t->dst) {
            *poffset = 0;
            *pbase = 0;
            return 0;
        }
        if (mem->type.size() == 0) {
            *pbase = t->sym;
        } else {
            *poffset = (unsigned __int64)(int)mem->type.size();
            *pscale = 1;
        }
        return 1;
    }
    *pbase = 0;
    *poffset = 0;
    *pscale = 1;
    if (t->opcode == 0x50d) {
        Tuple *found = 0;
        FindUse(t, &found);
        if (found->kind == 0xe)
            return GSOptCheckCallUseIsSafe(found, use, pbase, poffset, pscale, pflag);
        if (found->kind == 0x12)
            return GSOptCheckIntrinUseIsSafe(found, use, pbase, poffset, pscale);
        return 0;
    }
    if (t->opcode == 0x514) {
        *pflag = 1;
        return 1;
    }
    if (t->opcode != 0x52c)
        return 0;
    Tuple *first = t->src;
    if (use == first)
        first = first->next;
    Tuple *dst = t->dst;
    if (((1 << dst->kind) & 6) == 0 || dst->sym->def == 0)
        return 0;
    Tuple *found = 0;
    FindUse(t, &found);
    if (!GSOptCheckUseIsSafe(found, use, pbase, poffset, pscale, pflag))
        return 0;
    tagSYM *sym = 0;
    unsigned __int64 offset = 0;
    unsigned __int64 scale = 1;
    if (!GSOptCheckOffsetAndScale(first, &sym, &offset, &scale))
        return 0;
    if (sym != 0)
        return 0;
    *poffset += offset;
    *pscale = (unsigned __int64)allmul((__int64)scale, (__int64)*pscale);
    *poffset = (unsigned __int64)FixIval(found->type, (__int64)*poffset);
    return 1;
}
