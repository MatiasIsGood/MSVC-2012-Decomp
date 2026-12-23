// Finishing the remainder of a partially inlined function: replace the inlinee's
// body with the remainder and wire the entries through a switch.
// build: ltcg
#include "tuple.h"

struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *destination; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };
struct tagBLOCKLIST { tagBLOCK *block; tagBLOCKLIST *next; int field_8; };
struct tagEHFLAG { tagEHFLAG *next; tagSYM *sym; };
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 lo;
    __int64 hi;
    Tuple *label;
    char field_20[0x28];
};
struct tagPROBEINFO {
    char field_0[0x16];
    unsigned short field_16;
    char field_18[8];
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
};
enum tagMEMPOOL { POOL_9 = 9 };
enum POGOBRANCHTYPE { PBT_3 = 3 };

void PtInlCodeMotion(tagFUNC *, tagBLOCKLIST **, unsigned long *);
tagBV *BvAllocPbv(tagMEMPOOL);
void PtInlFindRemainderParams(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
Tuple *PtInlUpdateEntryParamList(tagFUNC *, Tuple *, tagBV *, tagBV *, tagBV *, unsigned long);
void SbvFree(tagBV *);
void PtInlClearFuncAttribs(tagFUNC *);
void RdrSetXmmFlagsFromTuple(tagFUNC *, Tuple *);
void PtInlDeleteBlock(tagFUNC *, tagBLOCK *, Tuple **, int);
void PtInlKeepBlock(tagFUNC *, tagBLOCK *, Tuple *, tagBV *, tagBV *);
int PogoGetProfileCount(unsigned, __int64 *);
tagPROBEINFO *PogoSetBranchInfo(Tuple *, POGOBRANCHTYPE, unsigned);
Tuple *SwGenSwitch(casenode_st *, Tuple *);
char *getmem(unsigned, unsigned);

#pragma warning(disable: 4483)
extern "C" Tuple *__fastcall __identifier("?MakeTmpCompare@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")
    (unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);

extern __declspec(thread) int tls_1073c;          // PogoFlag
extern __declspec(thread) tagEHFLAG *tls_db4c;    // EH flags root
extern __declspec(thread) Tuple *tls_db14;        // EH flag inits
extern TupleType g_103ea4a0;                     // the common tuple type 0x1004

// @ 0x1017e630 open 90% regalloc: f and list land in different registers, the TLS base is read in another form, and the profile block order differs
void __fastcall PtInlFinishRemainder(tagFUNC *f, tagBLOCKLIST *list, unsigned long mask)
{
    Tuple *entryT = Tuple::FindNext(f->graph->first->marker, 0x17);
    tagEHFLAG *ef;
    for (ef = tls_db4c; ef; ef = ef->next) {
        for (Tuple *t = entryT->next; t; t = t->next) {
            if ((t->flags & TUPLE_IS_INSTR) && Tuple::FindDstSym(t, ef->sym)) {
                Tuple::Remove(t, 0);
                break;
            }
        }
    }
    if (tls_1073c == 0)
        PtInlCodeMotion(f, &list, &mask);
    tagBV *a = BvAllocPbv(POOL_9);
    a->pool = 9;
    tagBV *b = BvAllocPbv(POOL_9);
    b->pool = 9;
    PtInlFindRemainderParams(f, list, a, b);
    tagBV *c = BvAllocPbv(POOL_9);
    c->pool = 9;
    Tuple *sel = PtInlUpdateEntryParamList(f, entryT, a, b, c, mask);
    SbvFree(a);
    PtInlClearFuncAttribs(f);
    Tuple *pending = 0;
    for (Tuple *fm = entryT->parameters; fm; fm = fm->next)
        RdrSetXmmFlagsFromTuple(f, fm);
    tagBLOCK *last = f->graph->last;
    for (tagBLOCK *blk = f->graph->first->next; blk != last; ) {
        tagBLOCK *next = blk->next;
        if (blk->flags & 2) {
            PtInlKeepBlock(f, blk, pending, b, c);
            pending = 0;
        } else
            PtInlDeleteBlock(f, blk, &pending, 1);
        blk = next;
    }
    SbvFree(b);
    SbvFree(c);
    Tuple *where = entryT;
    tls_db14 = where;
    for (ef = tls_db4c; ef; ef = ef->next) {
        Tuple *zero = Tuple::MakeIntConst(g_103ea4a0, 0);
        Tuple *dst = Tuple::MakeSym(0x4fc, g_103ea4a0, ef->sym);
        where = Tuple::MakeUnary(0x510, g_103ea4a0, dst, zero, Tuple::InsertAfter, where);
        where->line = 0;
        where->dst->operandFlags |= 0x2000;
    }
    tls_db14 = where;
    if (mask > 1) {
        if (tls_1073c != 2) {
            casenode_st *head = 0;
            casenode_st *prev = 0;
            int n = 0;
            for (tagBLOCKLIST *e = list; e; e = e->next, n++) {
                casenode_st *cn = (casenode_st *)getmem(8, sizeof(casenode_st));
                cn->prev = prev;
                if (prev != 0)
                    prev->next = cn;
                else
                    head = cn;
                cn->lo = n;
                cn->hi = n;
                cn->label = Tuple::FindOrMakeAnAdjacentLabel(e->block->marker);
                cn->next = 0;
                prev = cn;
            }
            Tuple *tmp = Tuple::MakeTmpVar(g_103ea4a0);
            Tuple *leaf = Tuple::MakeSym(0x4fc, g_103ea4a0, tmp->dst->sym);
            Tuple *asg = Tuple::MakeUnary(0x510, g_103ea4a0, sel, leaf, Tuple::InsertBefore, f->graph->first->last);
            SwGenSwitch(head, asg);
        } else {
            __int64 count = 0;
            PogoGetProfileCount(0, &count);
            __int64 remaining = count;
            Tuple *after = f->graph->first->last->prev;
            int n = 0;
            for (tagBLOCKLIST *e = list; e; e = e->next, n++) {
                __int64 cnt_e = e->field_8;
                if (e->next == 0) {
                    Tuple *lab = Tuple::FindOrMakeAnAdjacentLabel(e->block->marker);
                    after = Tuple::MakeBranch(0x547, 0, lab, 0, 0, Tuple::InsertAfter, after);
                } else {
                    Tuple *nconst = Tuple::MakeIntConst(g_103ea4a0, n);
                    Tuple *cmp = __identifier("?MakeTmpCompare@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z")(0x53d, g_103ea4a0, sel, nconst, Tuple::InsertAfter, after);
                    Tuple *lab = Tuple::FindOrMakeAnAdjacentLabel(e->block->marker);
                    Tuple *br = Tuple::MakeBranch(0x546, 1, lab, cmp->dst, cmp, Tuple::InsertAfter, cmp);
                    tagPROBEINFO *pi = PogoSetBranchInfo(br, PBT_3, 0);
                    pi->field_20 = (int)cnt_e;
                    pi->field_24 = (int)(cnt_e >> 32);
                    remaining -= cnt_e;
                    pi->field_28 = (int)remaining;
                    pi->field_2c = (int)(remaining >> 32);
                    pi->field_16 |= 0x10;
                    after = br;
                }
            }
        }
    } else {
        Tuple *lab = Tuple::FindOrMakeAnAdjacentLabel(list->block->marker);
        Tuple::MakeBranch(0x547, 0, lab, 0, 0, Tuple::InsertBefore, f->graph->first->last);
    }
}
