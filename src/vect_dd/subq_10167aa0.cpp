// Runtime subscript checks for the vectoriser: gathers the references of the
// loop's checked subscripts into a bit vector and two maps, and reports what it
// cannot check.
#include <map>
#include <utility>
#include "pool.h"

struct tagBV;
class Tuple;
struct Subscript;
struct Coefficient;
struct tagDDSortedReferences;
struct tagDDReference;
struct DdNode;
struct DdSub;
struct DdNodeInner;
struct SubscriptInner;
class VectorizerDiagnosticManager;
enum LUR_ANALYSIS_RESULT { };

struct ThreadState {
    char field_0[0xf5b0];
    VectorizerDiagnosticManager *diagManager;
};
extern __declspec(thread) ThreadState tls_0;

struct LoopInfo {
    char field_0[0x70];
    LoopInfo *field_70;
    char field_74[0x30];
    struct DdEntry *field_a4;
};
class Tuple {
public:
    char field_0[0x3c];
    LoopInfo *loop;                 // +0x3c
};
struct tagBV {
    char field_0[4];
    unsigned char field_4;
};
struct Coefficient {
    Coefficient *next;
    Tuple *iv;
    union { int field_8; Tuple *addend; };
    int field_c;
    union { int field_10; Tuple *factor; };
    int field_14, field_18;
};
struct SubscriptInner {
    SubscriptInner *field_0;
    char field_4[0x2c];
    unsigned char field_30;
};
struct DdNodeInner {
    char field_0[0x14];
    SubscriptInner *field_14;
};
struct DdSub {
    char field_0[0x20];
    int field_20;
};
struct DdNode {
    DdNode *next;                   // +0
    char field_4[4];
    DdNodeInner *field_8;           // +8
    unsigned char kind;             // +0xc
    char field_d[0xb];
    int field_18;                   // +0x18
    char field_1c[8];
    DdSub *sub;                     // +0x24
};
struct tagDDSortedReferences {
    char field_0[4];
    DdNode *node;                   // +4
    tagBV *reads;                   // +8
    tagBV *writes;                  // +0xc
};
struct DdEntry {
    tagDDSortedReferences refs;     // +0
    char field_10[8];
    unsigned char field_18;         // +0x18
    char field_19[3];
    char field_1c[4];
};

typedef std::pair<tagDDSortedReferences *, Coefficient *> DDRefCoeffPair;
typedef std::map<tagDDSortedReferences *, Coefficient *, std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, DDRefCoeffPair> > DDRefCoeffMap;
typedef std::pair<tagDDSortedReferences *, std::pair<int, int> > DDRefRangePair;
typedef std::map<tagDDSortedReferences *, std::pair<int, int>, std::less<tagDDSortedReferences *>,
                 UTCPoolAllocator<33, DDRefRangePair> > DDRefRangeMap;
struct DDRuntimeChecks {
    void *field_0;
    DDRefRangeMap *field_4;
    DDRefCoeffMap *field_8;
};

class VectorizerDiagnosticManager {
public:
    void QueueVectorizationDiagnostic(Tuple *, LUR_ANALYSIS_RESULT);
};
class DataDependence {
public:
    static bool __fastcall DD_RuntimeChecks(Tuple *, DDRuntimeChecks *);
    static bool __fastcall DD_RuntimeChecksParseSubscript(Tuple *, Subscript *, int *, Tuple **, char *);
};
enum tagMEMPOOL { };

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned SbvCount(tagBV *);
bool DD_SomeReferenceAppearsInLoop(Tuple *, tagDDSortedReferences &);
bool DD_ReferenceInLoop(Tuple *, tagDDReference *);
bool VECT_ScalarIsInvariantUserVar(Tuple *, Tuple *);

// @ 0x10167aa0 open 68% layout: profile block order, iterator compares inlined here and called there; frame 0x48 vs 0x5c
bool __fastcall DataDependence::DD_RuntimeChecks(Tuple *t, DDRuntimeChecks *checks)
{
    LoopInfo *loop = t->loop;
    if (loop->field_70)
        loop = loop->field_70;
    DdEntry *refs = loop->field_a4;
    if (!refs)
        return true;
    bool flag1 = false;
    bool flag2 = false;
    tagBV *bv = BvAllocPbv((tagMEMPOOL)8);
    bv->field_4 = 8;
    int i = 2;
    DdEntry *entry = refs + i;
    if (!entry->refs.node)
        return true;
    for (;;) {
        if (DD_SomeReferenceAppearsInLoop(t, entry->refs)) {
            if (entry->field_18 != 0) {
                flag1 = true;
            } else if (entry->refs.node->kind == 2) {
                flag2 = true;
                SbvSetBit(bv, entry->refs.node->sub->field_20);
            }
        }
        i++;
        entry = (DdEntry *)((char *)refs + i * 0x20);
        if (!entry->refs.node)
            break;
    }
    if (!flag1 || !flag2 || SbvCount(bv) <= 1)
        return true;
    int j = 2;
    entry = refs + j;
    do {
        if (!DD_SomeReferenceAppearsInLoop(t, entry->refs))
            break;
        for (DdNode *node = entry->refs.node; node; node = node->next) {
            if (!DD_ReferenceInLoop(t, (tagDDReference *)node))
                continue;
            if (node->field_18 > 1) {
                tls_0.diagManager->QueueVectorizationDiagnostic(t, (LUR_ANALYSIS_RESULT)0x65);
                break;
            }
            SubscriptInner *sub = node->field_8->field_14;
            if (sub->field_30 != 0) {
                tls_0.diagManager->QueueVectorizationDiagnostic(t, (LUR_ANALYSIS_RESULT)0x5f);
                continue;
            }
            int a = 0;
            Tuple *b = 0;
            char c = 0;
            if (!DD_RuntimeChecksParseSubscript(t, (Subscript *)sub->field_0, &a, &b, &c)) {
                tls_0.diagManager->QueueVectorizationDiagnostic(t, (LUR_ANALYSIS_RESULT)0x5d);
                continue;
            }
            DDRefCoeffMap::iterator it = checks->field_8->find(&entry->refs);
            if (it == checks->field_8->end()) {
                Coefficient *coeff = (Coefficient *)b;
                if (!coeff) {
                    coeff = (Coefficient *)getmem(0x21, 0x1c);
                    coeff->field_c = (int)b;
                    ((unsigned char *)coeff)[0x19] = (unsigned char)c;
                } else {
                    coeff->field_14 = a;
                }
                checks->field_8->insert(std::make_pair(&entry->refs, coeff));
            } else {
                Coefficient *old = it->second;
                SubscriptInner *s1 = (SubscriptInner *)old->field_c;
                Tuple *s2 = b;
                if (s1 && s2) {
                    int i1 = *(int *)(*(char **)((char *)s1 + 0x24) + 0x20);
                    int i2 = *(int *)(*(char **)((char *)s2 + 0x24) + 0x20);
                    if (i1 != i2)
                        tls_0.diagManager->QueueVectorizationDiagnostic(t, (LUR_ANALYSIS_RESULT)0x64);
                    else if (((unsigned char *)old)[0x19] != (unsigned char)c)
                        tls_0.diagManager->QueueVectorizationDiagnostic(t, (LUR_ANALYSIS_RESULT)0x63);
                }
            }
            DDRefRangeMap::iterator it2 = checks->field_4->find(&entry->refs);
            if (it2 == checks->field_4->end())
                checks->field_4->insert(std::make_pair(&entry->refs, std::make_pair(a, -a)));
        }
        j++;
        entry = (DdEntry *)((char *)refs + j * 0x20);
    } while (entry->refs.node);
    return true;
}
