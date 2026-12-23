// build: /EHs-c-
// VECT_GenLoadIntrinsic (vect_cg.obj): code for a vector load intrinsic.
#include "tuple.h"
#include "pool.h"
#include <vector>

enum ISA_AVAILABILITY { ISA_0 };
struct tagSYM {
    char field_0[0x20];
    unsigned field_20;      // 0x20
    Tuple *definition;      // 0x24? kept by offset below
};
struct Definition {
    char field_0[0x10];
    Tuple *instr;           // 0x10
};
struct VectTls {
    char pad[0x11534];
    void *field_11534;      // 0x11534
};

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVec;

int __fastcall VECT_CgGetMemoryOperationWidth(Tuple *leaf, int size, int width);
TupleType *__fastcall VECT_CgVectorizeType(TupleType *out, TupleType type, int width, int flag);
unsigned char __fastcall VECT_ContiguousMemoryAccess(Tuple *leaf, Tuple *t);
unsigned short __fastcall match(int opcode, TupleType type, int width);
Tuple *__fastcall MakeTmpUnary(unsigned opcode, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeTmpIntrinsic(unsigned intrinsic, TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall ItfNewPAS(Tuple *t, int a, unsigned size);
Tuple *__fastcall MakeSymSet(Tuple *pas);
Tuple *__fastcall AppendSrc(Tuple *instr, Tuple *src);
Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
Tuple *__fastcall GetLastSubscript(Tuple *t);
void __fastcall SduReplicatePureTree(Tuple *t, Tuple **head, Tuple **tail);
void __fastcall InsertListAfter(Tuple *where, Tuple *list, int flag);
Tuple *__fastcall VECT_CgMdLoadNoncontiguous(TupleVec &vec, int size, int width, Tuple *last);
void __fastcall Init(TupleType *out, unsigned kind, unsigned size);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
Tuple *__fastcall MakeTmpBinary(unsigned opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);

// @ 0x101743a0 open 65% partial: the contiguous path is reconstructed but the non-contiguous replication walk is only sketched; frame 0x2c vs 0x44 and several locals of the inner tuple walk are missing 65%
Tuple *__fastcall VECT_GenLoadIntrinsic(Tuple *t, Tuple *leaf, int size, ISA_AVAILABILITY isa)
{
    int width = VECT_CgGetMemoryOperationWidth(leaf, size, *(int *)(*(char **)((char *)t + 0x3c) + 0xa0));
    TupleType vecType;
    VECT_CgVectorizeType(&vecType, leaf->type, width, 0);
    unsigned char contiguous = VECT_ContiguousMemoryAccess(leaf, t);
    if (contiguous) {
        unsigned short intrinsic = match(0x512, leaf->type, width);
        Tuple *arg = MakeTmpUnary(0x50d, leaf->src->src->type, leaf->src->src, Tuple::InsertBefore, leaf);
        Tuple *result = MakeTmpIntrinsic(intrinsic, vecType, arg->dst, leaf);
        Tuple *pas = ItfNewPAS(leaf->src, 0, vecType.bits & 0xfff);
        AppendSrc(result, MakeSymSet(pas));
        if (width >= size) {
            leaf->sym->field_20 = 1;
            Tuple *use;
            FindUse(leaf, &use)->sym->field_20 = 1;
        }
        return result;
    }
    Tuple *lastSub = GetLastSubscript(*(Tuple **)((char *)leaf + 0x14));
    unsigned elemSize = leaf->type.bits & 0xfff;
    unsigned n = width / elemSize / 8;
    TupleVec vec(n);
    for (unsigned i = 1; i < n; i++) {
        Tuple *head, *tail, *where;
        SduReplicatePureTree(*(Tuple **)(*(char **)((char *)leaf + 0x30) + 0x30), &tail, &where);
        InsertListAfter(*(Tuple **)((char *)leaf + 0x18), tail, 0);
        Tuple *p = head;
        for (; p != tail; p = p->next) {
            if (!(p->flags & 1))
                continue;
            for (Tuple *s = p->src; s; s = s->next) {
                if (s->kind != 2)
                    continue;
                Tuple *def = s->sym->definition;
                if (def->opcode == 0x50d && def->src == s->next) {
                    Tuple *idx = MakeIntConst(s->type, i);
                    ReplaceSrc(def, s, MakeTmpBinary(0x52c, s->type, s, idx, Tuple::InsertBefore, head)->dst);
                }
            }
        }
        vec[i] = where->dst;
    }
    Tuple *final = VECT_CgMdLoadNoncontiguous(vec, size, width, lastSub);
    vec.~vector();
    return final;
}
