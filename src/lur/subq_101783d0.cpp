// The candidate assignment `*a = *b` can become a block move when the two ranges cannot overlap (lur.obj).
#include "tuple.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
};

struct tagLUR {
    char field_0[8];
    int f08;                        // 0x08
};

struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                // 0x08
    char field_c[0x34];
    tagLUR *lur;                    // 0x40
};

extern "C" Tuple *__fastcall MakeBlock();
extern "C" void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
extern "C" void __fastcall SduReplicatePureTree(tagSYM *t, Tuple **outList, Tuple **outTail);
extern "C" Tuple *__fastcall MakeTmpVar(TupleType type);
extern "C" Tuple *__fastcall GetListTail(Tuple *t);
extern "C" Tuple *__fastcall MakeBinary(unsigned long opcode, Tuple *tmp, TupleType type, Tuple *a, Tuple *b,
                                        void (__fastcall *insert)(Tuple *, Tuple *, Tuple *), Tuple *where);
extern "C" Tuple *__fastcall OptExpr(Tuple *t);
extern "C" void __fastcall FreeList(Tuple *t);
extern __declspec(thread) int tls_114e4;  // SsaFormIsValid

// @ 0x101783d0 open 88%
int __fastcall LurBlockCandidateValid(Tuple *instr, tagLOOP *loop)
{
    tagLUR *lur = loop->lur;
    Tuple *srcM;
    Tuple *dstB;
    Tuple *srcB;
    Tuple *blk;
    Tuple *list;
    Tuple *outA;
    Tuple *outB;
    Tuple *last;
    Tuple *sub;
    Tuple *r;
    Tuple *s0;
    Tuple *s1;

    if (lur->f08 != 0) {
        if (loop->parent == 0) {
            if (((unsigned short)instr->type.bits & 0xfff) >= 8)
                return 0;
        }
    }
    srcM = instr->src;
    if (((1 << srcM->kind) & 6) && srcM->sym->def != 0) {
        if (srcM->sym->def->opcode == 0x512 && srcM->sym->def->src->kind == 6) {
            dstB = instr->dst->src;     // the base of an indirection is its src at +0x30
            srcB = srcM->sym->def->src->src;
            if (((1 << dstB->kind) & 6) && dstB->sym->def != 0 && ((1 << srcB->kind) & 6) &&
                srcB->sym->def != 0) {
                blk = MakeBlock();
                SduReplicatePureTree(dstB->sym, &list, &outA);
                InsertListAfter(blk, list, 0);
                SduReplicatePureTree(srcB->sym, &list, &outB);
                InsertListAfter(blk, list, 0);
                Tuple *tmp = MakeTmpVar(dstB->type);
                last = GetListTail(list);
                sub = MakeBinary(0x52d, tmp, dstB->type, outA->dst, outB->dst, InsertListAfter, last);
                InsertListAfter(sub, MakeBlock(), 0);
                tls_114e4 = 0;
                r = OptExpr(sub);
                tls_114e4 = 1;
                if (r->opcode != 0x52d || (((1 << r->src->kind) & 6) && r->src->sym->def != 0) ||
                    (((1 << r->src->next->kind) & 6) && r->src->next->sym->def != 0)) {
                    FreeList(blk);
                    return 0;
                }
                FreeList(blk);
            }
        }
    }
    return 1;
}
