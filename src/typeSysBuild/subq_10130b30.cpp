// @ 0x10130b30 open 69%
// TypeSystem::WalkDependenciesOfTypeRecord<lfEasy, TIMappingVisitor> from typeSysBuild.obj:
// dispatch one type record to its walker. The 0x1504+ kinds go through the compiler's
// dispatch table (g_10130bbc, named by its address); the rest is the visible chain.

struct lfEasy {
    unsigned short leaf;  // 0x00
    char pad_2[2];
    unsigned long field_4; // 0x04
};

namespace TypeSystem {

enum TIDependencyFlags { FLAG_0 = 0, FLAG_1 = 1, FLAG_2 = 2, FLAG_4 = 4 };

class TIMappingVisitor {
public:
    void VisitTI(unsigned long &, TIDependencyFlags);
};

template<typename T, typename V> void WalkDependenciesOfEnumRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfArrayRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfVirtualBaseClassLeaf(T *, V &);
template<typename T, typename V> void WalkDependenciesOfProcedureRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfClassRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfMemberFunctionRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfFunctionArgumentList(T *, V &);
template<typename T, typename V> void WalkDependenciesOfBaseSymbol(T *, V &);
template<typename T, typename V> void WalkDependenciesOfPointerRecord(T *, V &);

struct lfVBClass;
struct lfPointer;
struct lfArray;
struct lfClass;
struct lfEnum;
struct lfProc;
struct lfArgList;
struct lfMFunc;

extern const void *g_10130bbc[];  // the kind dispatch table of the original

template<typename T, typename V>
void __fastcall WalkDependenciesOfTypeRecord(T *p, V &v)
{
    int kind = p->leaf;
    (void)v;

    if (kind >= 0x1504) {
        ((void (__fastcall *)(lfEasy *, TIMappingVisitor &))g_10130bbc[kind - 0x1504])(p, v);
        return;
    }
    if (kind == 0x1205) {
        p->field_4 = 0;
        return;
    }
    if (kind > 0x1402) {
        v.VisitTI(p->field_4, FLAG_1);
        return;
    }
    if (kind == 0x1402) {
        WalkDependenciesOfVirtualBaseClassLeaf((lfVBClass *)p, v);
        return;
    }
    if (kind <= 0x1201) {
        if (kind == 0x1201) {
            WalkDependenciesOfFunctionArgumentList((lfArgList *)p, v);
            return;
        }
        if (kind == 0x1001) {
            p->field_4 = 0;
            return;
        }
        if (kind == 0x1002) {
            v.VisitTI(p->field_4, FLAG_0);
            return;
        }
        if (kind == 0x1008)
            WalkDependenciesOfProcedureRecord((lfProc *)p, v);
        else
            WalkDependenciesOfMemberFunctionRecord((lfMFunc *)p, v);
        return;
    }
    if (kind == 0x1400) {
        v.VisitTI(p->field_4, FLAG_2);
        return;
    }
    if (kind == 0x1202) {
        WalkDependenciesOfPointerRecord((lfPointer *)p, v);
        return;
    }
    switch (kind) {
    case 0x1503:
        WalkDependenciesOfArrayRecord((lfArray *)p, v);
        return;
    case 0x1504:
        WalkDependenciesOfClassRecord((lfClass *)p, v);
        return;
    case 0x1507:
        WalkDependenciesOfEnumRecord((lfEnum *)p, v);
        return;
    }
    v.VisitTI(*(unsigned long *)((char *)p + 6), FLAG_4);
}

} // namespace TypeSystem


template void TypeSystem::WalkDependenciesOfTypeRecord(lfEasy *, TypeSystem::TIMappingVisitor &);
