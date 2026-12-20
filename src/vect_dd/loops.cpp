// build: /Ob1
// Loop nesting and subscript records used by data-dependence analysis.
#include "vect.h"

struct tagBV {
    void *nodes;
    unsigned char pool;
};
enum tagMEMPOOL { InnerLoopPool = 9, DependencePool = 0x21 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
char *getmem(unsigned pool, unsigned size);

struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;
};

struct tagDDReference {
    char field_0[8];
    Tuple *statement;
    tagBLOCK *block;
    char field_10[0xc];
};
extern __declspec(thread) unsigned tls_f5c0; // reference count

struct StatementLink {
    tagBLOCK *block;
    StatementLink *next;
    int field_8;
};

struct tagDD_SCC {
    char field_0[0xc];
    StatementLink *statements;
};

struct tagDDEdge {
    tagDDEdge *next;
    char field_4[0x1c];
    int count;
    char field_24[0x10];
};
extern __declspec(thread) tagDDEdge *tls_f5b8;
struct DVLIST {
    DVLIST *next;
    unsigned *directions;
};
bool VECT_IsInvariantStructAccess(Tuple *, Tuple *);

class DataDependence {
    static tagDDEdge *DD_AllocateEdge();
    static void DD_SetSepDirection(int, DVLIST *, int);
    static bool DD_LoopNotCanonical(Tuple *);
    static void DD_AddReferenceToLoopNest(Tuple *, Tuple *, tagBLOCK *);
    static void DD_AddUnParsableLoopReference(Tuple *, Tuple *, tagBLOCK *);
    static void DD_TrapezoidalAnalysisHelper(tagFUNC *, Tuple *, Tuple *, Coefficient **);
    static Tuple *DD_TrapezoidalAnalysis(tagFUNC *, Tuple *);
    static int DD_ExtractLoopBound(Tuple *, bool, int, int);
    static int DD_ExtractLoopBoundCoeff(int, int, bool, int, Tuple *[], tagDDReference *, tagDDReference *);
    static int DD_ExtractLoopBoundCoeff_ForRef(int, int, bool, int, Tuple *[], tagDDReference *);
    static Subscript *DD_SortSubscriptList(Subscript *);
    static bool DD_SimpleIVExpression(Tuple *);
    static Coefficient *DD_GetCoefficientNode(Tuple *, Tuple *, Coefficient *, int *, Subscript **);
    static Coefficient *DD_GetCoefficientNodeDoubleIV(Tuple *, Tuple *, Coefficient *, int *, Subscript **);
    static int DD_DeriveRequiredVectorSize(int count, char levels[]);
    static bool DD_SubscriptsFromCommonLoops(int count, char levels[], int common, Tuple *loops[]);
    static Tuple *DD_DeriveDoLoopStrideFromIv(Tuple *iv);
    static void DD_SetDoLoopLevels(Tuple *loop, int level);
    static void DD_SetDoLoopLevelsInner(Tuple *loop, int level);
    static void DD_MarkNestWithBadDD(Tuple *loop);
    static void DD_RecordInnerLoopUse(tagBV **uses, int index);
    static tagDDReference *DD_AllocateReference();
    static void DD_PushStmtIntoContainingSCC(tagBLOCK *block, tagDD_SCC *component);
    static Subscript *DD_CreateNPushSubscript(Tuple *owner);
    static Coefficient *DD_CreateNPushCoeff(Subscript *sub, Tuple *iv);
    static bool DD_IsZIV(Subscript *a, Subscript *b);
public:
    static int DD_DeriveDoLoopLevelFromIv(Tuple *iv);
};

static __forceinline VectInfo *LoopInfo(Tuple *loop)
{
    return (VectInfo *)loop->field_3c;
}

// The first edge holds the allocation count; link the preceding slot to the new one.
// @ 0x100ed540 exact
tagDDEdge *DataDependence::DD_AllocateEdge()
{
    int index = tls_f5b8->count;
    tls_f5b8[index - 1].next = &tls_f5b8[index];
    tls_f5b8->count = index + 1;
    return &tls_f5b8[index];
}

// @ 0x101606a0 exact
void DataDependence::DD_AddUnParsableLoopReference(Tuple *, Tuple *ref, tagBLOCK *block)
{
    ref->field_14 = 0;
    Tuple *loop = block->loop;
    if (!VECT_IsInvariantStructAccess(ref, loop)) {
        DD_MarkNestWithBadDD(loop);
        DD_AddReferenceToLoopNest(0, ref, block);
    }
}

// DD_TrapezoidalAnalysis (0x101647f0) is in vect_dd/trapezoidal_ltcg.cpp (its helper's dead arguments need ltcg).

