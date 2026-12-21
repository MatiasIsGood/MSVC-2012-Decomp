extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Copy propagation: which expressions can be copied into which.
#include "globopt.h"

extern int IMetaIsByRefOrPinned(tagCORSIG *sig);
extern int IMetaIsPtrOrByRef(tagCORSIG *sig);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x101c35f0 exact
unsigned char GoptWvmCanCopyProp(Tuple *t, Tuple *src)
{
    if (t->kind == 0xe) {
        if (!src || src->src->kind != 4 ||
            (((tagSYM *)src->src->field_24)->field_20 & 0x440))
            return 0;
        return 1;
    }
    if (!src || src->kind != 0xe)
        return 1;
    {
        tagSYM *sym = (tagSYM *)t->dst->field_24;
        return !WvmSymRequiresIndir(sym);
    }
}

// @ 0x101c3640 open 100% other: only the branch at +0x22 skips the redundant kind 2 test when kind is already 6
unsigned char GoptWvmCanCopyPropInto(Tuple *t, Tuple *src)
{
    unsigned char kind = src->kind;
    if (kind == 6) {
        int base = src->type.BaseType();
        if (base == 6 || base == 7) {
            if (t->opcode != 0x525)
                return 0;
            // Keep both opcode checks separate across the kind 6 and kind 2 paths.
            _ReadWriteBarrier();
        }
    }
    if (kind == 2) {
        tagSYM *sym = (tagSYM *)src->field_24;
        if (sym != sym->field_c) {
            int base = src->type.BaseType();
            if ((base == 6 || base == 7) && t->opcode != 0x525)
                return 0;
        }
    }
    if (t->opcode == 0x510) {
        int base = ((Tuple *)t->dst)->type.BaseType();
        if ((base == 6 || base == 7) && ((1u << kind) & 0x18) &&
            ((Tuple *)t->src)->kind != 6)
            return 0;
    }
    return 1;
}

// @ 0x101c36d0 forced reg s eax
unsigned char GoptWvmCanCopyPropValue(tagSYM *a, tagSYM *b, Tuple *t)
{
    unsigned base = (a->bits >> 12) & 0x1f;
    if (base == 6 || base == 7) {
        unsigned base2 = (b->bits >> 12) & 0x1f;
        if (base2 != 6 && base2 != 7)
            return 0;
    }
    unsigned char kind = t->kind;
    if (kind == 3) {
        tagSYM *s = (tagSYM *)t->field_24;
        if (s->field_a & 0x40)
            return 0;
    }
    if ((b->field_a & 0x40) && kind == 2) {
        tagSYM *s = (tagSYM *)t->field_24;
        if (s->field_a & 0x40) {
            tagCORSIG *sig2 = (tagCORSIG *)b->field_4;
            tagCORSIG *sig1;
            if (sig2 && (sig1 = (tagCORSIG *)s->field_4) != 0) {
                if ((sig1->field_20 & 0x2000000) && (sig2->field_20 & 0x2000000)) {
                    if (!IMetaIsByRefOrPinned((tagCORSIG *)sig1->field_55) &&
                        IMetaIsByRefOrPinned((tagCORSIG *)sig2->field_55))
                        return 0;
                }
            }
        }
    }
    // Reload the tuple kind after the signature probes.
    kind = t->kind;
    if (kind == 7 && (t->flags & 0x80))
        return 0;
    if (FWvmSafe.value && kind == 7 && b->field_4) {
        tagCORSIG *sig = (tagCORSIG *)b->field_4;
        if (sig->field_55 && IMetaIsPtrOrByRef((tagCORSIG *)sig->field_55))
            return 0;
    }
    return 1;
}
