// @ 0x10131f10 open 25% partial: the outer dispatch on the record's 16-bit tag and the tail calls
// are read off the listing; the tag -> handler mapping of the byte table and jump table is
// not fully reconstructed (the function is 2012-only, no reference source).
struct lfEasy {
    unsigned short tag;     // +0
    unsigned short field_2; // +2
    unsigned long field_4;  // +4
};
struct lfVBClass;

namespace TypeSystem {

class TIDependencyVisitor;
struct lfArray;
struct lfClass;
struct lfEnum;
struct lfMFunc;
struct lfProc;
struct lfPointer;
struct lfArgList;

template<class _Record> void WalkDependenciesOfVirtualBaseClassLeaf(const _Record *, TIDependencyVisitor &);
template<class _Record> void WalkDependenciesOfArrayRecord(const _Record *, TIDependencyVisitor &);
template<class _Record> void WalkDependenciesOfClassRecord(const _Record *, TIDependencyVisitor &);
template<class _Record> void WalkDependenciesOfEnumRecord(const _Record *, TIDependencyVisitor &);
template<class _Record> void WalkDependenciesOfMemberFunctionRecord(const _Record *, TIDependencyVisitor &);
template<class _Record> void WalkDependenciesOfProcedureRecord(const _Record *, TIDependencyVisitor &);
template<class _Record> void WalkDependenciesOfPointerRecord(const _Record *, TIDependencyVisitor &);
template<class _Record> void WalkDependenciesOfFunctionArgumentList(const _Record *, TIDependencyVisitor &);
void AddToWorkList(unsigned);

template<class _Record, class _Visitor>
void WalkDependenciesOfTypeRecord(const _Record *record, _Visitor &visitor)
{
    switch (record->tag) {
    case 0x1001:
        WalkDependenciesOfPointerRecord(record, visitor);
        break;
    case 0x1002:
        WalkDependenciesOfProcedureRecord(record, visitor);
        break;
    case 0x1008:
        WalkDependenciesOfMemberFunctionRecord(record, visitor);
        break;
    case 0x1205:
        AddToWorkList(record->field_2);
        break;
    case 0x1400:
        AddToWorkList(record->field_4);
        break;
    case 0x1402:
        WalkDependenciesOfVirtualBaseClassLeaf(record, visitor);
        break;
    case 0x1503:
        WalkDependenciesOfArrayRecord(record, visitor);
        break;
    default:
        WalkDependenciesOfFunctionArgumentList(record, visitor);
        break;
    }
}

template void WalkDependenciesOfTypeRecord<lfEasy const, TIDependencyVisitor>(lfEasy const *, TIDependencyVisitor &);

} // namespace TypeSystem

