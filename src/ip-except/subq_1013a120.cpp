// @ 0x1013a120 open 74% other: body reconstructed from the listing only; the 0x57d/0x57e/0x57f cases and the try/catch node wiring are approximations, block order follows the profile
// InterProceduralExceptionOptimization::BuildCppRegionTree from ip-except.obj: walks a
// function's tuple list and builds the C++ EH region tree, calling a factory for nodes.
// Reconstructed from the listing; helper names are the ones the original calls.
#include "tuple.h"

struct tagFUNC;

// The function's tuple list: tagFUNC+8 points at a record whose +0x1c is the list.
struct TupleListHolder { char field_0[0x1c]; Tuple *first; };
struct tagFUNC { char field_0[8]; TupleListHolder *field_8; };

namespace InterProceduralExceptionOptimization {

class CppEHRegionNode {
public:
    enum Kind { KIND_0 = 0, KIND_1 = 1, KIND_2 = 2, KIND_3 = 3 };
    CppEHRegionNode *next, *firstCatch;     // 0x00, 0x04
    char field_8[8];                        // 0x08
    CppEHRegionNode *nextCatch;             // 0x0c
    char field_14[0x20];                    // 0x10
    unsigned char flags;                    // 0x34
};

typedef CppEHRegionNode *(__fastcall *RegionFactory)(CppEHRegionNode::Kind, CppEHRegionNode *, unsigned);

bool __fastcall IsTry(CppEHRegionNode *node);
void __fastcall SetTryRegion(CppEHRegionNode *node, CppEHRegionNode *region);
bool __fastcall TypeDescriptorIsEllipsis(void *typeDescriptor);
void __fastcall ProcessCallInstruction(Tuple *t, CppEHRegionNode *node);

CppEHRegionNode *__fastcall BuildCppRegionTree(tagFUNC *, RegionFactory, bool);

CppEHRegionNode *__fastcall BuildCppRegionTree(
    tagFUNC *func, RegionFactory makeRegion, bool flag)
{
    CppEHRegionNode *root = makeRegion(CppEHRegionNode::KIND_1, 0, 0);
    Tuple *t = func->field_8->first;
    unsigned count = 2;
    CppEHRegionNode *node = root;

    while (t) {
        int op = t->opcode - 0x57d;
        if (op == 0) {
            node = makeRegion(CppEHRegionNode::KIND_2, node, count++);
            if (flag)
                *(Tuple **)((char *)node + 0x1c) = t;
        } else if (op == 1) {
            if (!flag)
                node = *(CppEHRegionNode **)((char *)node + 0x18);
        } else if (op == 2) {
            *(Tuple **)((char *)node + 0x20) = t;
        } else if (t->kind == 0x12) {
            if (IsTry(node)) {
                if (!flag) {
                    CppEHRegionNode *r = makeRegion(CppEHRegionNode::KIND_3,
                        *(CppEHRegionNode **)((char *)node + 0x18), count++);
                    SetTryRegion(node, r);
                    r->next = *(CppEHRegionNode **)((char *)node + 0xc);
                    r->firstCatch = *(CppEHRegionNode **)((char *)node + 8);
                    if (TypeDescriptorIsEllipsis((void *)r->firstCatch))
                        r->flags |= 0x40;
                }
            }
        } else if (!flag && (t->flags & 1) != 0 && t->kind == 0xe) {
            ProcessCallInstruction(t, node);
        }
        t = t->next;
    }
    return root;
}

} // namespace InterProceduralExceptionOptimization
