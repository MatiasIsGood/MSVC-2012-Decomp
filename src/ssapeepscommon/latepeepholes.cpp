#include "ssa.h"

struct TupleType { unsigned value; };

extern const unsigned long RegAttrib[];
extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_113f4;
extern __declspec(thread) void *tls_114cc;

int __fastcall CCPTupCondcode(Tuple *);
unsigned char __fastcall CCPChangeCC(Tuple *, unsigned char);
int __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PrependSrc(Tuple *, Tuple *);
void __fastcall PpAddCcDst(Tuple *);
void __fastcall PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
int __fastcall MapOpcode(int);

// A tracked indirect operand must have a kind that survives SSA, must not
// carry a reserved register, and must have a definition.
// @ 0x1007d3b0 open regalloc: the original keeps two full copies of the operand check; the build CSEs the constant 1 into ebx and shares the tail
int __fastcall PpSsaIsTrackedIndir(Tuple *t)
{
    if ((unsigned long)t->block & 0x1c00)
        return 0;
    Tuple *p = t->src;
    if (!p)
        return 1;
    unsigned char k = p->kind;
    if (((1u << k) & 0x66) == 0)
        return 0;
    if (k == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
        return 0;
    if (!p->prev)
        return 0;
    p = t->dst;
    if (!p)
        return 1;
    k = p->kind;
    if (((1u << k) & 0x66) == 0)
        return 0;
    if (k == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
        return 0;
    return p->prev != 0;
}

// @ 0x1007d300 open 89% layout: with counts entry=1000 fill and speed off every instruction is there; the original tests the opcodes in the order of the profile (3, 0x75, 0xa), this build in ascending order
bool __fastcall IsDeadStoreableOperation(Tuple *t)
{
    Tuple *d = t->dst;
    if (!d || d->kind != 6)
        return false;
    switch (t->opcode) {
    case 3:
    case 0xa:
    case 0x75:
    case 0xf7:
    case 0x16c:
    case 0x16d:
    case 0x29e:
    case 0x2b5: {
        Tuple *interf = Tuple::FindDstRegInterf(t, (tagSYM *)((char *)tls_113f4 + 0x89e4));
        if (interf) {
            unsigned idx = (*(unsigned *)((char *)interf + 0x14)) >> 2;
            if (*(int *)((char *)tls_114cc + idx * 0xc) != 0)
                return false;
        }
        return Tuple::QuerySideEffectHelper(t, 1) ? false : true;
    }
    default:
        return false;
    }
}



