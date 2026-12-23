// @ 0x101b0660 open 59% other: body reconstructed from the listing only (no reference source); helper signatures guessed from registers, so call names and the size/shift chain differ
// CgiBlkInitOrMovToCall from cgintrin.obj: rewrites a block init or a mov into a call.
// Reconstructed from the listing; helper names are the ones the original calls.
#include "tuple.h"

extern TupleType g_103fa5e8;
extern TupleType g_103fa5cc;
extern const char *g_1001b2b0;
extern const char *g_1001b2b8;

void __fastcall CgiBlockIntrinToCallRemoveExtraSources(Tuple *t);
Tuple *__fastcall LoMakeTmpVarReg(TupleType *ty);
Tuple *__fastcall LoForceOprToType(Tuple *t, Tuple *reg);
Tuple *__fastcall MakeUnary(unsigned opcode, Tuple *src, TupleType *ty);
Tuple *__fastcall MakeBinary(unsigned opcode, Tuple *a, Tuple *b, TupleType *ty);
Tuple *__fastcall MakeIntConst(long long value, TupleType *ty);
void __fastcall ReplaceSrc(Tuple *t, Tuple *src);
void __fastcall SzoRetypeLeaf(Tuple *t, int, TupleType *ty);
struct tagSYMBOL;
Tuple *__fastcall MakeUserAddr(tagSYMBOL *sym, int, TupleType *ty);
tagSYMBOL *__fastcall libentry(const char *name, int type, unsigned long flags);

Tuple *__fastcall ChangeToCall(Tuple *t, unsigned opcode, Tuple *dst);
void __fastcall LoLowerCall(Tuple *t);

Tuple *__fastcall CgiBlkInitOrMovToCall(Tuple *t, unsigned char isInit, Tuple **const pp)
{
    Tuple *src;
    Tuple *node;
    Tuple *reg;
    Tuple *res;
    int size;

    CgiBlockIntrinToCallRemoveExtraSources(t);
    size = (short)t->field_40;
    Tuple *p = t->src;
    p = *(Tuple **)((char *)p + 4);
    p = *(Tuple **)((char *)p + 4);
    node = *(Tuple **)((char *)p + 0x24);
    node = *(Tuple **)((char *)node + 0x18);
    src = node->src;
    if (src->kind != 7) {
        reg = LoMakeTmpVarReg(&g_103fa5e8);
        Tuple *f = LoForceOprToType(node, reg);
        res = MakeUnary(0x13b, f, &g_103fa5e8);
    } else {
        long long value = (long long)size * (long long)*(int *)((char *)src + 0x28);
        Tuple *c = MakeIntConst(value, &node->type);
        ReplaceSrc(node, c);
        res = c;
    }
    size >>= 1;
    if (size != 0) {
        int bit = 1;
        while (size >>= 1)
            bit++;
        Tuple *k = MakeIntConst(bit, &g_103fa5cc);
        res = MakeBinary(0x288, res, k, &g_103fa5e8);
    }
    if (pp[0] != node->dst) {
        ReplaceSrc(node, res);
    }
    SzoRetypeLeaf(node->dst, 0, &g_103fa5e8);
    node->type = g_103fa5e8;
    SzoRetypeLeaf(res, 0, &g_103fa5e8);
    const char *entry = isInit ? g_1001b2b0 : g_1001b2b8;
    Tuple *fn = MakeUserAddr(libentry(entry, 0, 0), 0, 0);
    Tuple *call = ChangeToCall(node, 0x18, fn);
    LoLowerCall(call);
    return call;
}
