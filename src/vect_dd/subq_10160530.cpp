// build: ltcg
// @ 0x10160530 open 64% layout: no reference source for this one; the body is transcribed from the listing, the profile-driven block order and the constant keeping (0x1f in ecx, one in ebx) are not reproduced
// DD_CreateEquations_ParseArrayBase: parses an array base expression into equations.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;      // 0x18
};

class DataDependence {
    static bool DD_IsAPseudoDimension(Tuple *);
    static unsigned char __fastcall DD_CreateEquations_ParseArrayBase(
        Tuple *, Tuple *, Tuple **, Tuple **, bool *, __int64 *, int *);
};

static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

unsigned char __fastcall DataDependence::DD_CreateEquations_ParseArrayBase(
    Tuple *base, Tuple *expr, Tuple **out1, Tuple **out2, bool *flag, __int64 *offset, int *count)
{
    Tuple *esi;
    bool dl = false;
    int one = 0;

    ++one;
    if (expr->opcode == 0x52e) {
        if ((base->type.bits & 0xfff) == one)
            return 1;
    } else if (expr->opcode == 0x510) {
        if (DD_IsAPseudoDimension(expr->src) || DD_IsAPseudoDimension(expr->src->next))
            return 1;
    }
    if (expr->opcode == 0x52c) {
        esi = expr->src;
        if (kindMask(esi->kind) && esi->sym->definition)
            dl = true;
        else {
            Tuple *n = esi->next;
            if (kindMask(n->kind))
                dl = n->sym->definition != 0;
            else
                dl = false;
        }
        bool saved = dl;
        if (!esi)
            return 1;
        do {
            if (esi->kind == 2 || esi->kind == 3)
                return 1;
            if (kindMask(esi->kind) && esi->sym->definition) {
                if (!DD_CreateEquations_ParseArrayBase(base, esi->sym->definition,
                        out1, out2, flag, offset, count))
                    return 0;
            } else if (dl) {
                *out1 = esi;
                *out2 = expr;
                ++*count;
            }
            dl = saved;
            esi = esi->next;
        } while (esi);
        return 1;
    }
    return 0;
}
