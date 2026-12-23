// Vectoriser: whether a structure access is invariant in the loop.
#include "vect.h"
#include "accessors.h"

CHECKED_READ(kind)

extern "C" {
    bool __fastcall VECT_ScalarIsInvariantUserVar(Tuple *t, Tuple *other);
    int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
    extern unsigned char RegAttrib[];
}

static bool InMask(unsigned kind, unsigned mask) { return ((1u << kind) & mask) != 0; }
static unsigned BaseType(const Tuple *t) { return (t->type.bits >> 12) & 0x1f; }
static Tuple *&At24(Tuple *t) { return *(Tuple **)((char *)t + 0x24); }

// @ 0x101606e0 open 60% layout: rare blocks were moved away; register masks and block order differ
bool __fastcall VECT_IsInvariantStructAccess(Tuple *access, Tuple *other)
{
    if (!other || access->opcode != 0x512)
        return false;
    if (!InMask(BaseType(access), 0x1e))
        return false;
    Tuple *base = access->src;
    Tuple *ref = base->src;
    if (!InMask(Read_kind(ref), 6) || At24(ref)->prev == 0)
        return false;
    Tuple *member = At24(ref)->prev;
    if (!member || member->opcode != 0x52c)
        return false;
    Tuple *field = member->src;
    if (Read_kind(field) == 7)
        return false;
    if (BaseType(field) == 0x1e) {
        if (Read_kind(field) == 2) {
            Tuple *prev = field->prev ? field->prev->prev : 0;
            if (InMask(Read_kind(field), 6) && At24(field)->prev == 0 && prev) {
                if (Read_kind(prev) == 0x1f) {
                    Tuple *chain = prev->prev;
                    if (chain) {
                        VectInfo *scope = (VectInfo *)chain->field_3c;
                        if (scope && *(Tuple **)((char *)scope + 0x20) == prev)
                            return false;
                    }
                }
            }
        }
        if (!InMask(Read_kind(field), 6))
            return false;
        if (*(unsigned char *)((char *)At24(field) + 8) == 3)
            return false;
        if (!InMask(Read_kind(field), 0x60))
            return false;
        if ((Read_kind(field) & 1) == 1 && *(int *)((char *)field->sym + 8) == 1 &&
            (RegAttrib[*(unsigned char *)((char *)field->sym + 0x20)] & 4) != 0)
            return false;
        if (!VECT_ScalarIsInvariantUserVar(field, other))
            return false;
        VectInfo *info = (VectInfo *)other->field_3c;
        Tuple *p = *(Tuple **)((char *)info + 0x74);
        while (p) {
            if ((p->flags & 1) && p->dst) {
                Tuple *q = p->dst;
                while (q) {
                    if (ItfPartialInterf(q, base))
                        return false;
                    q = q->next;
                }
            }
            p = p->next;
        }
        return true;
    }
    return false;
}
