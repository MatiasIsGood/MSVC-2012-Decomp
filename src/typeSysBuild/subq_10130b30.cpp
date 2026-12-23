// @ 0x10130b30 open 66%
// typeSysBuild.obj: dispatches a CodeView type record to its dependency walker by leaf kind.

#pragma pack(push, 1)
struct lfEasy {
    unsigned short leaf;            // 0x00
    unsigned short field_2;         // 0x02
    unsigned short field_4;         // 0x04
    unsigned short field_6;         // 0x06
};
#pragma pack(pop)

struct lfPointer;
struct lfProc;
struct lfMFunc;
struct lfArgList;
struct lfVBClass;
struct lfArray;
struct lfClass;
struct lfEnum;

namespace TypeSystem {

enum TIDependencyFlags { TI_0 = 0, TI_1 = 1, TI_2 = 2, TI_4 = 4 };

class TIMappingVisitor {
public:
    void VisitTI(unsigned long &field, TIDependencyFlags flags);
};

template<typename T, typename V> void WalkDependenciesOfTypeRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfEnumRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfArrayRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfVirtualBaseClassLeaf(T *, V &);
template<typename T, typename V> void WalkDependenciesOfProcedureRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfClassRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfMemberFunctionRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfFunctionArgumentList(T *, V &);
template<typename T, typename V> void WalkDependenciesOfPointerRecord(T *, V &);

template<typename T, typename V>
void WalkDependenciesOfTypeRecord(T *p, V &v)
{
    switch (p->leaf) {
    case 0x1001:
    case 0x1205:
        v.VisitTI((unsigned long &)p->field_2, TI_0);
        break;
    case 0x1400:
        v.VisitTI((unsigned long &)p->field_4, TI_2);
        break;
    case 0x1401:
    case 0x1402:
        WalkDependenciesOfVirtualBaseClassLeaf((lfVBClass *)p, v);
        break;
    case 0x1002:
        WalkDependenciesOfPointerRecord((lfPointer *)p, v);
        break;
    case 0x1008:
        WalkDependenciesOfProcedureRecord((lfProc *)p, v);
        break;
    case 0x1009:
        WalkDependenciesOfMemberFunctionRecord((lfMFunc *)p, v);
        break;
    case 0x1201:
        WalkDependenciesOfFunctionArgumentList((lfArgList *)p, v);
        break;
    case 0x1503:
        WalkDependenciesOfArrayRecord((lfArray *)p, v);
        break;
    case 0x1504:
    case 0x1505:
        WalkDependenciesOfClassRecord((lfClass *)p, v);
        break;
    case 0x1506:
        v.VisitTI((unsigned long &)p->field_6, TI_4);
        break;
    case 0x1507:
        WalkDependenciesOfEnumRecord((lfEnum *)p, v);
        break;
    case 0x150d:
    case 0x150e:
        v.VisitTI((unsigned long &)p->field_4, TI_0);
        break;
    case 0x150f:
    case 0x1510:
        v.VisitTI((unsigned long &)p->field_4, TI_1);
        break;
    case 0x1511:
        *(unsigned long *)&p->field_4 = 0;
        break;
    }
}

template void WalkDependenciesOfTypeRecord(lfEasy *, TIMappingVisitor &);

}


