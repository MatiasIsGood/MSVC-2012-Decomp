// Functions of sizeopt.obj and ssa_alias.obj: SzoInstrHiZero, SsaCmpOpLeafs, SsaDetermineRewrittenDef.
#include "tuple.h"

// The register attribute table: one entry per register number.
extern const unsigned long RegAttrib[];

// Symbols, as these functions see them.
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;                  // 0x0c
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;              // 0x20
};

// Tables of the SSA rename state in the thread block; the symbol table is the third slot at 0x11480.
extern __declspec(thread) int *tls_11480[];

int __fastcall SzoLeafHiZero(Tuple *t);
Tuple *__fastcall SsaDeriveLvalDef(Tuple *t);

// A tuple's constant operand: field_28 and field_2c read as one 64-bit value.
struct TupleConst {
    char pad[0x28];
    __int64 value;
};

// @ 0x10143670 open 80% regalloc: cases decode from the original, but it keeps t in edi, the src leaf in ebx and the result in esi; its rare 0x514 path is also in the cold area
int __fastcall SzoInstrHiZero(Tuple *t)
{
    int n;
    switch (t->opcode) {
    case 0x514: {
        Tuple *s = t->src;
        int hi = SzoLeafHiZero(s);
        if ((t->type.bits & 0xfff) <= (s->type.bits & 0xfff)) {
            n = hi + ((t->type.bits & 0xfff) - (s->type.bits & 0xfff)) * 8;
            if (n <= 0)
                n = 0;
        } else if ((s->type.bits & 0x1f000) == 0x2000 || hi > 0) {
            n = hi + ((t->type.bits & 0xfff) - (s->type.bits & 0xfff)) * 8;
        } else {
            n = 0;
        }
        break;
    }
    case 0x531: {
        Tuple *s = t->src;
        n = SzoLeafHiZero(SzoLeafHiZero(s) > SzoLeafHiZero(s->next) ? s : s->next);
        break;
    }
    case 0x532: {
        Tuple *s = t->src;
        n = SzoLeafHiZero(SzoLeafHiZero(s) < SzoLeafHiZero(s->next) ? s : s->next);
        break;
    }
    case 0x537: {
        Tuple *s = t->src;
        n = SzoLeafHiZero(s);
        Tuple *p = s->next;
        if (p->kind == 7) {
            __int64 v = ((TupleConst *)p)->value;
            if (v >= 0 && v == (int)p->field_28) {
                if (n > 0 || (t->type.bits & 0x1f000) == 0x2000) {
                    n += (int)p->field_28;
                    int max = (t->type.bits & 0xfff) * 8;
                    if (n > max)
                        n = max;
                }
            }
        }
        break;
    }
    default:
        n = 0;
    }
    return n;
}

// @ 0x10158800 open 85% other: the original reads the symbol table as `add 8` then `[tls_11480]`; here the TLS load folds into one operand, and the frame is 8 bytes against 0xc
int __fastcall SsaDetermineRewrittenDef(Tuple *t, Tuple *use, Tuple **defs, Tuple **out)
{
    TupleType type;
    unsigned defno;
    if (use->kind == 7) {
        type = t->type;
        defno = use->field_28;
    } else {
        type = use->type;
        defno = (unsigned)tls_11480[2][(unsigned)use->field_14 >> 2];
    }
    unsigned op = t->opcode;
    Tuple *result = 0;
    if (defs[defno]) {
        if (op == 0x529) {
            if (t->dst->next)
                result = t->dst;
        } else if ((use->field_14 & 3) == 2) {
            if (op == 0x510) {
                Tuple *p = t->src;
                if ((p->opcode == 0x4fc || p->opcode == 0x500) && p->field_24 == defs[defno]->field_24)
                    result = p->prev;
            }
        } else if (op == 0x512 || op == 0x510) {
            Tuple *p = t->dst;
            if ((p->opcode == 0x4fc || p->opcode == 0x500) && p->field_24 == defs[defno]->field_24)
                result = p;
        }
    }
    int ret = result != 0;
    if (!result) {
        if (defs[defno]) {
            result = Tuple::Copy(defs[defno], 0);
            result->type = type;
        } else {
            result = Tuple::MakeTmpVar(type);
            defs[defno] = result;
        }
        result->set_ssa_DefNo(0);
        result->field_14 &= ~3;
        result->prev = 0;
    }
    *out = result;
    return ret;
}
