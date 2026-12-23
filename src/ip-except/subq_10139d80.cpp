// ip-except.obj: InterProceduralExceptionOptimization::PropagateThrownTypesVisitor::VisitTry.
struct tagSBV;
namespace InterProceduralExceptionOptimization {

class CppEHRegionNode {
public:
    char field_0[4];
    CppEHRegionNode *field_4;    // 0x04
    char field_8[8];
    CppEHRegionNode *field_10;   // 0x10 next in list
    char field_14[0x10];
    tagSBV *field_24;           // 0x24
    char field_28[0xc];
    unsigned char field_34;     // 0x34 flags
};

struct tagSYM_;

void __fastcall SbvFreeList(tagSBV *);
void __fastcall SbvCopy(tagSBV *, tagSBV *);
int __fastcall SbvCmp(tagSBV *, tagSBV *);
unsigned __fastcall SbvNextEx(tagSBV *, void *);
void __fastcall SbvClrBit(tagSBV *, unsigned);
void __fastcall VisitNodeHelper(CppEHRegionNode *);
void __fastcall SetHasUnknownInFlightThrownTypes(CppEHRegionNode *);
void __fastcall SetHasUnknownCumulativeThrownTypes(CppEHRegionNode *, int);
void __fastcall SetIsDead(CppEHRegionNode *);
tagSYM_ *__fastcall ModL2SymLook(unsigned);
int __fastcall ThrowInfoMatchesCatch(tagSYM_ *, void *, void *);
int __fastcall AddInFlightThrowInfoSymbol(CppEHRegionNode *, tagSYM_ *);

class PropagateThrownTypesVisitor {
public:
    char field_0[8];
    tagSBV *field_8;      // 0x08
    unsigned char field_c; // 0x0c
    virtual void VisitTry(CppEHRegionNode *);
};

// @ 0x10139d80 open 55% partial: only the visitor skeleton is reconstructed (SbvFreeList/SbvCmp/SbvCopy of the field_8 list, VisitNodeHelper, the child loop with flags 0x40/4, the SbvNextEx/ModL2SymLook/ThrowInfoMatchesCatch/SbvClrBit/AddInFlightThrowInfoSymbol tail); the frame (and esp,-8, 0x2c locals) and most block conditions are not
void PropagateThrownTypesVisitor::VisitTry(CppEHRegionNode *node)
{
    unsigned char changed = 0;
    char it[0x14];

    SbvFreeList(this->field_8);
    if (node->field_24 != 0) {
        if (SbvCmp(this->field_8, node->field_24))
            changed = 1;
        if (!changed) {
            unsigned char flag = (node->field_34 >> 2) & 1;
            if (((this->field_c & 1) ^ flag) & 1)
                this->field_c ^= 1;
        }
        SbvCopy(this->field_8, node->field_24);
        return;
    }
    unsigned char inFlight = (node->field_34 >> 2) & 1;
    VisitNodeHelper(node);
    for (CppEHRegionNode *child = node->field_4; child != 0; child = child->field_10) {
        if (child->field_34 & 0x40) {
            if (child->field_24 != 0)
                continue;
            if (node->field_34 & 4) {
                if (!inFlight)
                    this->field_c |= 4;
                SetHasUnknownInFlightThrownTypes(child);
                SetHasUnknownCumulativeThrownTypes(node, 0);
            }
        }
        if (child->field_24 != 0)
            continue;
        unsigned char flag = (node->field_34 >> 2) & 1;
        if (flag != inFlight)
            continue;
        if (changed)
            SetIsDead(child);
    }
    if (node->field_34 & 4) {
        if (!inFlight)
            this->field_c |= 4;
        SetIsDead(node->field_4);
        SetHasUnknownInFlightThrownTypes(node);
    }
    if (node->field_24 != 0) {
        for (unsigned k = SbvNextEx(node->field_24, it); k != (unsigned)-1; k = SbvNextEx(node->field_24, it)) {
            tagSYM_ *s = ModL2SymLook(k);
            if (!ThrowInfoMatchesCatch(s, node->field_4->field_8, (void *)node->field_4->field_4))
                continue;
            SbvClrBit(node->field_24, k);
            if (AddInFlightThrowInfoSymbol(node->field_4, s))
                this->field_c |= 4;
        }
    }
    SbvFreeList(node->field_24);
}
} // namespace InterProceduralExceptionOptimization



