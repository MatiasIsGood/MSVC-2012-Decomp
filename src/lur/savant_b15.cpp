#include "tuple.h"

// Views of the compiler's structures: only the fields these functions read are named.

// A symbol. field_18 is the instruction that defines it.
struct tagSYM {
    char pad_0[0x18];
    Tuple *field_18;                // 0x18
};

// The loop's unroll record.
struct tagLUR {
    char pad_0[8];
    int field_8;                    // 0x8
};

struct tagLOOP {
    tagLOOP *next;                  // 0x0
    tagLOOP *nested;                // 0x4
    int field_8;                    // 0x8
    char pad_c[0x40 - 0xc];
    tagLUR *lur;                    // 0x40
};

// The compiler's thread block, as far as these functions reach into it: the counter
// OptExpr gives the definitions it makes.
extern __declspec(thread) int tls_114e4;

void __fastcall SduReplicatePureTree(tagSYM *sym, Tuple **list, Tuple **end);
Tuple *__fastcall OptExpr(Tuple *t);

// Tuple::InsertListAfter(Tuple *, Tuple *, Tuple *), the three-argument overload.
void __fastcall sub_100bd910(Tuple *where, Tuple *list, Tuple *tail);

// The MakeBinary overload this function calls: (opcode, temp, type, a, b, insert, where).
Tuple *__fastcall sub_10093630(unsigned opcode, Tuple *dst, TupleType type, Tuple *a, Tuple *b,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);

// @ 0x101783d0 open 85%
int __fastcall LurBlockCandidateValid(Tuple *t, tagLOOP *loop)
{
    Tuple *src, *def, *inner, *dstsrc, *block, *list, *a, *b, *tmp, *bin, *e;
    int ok;

    if (loop->lur->field_8 != 0 && loop->field_8 == 0
        && (unsigned short)(t->type.bits & 0xfff) >= 8)
        return 0;

    src = t->src;
    if (!((1 << src->kind) & 6) || !src->sym->field_18)
        return 1;
    def = src->sym->field_18;
    if (def->opcode != 0x512 || def->src->kind != 6)
        return 1;

    inner = def->src->src;
    dstsrc = t->dst->src;
    if (!((1 << dstsrc->kind) & 6) || !dstsrc->sym->field_18)
        return 1;
    if (!((1 << inner->kind) & 6) || !inner->sym->field_18)
        return 1;

    block = Tuple::MakeBlock();
    SduReplicatePureTree((tagSYM *)dstsrc->sym, &list, &a);
    sub_100bd910(block, list, 0);
    SduReplicatePureTree((tagSYM *)inner->sym, &list, &b);
    sub_100bd910(block, list, 0);
    tmp = Tuple::MakeTmpVar(dstsrc->type);
    bin = sub_10093630(0x52d, tmp, dstsrc->type, a->dst, b->dst,
                       Tuple::InsertListAfter, Tuple::GetListTail(list));
    sub_100bd910(bin, Tuple::MakeBlock(), 0);
    tls_114e4 = 0;
    e = OptExpr(bin);
    tls_114e4 = 1;
    ok = 0;
    if (e->opcode == 0x52d) {
        Tuple *s = e->src;
        if (!((1 << s->kind) & 6) || !s->sym->field_18) {
            s = s->next;
            if (!((1 << s->kind) & 6) || !s->sym->field_18)
                ok = 1;
        }
    }
    Tuple::FreeList(block);
    return ok;
}