// @ 0x101a4570 open regalloc: the original loads kind into al and reloads stride after the comparison instead of keeping it in eax
bool DataDependence::DD_LoopNotCanonical(Tuple *loop)
{
    VectInfo *info = LoopInfo(loop);
    if (!info->lowerCoefficients || !info->upperCoefficients || info->stride->kind != 7 ||
        info->stride->field_28 != 1 || info->stride->field_2c != 0)
        return true;
    return false;
}

// @ 0x100edbd0 open regalloc: the build keeps the doubled level in edi rather than reusing ecx after testing distance
void DataDependence::DD_SetSepDirection(int distance, DVLIST *list, int level)
{
    unsigned *directions = list->directions;
    int shift = 2 * level;
    if (distance > 0)
        *directions = (*directions & ~(3u << shift)) | (1u << shift);
    else if (distance < 0)
        *directions = (*directions & ~(3u << shift)) | (2u << shift);
    else
        *directions = (*directions & ~(3u << shift)) | (3u << shift);
}

// @ 0x100eaea0 forced 0,2,3/1; prio level first
int DataDependence::DD_ExtractLoopBoundCoeff(int level, int index, bool upper, int common,
                                            Tuple *loops[], tagDDReference *, tagDDReference *)
{
    if (level > common)
        return upper ? 0x7fffffff : (int)0x80000000;
    return DD_ExtractLoopBound(loops[level], upper, level, index);
}

// @ 0x100eae70 open regalloc: forcing level to esi and loop to edi still pushes esi rather than ecx and uses eax for the outer-loop walk
int DataDependence::DD_ExtractLoopBoundCoeff_ForRef(int level, int index, bool upper, int common,
                                                   Tuple *loops[], tagDDReference *ref)
{
    Tuple *loop;
    if (level <= common) {
        loop = loops[level];
    } else {
        loop = ref->block->loop;
        if (LoopInfo(loop)->level != level) {
            for (Tuple *p = loop; p; p = LoopInfo(p)->outer) {
                if (LoopInfo(p)->level == level) {
                    loop = p;
                    break;
                }
            }
        }
    }
    return DD_ExtractLoopBound(loop, upper, level, index);
}

// @ 0x100ed0d0 open frame: the build omits the second stack slot holding the initial predecessor of the scan
Subscript *DataDependence::DD_SortSubscriptList(Subscript *head)
{
    Subscript *sorted = 0;
    while (head) {
        Subscript *largest = head, *before = 0;
        Subscript *prev = 0;
        for (Subscript *s = head; s; s = s->next) {
            if (s->number > largest->number) {
                largest = s;
                before = prev;
            }
            prev = s;
        }
        if (before)
            before->next = largest->next;
        else
            head = head->next;
        largest->next = sorted;
        sorted = largest;
    }
    return sorted;
}

// @ 0x101a1150 open frame: the build omits the stack word before saving esi and reloads edx for DD_CreateNPushCoeff
Coefficient *DataDependence::DD_GetCoefficientNode(Tuple *owner, Tuple *expr, Coefficient *current,
                                                   int *count, Subscript **sub)
{
    if (!*sub) {
        *sub = DD_CreateNPushSubscript(owner);
        (*sub)->number = ++*count;
    }
    if ((unsigned char)expr->field_24 || !(*sub)->coefficients || DD_SimpleIVExpression(expr))
        return DD_CreateNPushCoeff(*sub, expr);
    return current;
}

// @ 0x101a0fb0 open frame: missing the stack word at entry; both coefficient calls still receive the unused expression argument
Coefficient *DataDependence::DD_GetCoefficientNodeDoubleIV(Tuple *owner, Tuple *expr, Coefficient *current,
                                                           int *count, Subscript **sub)
{
    if (!*sub) {
        *sub = DD_CreateNPushSubscript(owner);
        (*sub)->number = ++*count;
    }
    if (expr->opcode == 0x52c || expr->opcode == 0x52d) {
        DD_CreateNPushCoeff(*sub, expr);
        return DD_CreateNPushCoeff(*sub, expr);
    }
    return current;
}

static __forceinline VectInfo *LoopForIv(Tuple *iv)
{
    Tuple *loop = iv->prev;
    if (loop->opcode != 0x556)
        loop = loop->prev;
    return LoopInfo(loop);
}

// @ 0x100ed130 exact
int DataDependence::DD_DeriveDoLoopLevelFromIv(Tuple *iv)
{
    return LoopForIv(iv)->level;
}

// @ 0x100ed850 exact
Tuple *DataDependence::DD_DeriveDoLoopStrideFromIv(Tuple *iv)
{
    return LoopForIv(iv)->stride;
}

