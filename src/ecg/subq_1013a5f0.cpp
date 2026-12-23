#include "invasion.h"

struct tagSBV;
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
unsigned char SbvOrWithChange(tagBV *, tagBV *);
void GetCOMInterfaceTypes(tagBV *);
void ECGGetEscapingTypesFromEntryPoints(tagBV *, tagBV *);
void ECGGetInvadingTypesFromEntryPoints(tagBV *, tagBV *);
void ECGInvasionRelationClosure(tagBV *, tagBV *);
void ECGGetEntryPointsFromEscapingTypes(tagBV *, tagBV *);
void ECGGetEscapingTypesFromEgressPoints(tagBV *, tagBV *);
void ECGGetVirtualMemberFunctions(tagBV *, tagBV *, int (*)(tagSYMBOL *, tagRICHTYPE *));
int EgressFilterFunction(tagSYMBOL *, tagRICHTYPE *);
void AnnotateDetectedOpenTypes(tagBV *);
void freemem(tagMEMPOOL pool);

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

// @ 0x1013a5f0 open 70% regalloc: frame 0x14 vs 0x1c (the original spills all six bit vectors; here two stay in registers), the pool constant lives in ebx there but is re-materialized here, and tmp/changed are edi/esi here vs ebx/edi there 70%
void __fastcall ECGInvasionEscapeAnalysisIterate()
{
    tagMEMPOOL pool = GraphPool;
    tagBV *v0 = NewSet(pool);
    tagBV *v1 = NewSet(pool);
    tagBV *v2 = NewSet(pool);
    tagBV *v3 = NewSet(pool);
    tagBV *v4 = NewSet(pool);
    tagBV *v5 = NewSet(pool);
    GetCOMInterfaceTypes(g_103e7290);
    ECGGetEscapingTypesFromEntryPoints(g_103e72a0, g_103e7294);
    ECGGetInvadingTypesFromEntryPoints(g_103e72a0, g_103e7290);
    tagBV *tmp = NewSet(pool);
    int changed;
    do {
        changed = 0;
        SbvFreeList(v0);
        ECGInvasionRelationClosure(g_103e7290, v0);
        SbvFreeList(v4);
        ECGGetEntryPointsFromEscapingTypes(g_103e7294, v4);
        SbvCopy(tmp, v4);
        SbvMinus(tmp, g_103e72a0);
        if (SbvOrWithChange(g_103e72a0, v4))
            changed = 1;
        SbvFreeList(v2);
        ECGGetEscapingTypesFromEntryPoints(tmp, v2);
        SbvFreeList(v1);
        ECGGetInvadingTypesFromEntryPoints(tmp, v1);
        SbvOr(v0, v1);
        if (SbvOrWithChange(g_103e7290, v0))
            changed = 1;
        SbvFreeList(v5);
        ECGGetVirtualMemberFunctions(tmp, v5, EgressFilterFunction);
        if (SbvOrWithChange(g_103e729c, v5))
            changed = 1;
        SbvFreeList(v3);
        ECGGetEscapingTypesFromEgressPoints(tmp, v3);
        SbvOr(v2, v3);
        if (SbvOrWithChange(g_103e7294, v2))
            changed = 1;
    } while (changed);
    SbvFree(tmp);
    AnnotateDetectedOpenTypes(g_103e7290);
    freemem(GraphPool);
}
