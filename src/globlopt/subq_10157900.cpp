// @ 0x10157900 open 79% other: rebuilt from the 2005 source (globlopt.c) and the 17.00 listing; TLS offsets, spills and the profile block placement still differ (the original has the return blocks inline)
// Turn a counted loop's exit test into a down-counter (2005 source: globlopt.c LoptCountedLoop).
#include "tuple.h"

struct tagSYMBOL;
struct tagBV;
struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *data;
};
struct tagSYM {
    char field_0[0x20];
    unsigned field_20;
    char field_24[0x38];
    tagGOPTLIST *defs;      // 0x5c
    tagGOPTLIST *uses;      // 0x60
};
struct tagLOOP {
    char field_0[0x28];
    int count;              // 0x28
    Tuple *countCmp;        // 0x2c
};
struct tagFUNC {
    char field_0[0x48];
    int lineBase;           // 0x48
};

extern int tls_index;
extern __declspec(thread) unsigned tls_de00;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagBV *tls_dd84;

int LoptIsInductionVariable(Tuple *);
void SbvSetBit(tagBV *, unsigned long);
Tuple *LoptMakeLoopCountTemp(tagLOOP *, tagFUNC *);
Tuple *LoptFindIncrementAddSub(tagSYM *, tagLOOP *);
tagGOPTLIST *GoptListPush(tagGOPTLIST *, void *);
Tuple *MakeIntConst(TupleType, __int64);
Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *(__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *(__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *FindUse(Tuple *, Tuple **);
Tuple *HshEnter(unsigned long, TupleType, Tuple *);
void PogoFixCBranch(Tuple *, int);
int LoptDeadStores(tagLOOP *, int);

static unsigned char &GMark(Tuple *t) { return *(unsigned char *)((char *)t + 0x25); }

void __fastcall LoptCountedLoop(tagLOOP *loop, tagFUNC *func)
{
    if (!loop->count)
        return;
    Tuple *cmp = loop->countCmp;
    tagSYM *ivs = cmp->src->sym;
    if (!LoptIsInductionVariable(cmp->src)) {
        SbvSetBit(tls_dd84, ivs->field_20);
        return;
    }
    Tuple *c = cmp->src->next;
    if (c->kind == 7 && c->field_28 == 0 && c->field_2c == 0) {
        Tuple *inc = LoptFindIncrementAddSub(ivs, loop);
        if (inc) {
            if (inc->opcode == 0x52c) {
                c = inc->src->next;
                if (c->kind == 7 && c->field_28 == -1 && c->field_2c == -1)
                    return;
            } else if (inc->opcode == 0x52d) {
                c = inc->src->next;
                if (c->kind == 7 && c->field_28 == 1 && c->field_2c == 0)
                    return;
            }
        }
    }
    tagGOPTLIST *n;
    for (n = ivs->uses; n; n = n->next)
        if (GMark((Tuple *)n->data) != 4 && (Tuple *)n->data != cmp)
            return;
    if (!ivs->defs || ivs->defs->next)
        return;
    Tuple *tmp = LoptMakeLoopCountTemp(loop, func);
    tls_dcbc = cmp->line;
    if (cmp->line)
        tls_dcb0 = cmp->line + func->lineBase;
    Tuple *t = MakeTmpBinary(0x52d, *(TupleType *)&tls_de00, tmp, MakeIntConst(*(TupleType *)&tls_de00, 1),
                             (Tuple *(__fastcall *)(Tuple *, Tuple *))Tuple::InsertBefore, cmp);
    GMark(t) = 4;
    ivs->uses = GoptListPush(ivs->uses, t);
    t = MakeUnary(0x510, *(TupleType *)&tls_de00, t->dst, tmp,
                  (Tuple *(__fastcall *)(Tuple *, Tuple *))Tuple::InsertBefore, cmp);
    GMark(t) = 4;
    ivs->defs = GoptListPush(ivs->defs, t);
    cmp->type.bits = tls_de00;
    Tuple::ReplaceSrc(cmp, cmp->src, tmp);
    Tuple::ReplaceSrc(cmp, cmp->src->next, MakeIntConst(*(TupleType *)&tls_de00, 0));
    Tuple *x;
    Tuple *br = FindUse(cmp, &x);
    if (tls_1073c)
        PogoFixCBranch(br, 4);
    br->condition = (br->condition & 0xe4) | 4;
    cmp->field_2c = (int)HshEnter(0x542, *(TupleType *)&tls_de00, cmp->src->next);
    LoptDeadStores(loop, 3);
}
