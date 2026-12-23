// Functions of wpautl.obj, misc.obj and sizemd.obj brought together in one file.
// build: ltcg /GS
#include "tuple.h"
#include "paraminfo.h"
#include "real_constant.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, PogoMasterFlag;
char *getmem(unsigned pool, unsigned size);

struct tagBV;
struct tagWPARANGEDESC;

struct tagCONSTPARAMINFO {
    unsigned char param;
    char field_1[23];
};

struct tagMEMREFALIGNPARAMINFO {
    unsigned char param, alignment;
};

struct tagWPARANGEPARAMINFO {
    unsigned char param;
    tagWPARANGEDESC *range;
};

struct tagCALLGRAPHNODE {
    char field_0[0x28];
    tagCONSTPARAMINFO *constants;
    void *field_2c;
    tagMEMREFALIGNPARAMINFO *alignments;
    tagWPARANGEPARAMINFO *ranges;
    tagBV *restrictParams;
    tagBV *almostRestrictParams;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;             // 0x00
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    char field_9[0xf];
    Tuple *field_18;            // 0x18
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};

struct tagFLOWGRAPH {
    tagBLOCK *blocks;
};

struct tagFUNC {
    tagSYMBOL *func_symbol;     // 0x00
    tagSYMBOL *returnSymbol;    // 0x04
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0x34];
    tagWPAPARAMINFO *params;    // 0x40
};

int WpaWpaParamIsRestrict(tagSYMBOL *sym, unsigned char param);
int WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index);
int WpaWpaParamHasKnownMemRefAlign(unsigned param, tagSYMBOL *sym, unsigned char *index);
int WpaWpaParamHasRange(unsigned param, tagSYMBOL *sym, unsigned char *index);

// Defined here so that the whole-program link can see that it leaves ecx, its argument, alone.
__declspec(noinline) tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 || !sym->entry)
        return 0;
    return sym->entry->restrictParams;
}

// @ 0x10138530 open 89% regalloc: func stays in eax and the parameter counter in bl where the original keeps func in esi and the counter in dh on the stack; the entry ternaries and the info block are laid out differently
void __fastcall WpaMemorizeParamInfo(tagFUNC *func)
{
    tagSYMBOL *sym = func->func_symbol;
    tagBV *restrict = WpaEntryRestrictParamInfo(sym);
    tagCALLGRAPHNODE *entry = sym->entry;
    tagCONSTPARAMINFO *constants = entry ? entry->constants : 0;
    tagMEMREFALIGNPARAMINFO *aligns = entry ? entry->alignments : 0;
    tagWPARANGEPARAMINFO *ranges = entry ? entry->ranges : 0;
    tagWPAPARAMINFO *list = 0;
    unsigned char index;
    unsigned char param = 1;

    if (Ltcg.value && (restrict || constants || aligns || ranges)) {
        tagSYMBOL *returnSym = func->returnSymbol;
        if (returnSym) {
            int isRestrict = WpaWpaParamIsRestrict(sym, param);
            int hasAlign = WpaWpaParamHasKnownMemRefAlign(param, sym, &index);
            if (isRestrict || hasAlign) {
                tagWPAPARAMINFO *info = (tagWPAPARAMINFO *)getmem(0, sizeof(tagWPAPARAMINFO));
                info->next = list;
                info->symbol = returnSym;
                list = info;
                if (isRestrict)
                    info->isRestrict = 1;
                if (hasAlign)
                    info->alignment = aligns[index].alignment;
            }
            param = 2;
        }
        Tuple *p = Tuple::FindNext(func->graph->blocks->first, 0x17)->parameters;
        while (p) {
            int isRestrict = WpaWpaParamIsRestrict(sym, param);
            int isConst = WpaWpaParamIsConst(param, sym, &index);
            int hasAlign = WpaWpaParamHasKnownMemRefAlign(param, sym, &index);
            int hasRange = WpaWpaParamHasRange(param, sym, &index);
            if (hasAlign || isRestrict || isConst || hasRange) {
                tagWPAPARAMINFO *info = (tagWPAPARAMINFO *)getmem(0, sizeof(tagWPAPARAMINFO));
                info->next = list;
                info->symbol = p->sym->symbol;
                list = info;
                if (isRestrict)
                    info->isRestrict = 1;
                if (isConst)
                    info->constant = &constants[index];
                if (hasAlign)
                    info->alignment = aligns[index].alignment;
                if (hasRange)
                    *(tagWPARANGEPARAMINFO **)info->field_c = &ranges[index];
            }
            ++param;
            p = p->next;
        }
    }
    func->params = list;
}

