// Dispatches a CodeView type record to its dependency walker by leaf kind.

#pragma pack(push, 1)
struct lfEasy {
    unsigned short leaf;
    unsigned char rest[12];
};
struct lfModifier { unsigned short leaf; unsigned long type; };
struct lfVBClass { unsigned short leaf, attributes; unsigned long baseType; };
struct lfFieldAt6 { unsigned short leaf; unsigned long field_2; unsigned long field_6; };
#pragma pack(pop)

namespace TypeSystem {

class TransitiveClosure;
class TIDependencyVisitor { public: void *field_0; TransitiveClosure *field_4; };

template<typename T, typename V> void WalkDependenciesOfTypeRecord(T *, V &);

class TransitiveClosure {
    void AddToWorkList(unsigned);
    template<typename T, typename V> friend void WalkDependenciesOfTypeRecord(T *, V &);
};

template<typename T, typename V> void WalkDependenciesOfEnumRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfArrayRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfVirtualBaseClassLeaf(T *, V &);
template<typename T, typename V> void WalkDependenciesOfProcedureRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfClassRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfMemberFunctionRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfFunctionArgumentList(T *, V &);
template<typename T, typename V> void WalkDependenciesOfPointerRecord(T *, V &);

struct lfPointer; struct lfProc; struct lfMFunc; struct lfArgList;
struct lfArray; struct lfClass; struct lfEnum;

// @ 0x10131f10 open 72% other: the original lowers the sparse switch to a two-level jump table (byte map + table) with a profile-ordered compare chain for the low leaves; ours is a plain compare chain, so the dispatch and case order differ. The arm bodies (AddToWorkList tail, template tail calls) match.
template<typename T, typename V>
void WalkDependenciesOfTypeRecord(T *p, V &v)
{
    switch (p->leaf) {
    case 0x1001:
        v.field_4->AddToWorkList(((lfModifier *)p)->type);
        break;
    case 0x1002:
        WalkDependenciesOfPointerRecord((const lfPointer *)p, v);
        break;
    case 0x1008:
        WalkDependenciesOfProcedureRecord((const lfProc *)p, v);
        break;
    case 0x1009:
        WalkDependenciesOfMemberFunctionRecord((const lfMFunc *)p, v);
        break;
    case 0x1201:
        WalkDependenciesOfFunctionArgumentList((const lfArgList *)p, v);
        break;
    case 0x1205:
        v.field_4->AddToWorkList(((lfModifier *)p)->type);
        break;
    case 0x1400:
        v.field_4->AddToWorkList(((lfVBClass *)p)->baseType);
        break;
    case 0x1401:
        WalkDependenciesOfVirtualBaseClassLeaf((const lfVBClass *)p, v);
        break;
    case 0x1402:
        v.field_4->AddToWorkList(((lfFieldAt6 *)p)->field_6);
        break;
    case 0x1503:
        WalkDependenciesOfArrayRecord((const lfArray *)p, v);
        break;
    case 0x1504:
    case 0x1505:
    case 0x1506:
        WalkDependenciesOfClassRecord((const lfClass *)p, v);
        break;
    case 0x1507:
        WalkDependenciesOfEnumRecord((lfEnum *)p, v);
        break;
    }
}
template void WalkDependenciesOfTypeRecord(const lfEasy *, TIDependencyVisitor &);

}
