// VNF_MatchSrcs (vect_vnf.obj): what the two sources of an instruction are worth to a symbol. The first output
// says that the first source is a constant of the symbol's key or a register leaf that a conversion defines from
// such a leaf; the second the same for the second source; the third that either source is such a register leaf.
#include "tuple.h"

enum { OPCODE_CONVERT = 0x514 };

struct tagSYM {
    char pad_0[0xc];
    int field_c;                                    // 0x0c: the key: symbols with one key stand for one value
    char pad_10[0x18 - 0x10];
    Tuple *field_18;                                // 0x18: the instruction that defines the symbol
};

// Is the operand a register leaf that a conversion defines from a leaf of the symbol's key?
static __forceinline bool convertedFromKey(Tuple *operand, int key)
{
    tagSYM *sym = operand->sym;
    if (((1 << operand->kind) & 6) && operand->sym->field_18 != 0 && sym->field_18->opcode == OPCODE_CONVERT &&
        sym->field_18->src->sym->field_c == key)
        return 1;
    return 0;
}

// @ 0x10087340 open 94% regalloc: the original keeps the key in ebx, the constant 1 and the second conversion flag in dl
// and the second source in edi; with `spill _const1$1 _const2$1 k0x514` and `reg _s2$1 edi` the walks and the end
// are the original's, but the key then sits in esi and the constant in ebx, and no `reg` or `prio` line moves them (the
// constant t348 and the key interfere). The kinds and the definitions are compared in memory and loaded again when
// the constant tests read `s` and the helper `t->src`, and the helper tests `operand->sym->field_18` but reads the
// definition through its own local `sym`.
void __fastcall VNF_MatchSrcs(Tuple *t, tagSYM *sym, bool *first, bool *second, bool *either)
{
    int key = sym->field_c;
    Tuple *s = t->src;
    Tuple *s2 = s->next;
    bool const1 = s->kind == 2 && s->sym->field_c == key;
    bool const2 = s2->kind == 2 && s2->sym->field_c == key;
    bool conv1 = convertedFromKey(t->src, key);
    bool conv2 = convertedFromKey(t->src->next, key);
    *first = const1 | conv1;
    *second = const2 | conv2;
    *either = conv1 | conv2;
}
