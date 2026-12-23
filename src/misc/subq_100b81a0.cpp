// @ 0x100b81a0 open 24% partial: skeleton of the intrinsic handler; helper signatures for MscCxxGetSDMUSrc/MscCxxGenVirtBaseHelper unknown
// build: ltcg
#include "tuple.h"

struct tagFUNC;
struct tagSYMBOL;
struct tagSYM {
    int field_0;
    int field_4;
    union {
        int field_8;
        struct { unsigned char byte_8, flags, field_a, field_b; };
    };
    void *field_c;
    tagSYM *field_10;
    tagSYM *field_14;
    Tuple *field_18;
    int field_1c;
    int number;
    int field_24;
};

tagSYMBOL *funcnewlabel(tagFUNC *);
Tuple *MscCxxGenAdjustHelper(Tuple *src, Tuple *dst, unsigned long op, int adjust, Tuple *where);
Tuple *MscCxxGenChkHelper(tagFUNC *func, Tuple *src, Tuple *dst, int notNull, Tuple *where);
Tuple *MscCxxReplicateSrc(Tuple *t, Tuple *where);
Tuple *MscCxxGetSDMUSrc(Tuple *, Tuple *);
Tuple *MscCxxGenVirtBaseHelper(Tuple *, Tuple *, Tuple *, Tuple *, int, Tuple *);
void PogoTupRemove(Tuple *);
extern __declspec(thread) int tls_10734;

// Takes the source operand after t's src out of t and frees its definition; returns the
// adjustment recorded on that definition's source. The same sequence is inlined five times.
static __forceinline int MscCxxTakeNextSrc(Tuple *t)
{
    Tuple *src = t->src->next;
    Tuple *def = src->sym->field_18;
    int adjust = def->src->field_28;
    Tuple::UnlinkSrc(t, src);
    Tuple::Remove(def, 0);
    return adjust;
}

// The C++ EH intrinsic handler: turns the intrinsic tuple into the tuples of the pointer
// adjustment, null check and virtual-base walk it stands for.
Tuple *__fastcall MscCxxIntrin(tagFUNC *func, Tuple *t)
{
    int intrin = t->intrinNum;
    Tuple *def = t->src->sym->field_18;
    unsigned long op = 0x52c;

    if ((unsigned short)intrin == 0x739 || (unsigned short)intrin == 0x73b)
        op = 0x52d;
    int adjust1 = MscCxxTakeNextSrc(t);
    int adjust2 = MscCxxTakeNextSrc(t);
    if ((unsigned short)intrin == 0x737 || (unsigned short)intrin == 0x738)
        op = 0x52d;

    Tuple *dst = t->dst;
    Tuple::UnlinkDst(t, dst);
    Tuple *p = MscCxxGenAdjustHelper(def, dst, op, adjust1 + adjust2, t);
    if (((1 << p->kind) & 6) != 0 && p->sym->field_18 != 0 && p->sym->field_c != 0)
        PogoTupRemove(t);
    if (tls_10734) {
        Tuple::Unlink(t);
        Tuple::Free(t);
    }
    return def;
}