// The fmath constants MscFltInit sets up, and the operations it validates.
extern s_realt Flzero, Flone, Flnegone, Fltwo, Flthree, Flnegzero, Flnegzeropointfive, Flqnan,
                Flmaxsignint64, Fltwopow64;

enum FPMOperation { FPM_OPERATION_UNKNOWN = 0 };
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);
extern "C" int __cdecl _FMadd(s_realt *, s_realt *, s_realt *, int);
extern "C" int __cdecl _FMmul(s_realt *, s_realt *, s_realt *, int);
extern "C" int __cdecl _FMsub(s_realt *, s_realt *, s_realt *, int);
extern "C" int __cdecl _FMdiv(s_realt *, s_realt *, s_realt *, int);
// The original's whole-program link passed this one's first two arguments in registers and left the
// round argument on the stack for the caller to clean.
extern "C" int __fastcall _FMneg(s_realt *, s_realt *, int);

// @ 0x100f36e0 open 76% frame: the original frame has 4 bytes of alignment padding (0x14 against 0x10); its FMneg call also takes two arguments in registers and pops the third
void __fastcall MscFltInit()
{
    s_realt t;
    t.value = 2147483648.0;
    t.precision = 4;
    _FMadd(&t, &t, &t, FPMOperationIsAllowed((FPMOperation)0x21));
    _FMmul(&t, &t, &Fltwopow64, FPMOperationIsAllowed((FPMOperation)0x21));
    t.value = 2147483648.0;
    t.precision = 4;
    _FMmul(&t, &t, &t, FPMOperationIsAllowed((FPMOperation)0x21));
    _FMadd(&t, &t, &Flmaxsignint64, FPMOperationIsAllowed((FPMOperation)0x21));
    t.value = 1.0;
    t.precision = 4;
    _FMsub(&Flmaxsignint64, &t, &Flmaxsignint64, FPMOperationIsAllowed((FPMOperation)0x21));
    Flzero.value = 0;
    Flzero.precision = 4;
    Flone.value = 1;
    Flone.precision = 4;
    Flnegone.value = -1;
    Flnegone.precision = 4;
    Fltwo.value = 2;
    Fltwo.precision = 4;
    Flthree.value = 3;
    Flthree.precision = 4;
    _FMdiv(&Flnegone, &Fltwo, &Flnegzeropointfive, FPMOperationIsAllowed((FPMOperation)0x21));
    _FMneg(&Flzero, &Flnegzero, FPMOperationIsAllowed((FPMOperation)0x21));
    *(unsigned long long *)&Flqnan = 0x7ff8000000000000;
    Flqnan.precision = 8;
}

// The case list SmdByteSwitch walks: each node holds the 64-bit span of its case values.
struct casenode_st {
    casenode_st *next;          // 0x00
    casenode_st *prev;          // 0x04
    __int64 lo;                 // 0x08
    __int64 hi;                 // 0x10
};

unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int zero);

// @ 0x10166040 open 84% regalloc: the tuple, case node and switch tuple stay in other registers than the original's (node in edx, dst in ebx, the 0x514 tuple in ebx) and the byte test is ordered differently
void __fastcall SmdByteSwitch(casenode_st *node, Tuple *t, int size)
{
    if (t->opcode != 0x510)
        return;
    Tuple *dst = t->dst;
    unsigned bit = 1 << dst->kind;
    if (!(bit & 6))
        return;
    tagSYM *dstSym = dst->sym;
    if (dstSym->kind != 3)
        return;
    Tuple *src = t->src;
    if (src->kind != 1)
        return;
    if (src->field_28 == 0)
        return;
    tagSYM *srcSym = src->sym;
    if (srcSym->kind != 3)
        return;
    if (srcSym->field_18 == 0)
        return;
    Tuple *u = t->prev;
    if (u != srcSym->field_18)
        return;
    if (u->opcode != 0x514)
        return;
    if ((u->src->type.bits & 0xfff) != bit)
        return;
    int isSigned = (u->src->type.bits & 0x1f000) == 0x1000;
    int bad = 0;
    while (size--) {
        if (bad)
            return;
        __int64 lo = node->lo, hi = node->hi;
        while (lo <= hi) {
            int byte = isSigned ? (signed char)(int)lo : (unsigned char)(int)lo;
            if (lo != (__int64)byte) {
                bad = 1;
                break;
            }
            ++lo;
        }
        node = node->next;
    }
    if (bad)
        return;
    u->opcode = MapOpcode(0x510);
    u->type = u->src->type;
    SzoRetypeLeaf(u->dst, u->src->type, 0);
    SzoRetypeLeaf(t->dst, u->src->type, 0);
    SzoRetypeLeaf(t->src, u->src->type, 0);
    t->type = u->src->type;
}



