// build: ltcg
// Entering the assertion that a compare makes, under the opcode of its condition.
#include "tuple.h"

tagSYM *__fastcall HshEnterAssertion(unsigned long key, TupleType type, Tuple *a, Tuple *b);
tagSYM *__fastcall HshEnterLocal(unsigned long key, TupleType type);
void __cdecl HshMakeSrcList(unsigned count, ...);

// The body of hash.cpp: the caller relies on its leaving edx alone.
__declspec(noinline) unsigned long __fastcall HshGetAssertionOpcode(unsigned char kind)
{
    switch (kind) {
        case 5: return 0x543;
        case 4: return 0x542;
        case 3: return 0x541;
        case 2: return 0x540;
        case 1: return 0x53f;
        default: return 0x544;
    }
}

// @ 0x10164f30 forced 0,1,2,3,5,6/4; reg t193 ecx; reg t194 eax
void __fastcall HshCompareAssertion(Tuple *t)
{
    Tuple *last;
    Tuple *use = Tuple::FindUseSym(t, t->dst->sym, &last);
    if (!use || use->kind != 0x11)
        return;
    TupleType type = t->type;
    Tuple *src = t->src;
    unsigned long key = HshGetAssertionOpcode(use->condition & 0x1f);
    if (key >= 0x53f && key <= 0x544) {
        t->field_2c = (int)HshEnterAssertion(key, type, src, src->next);
    } else {
        HshMakeSrcList(2, src, src->next);
        t->field_2c = (int)HshEnterLocal(key, type);
    }
}