// @ 0x100e90a0 exact
int DataDependence::DD_DeriveRequiredVectorSize(int count, char levels[])
{
    int size = 0;
    for (int i = 0; i < count; ++i)
        if (levels[i] > size)
            size = levels[i];
    return size;
}

// @ 0x100ece60 exact
bool DataDependence::DD_SubscriptsFromCommonLoops(int count, char levels[], int common, Tuple *[])
{
    for (int i = 0; i < count; ++i)
        if (levels[i] > common)
            return false;
    return true;
}

// @ 0x101a6930 open schedule: the build saves ebx and repeats the sibling test at the bottom instead of jumping to the loop head
void DataDependence::DD_SetDoLoopLevels(Tuple *loop, int level)
{
    for (; loop; loop = LoopInfo(loop)->sibling) {
        LoopInfo(loop)->level = level;
        DD_SetDoLoopLevelsInner(LoopInfo(loop)->inner, level + 1);
    }
}

// @ 0x101a6960 forced 0,5,1,3,4,2
void DataDependence::DD_SetDoLoopLevelsInner(Tuple *loop, int level)
{
    if (!loop)
        return;
    LoopInfo(loop)->level = level;
    if (LoopInfo(loop)->inner)
        DD_SetDoLoopLevelsInner(LoopInfo(loop)->inner, level + 1);
    if (LoopInfo(loop)->sibling)
        DD_SetDoLoopLevels(LoopInfo(loop)->sibling, level);
}

// @ 0x10160b20 exact
void DataDependence::DD_MarkNestWithBadDD(Tuple *loop)
{
    for (; loop; loop = LoopInfo(loop)->outer)
        LoopInfo(loop)->badDependence = true;
}

// @ 0x101aa400 forced frame align pad
void DataDependence::DD_RecordInnerLoopUse(tagBV **uses, int index)
{
    if (!*uses) {
        tagBV *bits = BvAllocPbv(InnerLoopPool);
        bits->pool = InnerLoopPool;
        *uses = bits;
    }
    SbvSetBit(*uses, index);
}

// @ 0x10160af0 exact
tagDDReference *DataDependence::DD_AllocateReference()
{
    tagDDReference *ref = (tagDDReference *)getmem(DependencePool, sizeof(tagDDReference));
    ++tls_f5c0;
    return ref;
}

// @ 0x10167e60 exact
bool DD_ReferenceInLoop(Tuple *loop, tagDDReference *ref)
{
    tagBLOCK *block = (tagBLOCK *)ref->statement->field_2c;
    return loop == block->loop;
}

// @ 0x10191350 forced 0,2,1; shrinkwrap off
void DataDependence::DD_PushStmtIntoContainingSCC(tagBLOCK *block, tagDD_SCC *component)
{
    StatementLink *link = (StatementLink *)getmem(DependencePool, sizeof(StatementLink));
    link->block = block;
    link->next = 0;
    StatementLink *head = component->statements;
    component->statements = link;
    if (head)
        link->next = head;
}

// @ 0x10160330 forced 0,2,1; frame align pad
Subscript *DataDependence::DD_CreateNPushSubscript(Tuple *owner)
{
    Subscript *sub = (Subscript *)getmem(DependencePool, sizeof(Subscript));
    sub->field_28 = 0;
    sub->coefficients = 0;
    sub->owner = owner;
    Subscript *head = (Subscript *)owner->field_14;
    owner->field_14 = (int)sub;
    if (head)
        sub->next = head;
    return sub;
}

// @ 0x101a11a0 forced 0,2,1; frame align pad
Coefficient *DataDependence::DD_CreateNPushCoeff(Subscript *sub, Tuple *)
{
    Coefficient *coeff = (Coefficient *)getmem(DependencePool, sizeof(Coefficient));
    coeff->field_14 = 0;
    coeff->iv = 0;
    coeff->field_c = 0;
    coeff->field_8 = 0;
    coeff->field_10 = 0;
    Coefficient *head = sub->coefficients;
    sub->coefficients = coeff;
    if (head)
        coeff->next = head;
    return coeff;
}

// Zero index variables: neither subscript involves an induction variable.
// @ 0x100ecf00 forced 0,3,1,2,4,6,9,7,8,5,10,11
bool DataDependence::DD_IsZIV(Subscript *a, Subscript *b)
{
    for (Coefficient *c = a->coefficients; c; c = c->next)
        if (c->iv)
            return false;
    for (Coefficient *c = b->coefficients; c; c = c->next)
        if (c->iv)
            return false;
    return true;
}
