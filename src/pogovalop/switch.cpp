// Pogo switch optimisation: the case tree and its profile data.
#include "fleet/pogovalop_s059.h"

void __fastcall PogoSwUnlinkCase(casenode_st *node);
char *getmem(unsigned pool, unsigned size);

enum _pogo_probe_type { PROBE_TYPE_DEAD_SWITCH = 0xc };

tagPROBEINFO *__fastcall PogoAllocProbeInfoFromPool(_pogo_probe_type type, int);
struct ProbeData {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
};
struct SwitchData {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    ValueRange *range;
};

int __cdecl PogoPrint(int, const char *, ...);
extern char g_1003d060[];

// @ 0x1021c690 open other: the original uses a 64-bit scan with an ebp frame and a stack slot for node counts; the build keeps the counts in registers
casenode_st *__fastcall PogoSwFrequentCase(casenode_st *a, tagPROBEINFO *info, int mode)
{
    (void)info;
    if (mode != 0)
        return 0;
    if (a->field_20 == 2) {
        PogoSwUnlinkCase(a);
        return a;
    }
    __int64 countNext = 1;
    for (casenode_st *p = a->next; p; p = p->next) {
        if (p->field_18 == a->field_18 &&
            p->field_8 == (__int64)a->field_8 - (__int64)a->field_c + (__int64)a->field_10)
            ++countNext;
    }
    __int64 countPrev = 1;
    for (casenode_st *p = a->prev; p; p = p->prev) {
        if (p->field_18 == a->field_18 &&
            p->field_8 == (__int64)a->field_8 + (__int64)a->field_c)
            ++countPrev;
    }
    if (countNext - countPrev < 3 || countPrev < 0)
        return 0;
    casenode_st *copy = (casenode_st *)getmem(0, 0x48);
    for (int i = 0; i < 0x12; ++i)
        ((int *)copy)[i] = ((int *)a)[i];
    a->delta.value = 0;
    return copy;
}

// @ 0x1021c190 exact
void __fastcall PogoSwCombineCase(casenode_st *a, casenode_st *b, int mode)
{
    if (mode == 0) {
        b->delta.value += a->delta.value;
        b->field_30 = a->field_30;
    } else if (mode == 1) {
        for (casenode_st *p = b; p; p = p->next)
            p->field_38 += a->delta.value;
    } else if (mode == 2) {
        if (a->delta.value != 0) {
            PogoPrint(0x85, g_1003d060, a->field_8, a->field_c, a->field_10,
                      a->field_14, a->delta.parts.low, a->delta.parts.high);
        }
    }
    if (a->prev)
        a->prev->next = a->next;
}

// @ 0x1021bff0 exact
void __fastcall PogoSwAdjustBinarySplit(casenode_st *node)
{
    casenode_st *prev = node->prev;
    if (prev)
        prev->next = 0;
    node->next->prev = 0;
    __int64 delta = node->field_30 + node->delta.value;
    for (casenode_st *p = node->next; p; p = p->next) {
        p->field_30 -= delta;
        p->field_38 -= node->field_38;
    }
    __int64 delta2 = node->field_20 + node->delta.value;
    for (casenode_st *p = prev; p; p = p->prev)
        p->field_20 -= delta2;
}

// @ 0x1021c050 exact
void __fastcall PogoSwAdjustForRemovedCase(casenode_st *node, int flag)
{
    __int64 delta = node->delta.value;
    for (casenode_st *p = node->next; p->next; p = p->next) {
        p->field_30 -= delta;
        if (flag)
            p->field_38 -= delta;
    }
    for (casenode_st *p = node->prev; p; p = p->prev)
        p->field_20 -= delta;
}

// @ 0x1021c630 exact
void __fastcall PogoSwExpandTemplate(tagPROBEINFO *info, casenode_st *node)
{
    unsigned i = 0;
    if (*info->count) {
        casenode_st *n = node;
        while (n = n->prev) {
            if (n->delta.value != 0) {
                ValueRange *r1 = *info->ranges1;
                r1[i].low = n->field_8;
                r1[i].high = n->field_c;
                ValueRange *r2 = *info->ranges2;
                r2[i].low = n->delta.parts.low;
                r2[i].high = n->delta.parts.high;
                ++i;
            }
        }
    }
    *info->count = i;
    info->field_4 = 0x14;
}

// @ 0x1021c220 exact
Tuple *__fastcall PogoSwDeadSwitch(Tuple *t)
{
    Tuple *where = t->next;
    SwitchData *sw = (SwitchData *)where->field_28;
    tagPROBEINFO *info = PogoAllocProbeInfoFromPool(PROBE_TYPE_DEAD_SWITCH, 0);
    Tuple *probe = Tuple::MakeProbeWithInfo(info);
    ValueRange *r = sw->range;
    ProbeData *pd = (ProbeData *)probe->field_28;
    pd->field_18 = r->low;
    pd->field_1c = r->high;
    Tuple::InsertBefore(where, probe);
    return probe;
}

// @ 0x1021c790 forced 0,2,1,3
tagPOGOVALUEPROBE *__fastcall PogoSwLookupSwitch(unsigned value)
{
    tagPOGOVALUEPROBE *p = tls_107f0;
    while (p->value != value)
        p = p->next;
    return p;
}

// @ 0x1021cc70 exact
void __fastcall PogoSwUnlinkCase(casenode_st *node)
{
    node->next->prev = node->prev;
    if (node->prev)
        node->prev->next = node->next;
}
