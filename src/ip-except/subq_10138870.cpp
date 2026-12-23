// @ 0x10138870 open 90%
// InterProceduralExceptionOptimization::PropagateThrownTypesVisitor::VisitNodeHelper:
// propagates the cumulative thrown types of a region node's children and callees.
// build: ltcg /Ob1 /EHs-c-
struct tagBV { void *nodes; signed char width; };
struct tagSBVNEXTPOS { void *node; unsigned bits0; unsigned bits1; };
void SbvFreeList(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvOr(tagBV *, tagBV *);

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

namespace InterProceduralExceptionOptimization { class CppEHRegionNode; }
struct ExceptionSummary {
    char field_0[0x10];
    InterProceduralExceptionOptimization::CppEHRegionNode *root;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    ExceptionSummary *summary;
};
#pragma pack(pop)
class CallGraph {
public:
    int field_0;
    tagCALLGRAPHNODE **nodes;
};
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;

namespace InterProceduralExceptionOptimization {
class CppEHRegionNode {
public:
    CppEHRegionNode *next;              // 0x00
    CppEHRegionNode *firstCatch;        // 0x04
    int field_8;                        // 0x08
    CppEHRegionNode *tryRegion;         // 0x0c
    CppEHRegionNode *nextCatch;         // 0x10
    CppEHRegionNode *firstChild;        // 0x14
    CppEHRegionNode *parent;            // 0x18
    tagBV *callees;                     // 0x1c
    tagBV *field_20;                    // 0x20
    tagBV *cumulativeThrownTypes;       // 0x24
    tagBV *inFlightThrowInfoSymbols;    // 0x28
    unsigned short regionNumber;        // 0x2c
    unsigned short field_2e;            // 0x2e
    unsigned regionFlags;               // 0x30
    unsigned char bits34;               // 0x34
    bool GetChildCumulativeThrownTypes(tagBV *);
    bool UpdateCumulativeThrownTypes(tagBV *);
    bool SetHasUnknownCumulativeThrownTypes(bool);
    bool GetHasUnknownInFlightThrownTypes();
    tagBV *GetInFlightThrowInfoSymbols();
};

class PropagateThrownTypesVisitor {
    tagBV *types;                       // 0x04
    tagBV *inFlight;                    // 0x08
    unsigned char changed : 1;          // 0x0c
    unsigned char field_c_1 : 1;
    unsigned char requeue : 1;
public:
    virtual void VisitTry(CppEHRegionNode *);
    bool VisitNodeHelper(CppEHRegionNode *node);
};

bool PropagateThrownTypesVisitor::VisitNodeHelper(CppEHRegionNode *node)
{
    bool changed = false;
    if (node->bits34 & 2)
        changed = node->SetHasUnknownCumulativeThrownTypes(true) || changed;
    if (node->bits34 & 1)
        changed = node->SetHasUnknownCumulativeThrownTypes(true) || changed;
    SbvFreeList(types);
    if (node->GetChildCumulativeThrownTypes(types))
        changed = node->SetHasUnknownCumulativeThrownTypes(true) || changed;
    if (node->field_20)
        SbvOr(types, node->field_20);
    if (node->bits34 & 0x20)
        changed = node->SetHasUnknownCumulativeThrownTypes(true) || changed;
    if (node->callees) {
        tagSBVNEXTPOS pos;
        unsigned long i = SbvNextEx(node->callees, &pos);
        while (i != ~0UL) {
            tagCALLGRAPHNODE *callee = CallGraphInstance.value->nodes[i];
            CppEHRegionNode *root = callee->summary->root;
            if (root->bits34 & 4)
                changed = node->SetHasUnknownCumulativeThrownTypes(true) || changed;
            if (root->cumulativeThrownTypes)
                SbvOr(types, root->cumulativeThrownTypes);
            i = SbvNextEx(0, &pos);
        }
    }
    if (node->GetHasUnknownInFlightThrownTypes())
        changed = node->SetHasUnknownCumulativeThrownTypes(true) || changed;
    if (tagBV *inFlight = node->GetInFlightThrowInfoSymbols())
        SbvOr(types, inFlight);
    if (types->nodes)
        if (node->UpdateCumulativeThrownTypes(types))
            changed = true;
    return changed;
}
}
