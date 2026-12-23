// @ 0x1017f730 open 85%
// PtInlInitialTest from ptinl.obj (2005 reference: ptinl.c PtInlInitialTest; the 17.00 version
// picks the partial-inline shape from the entry function's attributes).

#include "tuple.h"

struct tagFUNC;
struct tagSYM;

struct tagSYMBOL {
    char field_0[0x3b];
    unsigned typeFlags;             // 0x3b
    char field_3f[5];
    unsigned long typeIndex;        // 0x44
};
struct tagBV {
    char pad_0[4];
    unsigned char pool;             // 0x4
};
struct CGNODE {
    char pad_0[0x40];
    tagBV *shape;                   // 0x40
    char pad_44[0xba];
    unsigned char field_fe;         // 0xfe
};
struct SSR_FUNC {
    char pad_0[0x20];
    unsigned flags;                 // 0x20
    char pad_24[0x34];
    CGNODE *cg;                     // 0x58
    unsigned flags50;               // 0x5c
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x0
    tagBLOCK *last;                 // 0x4
};
struct tagFUNC {
    SSR_FUNC *entry;                // 0x0
    char field_4[4];
    tagFLOWGRAPH *graph;            // 0x8
    char field_c[0xd8];
    unsigned flags;                 // 0xe4
    unsigned flags2;                // 0xe8
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, PogoMasterFlag;
extern int PogoIncrementalAllowed;
extern __declspec(thread) int tls_123f4, tls_dcf4;

TupleType MscFunctionReturnType(tagSYMBOL *);
int PtInlHasBigStack(tagFUNC *);
bool PtInlHasStructParam(tagSYMBOL *, TupleType);
tagSYM *EntryHasReturnUDT(Tuple *);
int InlCheckInlineeAttribsPostCanon(tagFUNC *, Tuple *, int, int);
void SSSetEEAlwaysPartialInline(tagSYMBOL *, unsigned char);
tagBV *BvAllocPbv(int);
void PtInlGetPartialInlineeShape(tagFUNC *);

void PtInlInitialTest(tagFUNC *f)
{
    TupleType retType = MscFunctionReturnType((tagSYMBOL *)f->entry);
    int ok = 0;

    if (tls_dcf4 != 0 && FWvmSafe.value == 0 && PogoMasterFlag.value != 1 && PogoIncrementalAllowed == 0
        && (PogoMasterFlag.value == 0 || (f->entry->cg->field_fe & 1) == 0)
        && (f->entry->flags & 0x3440) == 0
        && (f->entry->flags50 & 0x40) != 0
        && (f->entry->flags50 & 0x82000) == 0
        && (f->flags & 0x40) == 0
        && (f->flags & 0x800000) == 0
        && (f->flags2 & 0x800000) == 0
        && PtInlHasBigStack(f) == 0
        && !PtInlHasStructParam((tagSYMBOL *)f->entry, retType)) {
        Tuple *t = Tuple::FindNext(f->graph->first->first, 0x17);
        int udt = EntryHasReturnUDT(t) != 0;
        int arg = 0;
        if (f->flags & 0xa00000)
            arg = 1;
        if (InlCheckInlineeAttribsPostCanon(0, 0, arg, udt) != 0
            && tls_123f4 == 0
            && (f->entry->flags50 & 0x10000000) == 0)
            ok = 1;
    }
    SSSetEEAlwaysPartialInline((tagSYMBOL *)f->entry, ok);
    tagBV *shape = BvAllocPbv(5);
    shape->pool = 5;
    f->entry->cg->shape = shape;
    if (PogoMasterFlag.value == 0 && ok)
        PtInlGetPartialInlineeShape(f);
}
