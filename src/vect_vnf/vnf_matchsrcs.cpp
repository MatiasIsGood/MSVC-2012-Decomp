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
#include "accessors.h"
CHECKED_READ(field_18)
static __forceinline bool convertedFromKey(Tuple *operand, int key)
{
    if (((1 << operand->kind) & 6) && Read_field_18(operand->sym) != 0 && operand->sym->field_18->opcode == OPCODE_CONVERT &&
        operand->sym->field_18->src->sym->field_c == key)
        return 1;
    return 0;
}

// @ 0x10087340 forced 0,1,3,5,6,7,11,12,16,17,4~,13,2,8,9,10/14,15
void __fastcall VNF_MatchSrcs(Tuple *t, tagSYM *sym, bool *first, bool *second, bool *either)
{
    int key = sym->field_c;
    Tuple *s = t->src;
    bool const1 = s->kind == 2 && s->sym->field_c == key;
    Tuple *s2 = s->next;
    bool const2 = s2->kind == 2 && s2->sym->field_c == key;
    bool conv1 = convertedFromKey(t->src, key);
    bool conv2 = convertedFromKey(s->next, key);
    *first = const1 | conv1;
    *second = const2 | conv2;
    *either = conv1 | conv2;
}
