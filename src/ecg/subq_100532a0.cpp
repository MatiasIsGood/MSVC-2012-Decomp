// @ 0x100532a0 open 81% regalloc: the vector walk re-reads the bounds and keeps other registers than the original, and its inner list loop is laid out differently
// ECGGetVirtualMemberFunctions from ecg.obj: for every type id in a bit vector, get the type;
// for a class type, walk its virtual member function list, call the callback on each member,
// and set the member's bit in the output set.
#include "tuple.h"

struct tagBVNODE {
    unsigned long base;                        // 0
    unsigned __int64 bits;                     // 4
    tagBVNODE *next;                           // 0xc
};
struct tagBV {
    tagBVNODE *head;                           // 0
};
struct tagSBVNEXTPOS {
    void *node;                                // 0
    unsigned bits0;                            // 4
    unsigned bits1;                            // 8
};
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long key;                         // 0x28
};
struct tagVFNode {
    char field_0[0x18];
    tagVFNode *next;                           // 0x18
};
struct tagRICHTYPE {
    char field_0[4];
    unsigned long kind;                        // 4
    char field_8[0x18];
    tagVFNode *field_20;                       // 0x20
};
struct tagVFVector {
    void **first;                              // 0
    void **last;                               // 4
};
struct tagVFEntry {
    tagSYMBOL *symbol;                         // 0
    tagVFEntry *next;                          // 4
};

unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagBVNODE *SbvAlloc(tagBV *bv);
tagRICHTYPE *__fastcall GetTypeWithId(unsigned id);
extern unsigned __int64 BIT_masks[];

// SbvSetBit with SbvGetOrAddNode inlined (SbvAlloc stays a call), as in bitvect.h.
__forceinline void SbvSetBitInl(unsigned n, tagBV *v)
{
    unsigned base = n & ~63u;
    tagBVNODE **pp = &v->head;
    tagBVNODE *p = *pp;
    while (p && p->base < base) {
        pp = &p->next;
        p = *pp;
    }
    if (!p || p->base != base) {
        p = SbvAlloc(v);
        p->base = base;
        p->next = *pp;
        *pp = p;
    }
    p->bits |= BIT_masks[n & 63];
}

void __fastcall ECGGetVirtualMemberFunctions(tagBV *in, tagBV *out,
    int (__fastcall *callback)(tagSYMBOL *, tagRICHTYPE *))
{
    tagSBVNEXTPOS pos;

    for (unsigned long id = SbvNextEx(in, &pos); id != ~0UL; id = SbvNextEx(0, &pos)) {
        tagRICHTYPE *rt = GetTypeWithId(id);
        if ((rt->kind & 0xff) != 4)
            continue;
        for (tagVFNode *n = rt->field_20; n != 0; n = n->next) {
            tagVFVector *v = (tagVFVector *)n->field_0;
            void **first = v->first;
            void **last = v->last;
            for (int i = 0; i < (int)(last - first); ++i) {
                for (tagVFEntry *e = (tagVFEntry *)first[i]; e != 0; e = e->next) {
                    tagSYMBOL *sym = e->symbol;
                    if (callback(sym, rt))
                        SbvSetBitInl(sym->key, out);
                }
            }
        }
    }
}
