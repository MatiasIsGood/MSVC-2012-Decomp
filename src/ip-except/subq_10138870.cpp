// build: /Ob1 /EHs-c-
// @ 0x10138870 open 67% other: the block graph (five SetHasUnknownCumulativeThrownTypes sites, three SbvOr merges, the callee bit-vector walk and the field_20/0x20 branches) is decoded only approximately; the shared tails between blocks are not reproduced
// ip-except.obj: PropagateThrownTypesVisitor::VisitNodeHelper. Merge a region's
// child and callee cumulative thrown types into the visitor's bit vector and
// update the region's own cumulative set; true when something changed.

enum tagMEMPOOL { DeadCatchPool = 5, ThrownTypePool = 44 };
struct tagBV {
    int field_0;
    char pool;
};
void SbvOr(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
unsigned SbvNextEx(tagBV *, void *);

namespace InterProceduralExceptionOptimization {

struct ExceptionSummary {
    char field_0[0x10];
    class CppEHRegionNode *root;    // 0x10
};
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    ExceptionSummary *summary;      // 0x96
};
struct CallGraph {
    char field_0[4];
    tagCALLGRAPHNODE **nodes;      // 0x04
};
extern CallGraph *CallGraphInstance;

class CppEHRegionNode {
public:
    CppEHRegionNode *next;          // 0x00
    CppEHRegionNode *firstCatch;    // 0x04
    int field_8;                    // 0x08
    CppEHRegionNode *tryRegion;     // 0x0c
    CppEHRegionNode *nextCatch;     // 0x10
    CppEHRegionNode *firstChild;    // 0x14
    CppEHRegionNode *parent;        // 0x18
    union {
        tagBV *callees;            // 0x1c
        void *catchInfo;
    };
    unsigned field_20;             // 0x20
    tagBV *cumulativeThrownTypes;  // 0x24
    tagBV *inFlightThrowInfoSymbols; // 0x28
    unsigned short regionNumber;   // 0x2c
    unsigned short field_2e;        // 0x2e
    union {
        unsigned regionFlags;      // 0x30
        struct {
            unsigned pool : 8;
            unsigned kind : 4;
        };
    };
    unsigned char field_34 : 2;
    unsigned char unknownCumulative : 1;
    unsigned char unknownInFlight : 1;
    unsigned char field_34_4 : 1;
    unsigned char : 1;
    unsigned char field_34_6 : 1;
    unsigned char dead : 1;

    tagBV *GetInFlightThrowInfoSymbols();
    bool GetHasUnknownInFlightThrownTypes();
    bool SetHasUnknownCumulativeThrownTypes(bool value);
    bool GetChildCumulativeThrownTypes(tagBV *types);
    bool UpdateCumulativeThrownTypes(tagBV *types);
};

class PropagateThrownTypesVisitor {
    tagBV *types;                  // 0x04
    tagBV *inFlight;               // 0x08
    unsigned char changed : 1;
    unsigned char field_c_1 : 1;
    unsigned char requeue : 1;
public:
    bool VisitNodeHelper(CppEHRegionNode *node);
};

bool PropagateThrownTypesVisitor::VisitNodeHelper(CppEHRegionNode *node)
{
    bool changed = false;

    if (node->unknownCumulative) {
        if (node->SetHasUnknownCumulativeThrownTypes(true))
            changed = true;
        return changed;
    }
    if (node->dead) {
        if (node->SetHasUnknownCumulativeThrownTypes(true))
            changed = true;
        return changed;
    }
    SbvFreeList(types);
    if (node->GetChildCumulativeThrownTypes(types)) {
        if (node->SetHasUnknownCumulativeThrownTypes(true))
            changed = true;
        return changed;
    }
    if (node->field_20) {
        if (node->UpdateCumulativeThrownTypes((tagBV *)node->field_20))
            changed = true;
    } else if (node->field_34 & 1) {
        SbvOr(types, (tagBV *)node->field_20);
    } else if (node->regionFlags & 0x2000) {
        if (node->GetHasUnknownInFlightThrownTypes()) {
            if (node->SetHasUnknownCumulativeThrownTypes(true))
                changed = true;
        } else {
            tagBV *inFlight = node->GetInFlightThrowInfoSymbols();
            if (inFlight)
                SbvOr(types, inFlight);
        }
    } else if (node->callees) {
        char iter[0xc];
        unsigned k;
        while ((k = SbvNextEx(node->callees, iter)) != (unsigned)-1) {
            CppEHRegionNode *region = CallGraphInstance->nodes[k]->summary->root;
            if (region->field_34_4) {
                if (node->SetHasUnknownCumulativeThrownTypes(true))
                    changed = true;
                break;
            }
            if (region->cumulativeThrownTypes)
                SbvOr(types, region->cumulativeThrownTypes);
        }
    }
    if (types->field_0) {
        if (node->UpdateCumulativeThrownTypes(types))
            changed = true;
    }
    return changed;
}

} // namespace
