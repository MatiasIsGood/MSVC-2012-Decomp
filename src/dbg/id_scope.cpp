// build: ltcg /Ob1 /EHs-c-
struct tagMOD;
struct tagSYMBOL;
template<int Pool, class T> class UTCPoolAllocator {};
namespace std {
template<class T> class allocator;
template<class T, class A> class vector;
template<class K, class V> struct pair;
template<class T, class A> struct _Tree_base_types;
template<class T, class P> struct _Tree_node;
template<bool, class Types> class _Tree_alloc;
template<class T, class A> class _Tree_alloc<false, _Tree_base_types<T, A> > {
    _Tree_node<T, void *> *head;
    unsigned size;
public:
    _Tree_alloc(const A &);
    _Tree_node<T, void *> *_Buyheadnode();
};
template<class T, class A>
_Tree_alloc<false, _Tree_base_types<T, A> >::_Tree_alloc(const A &)
    : head(0), size(0)
{
    head = _Buyheadnode();
}
}
template<class K, class V> struct ScopeMap {
    typedef UTCPoolAllocator<4, std::pair<K, V> > Pool;
    typedef std::_Tree_alloc<false, std::_Tree_base_types<std::pair<const K, V>, Pool> > Tree;
};
typedef unsigned long Id;
typedef std::pair<tagMOD *, Id> ModuleId;
typedef std::pair<Id, Id> FileLine;
typedef std::vector<Id, std::allocator<Id> > FileIds;
typedef UTCPoolAllocator<4, Id> IdPool;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ScopeIds {
    Id field_0, field_4, field_8;
    __forceinline ScopeIds() : field_0(0), field_4(0), field_8(0)
    {
        _ReadWriteBarrier(); // Finish the first three stores before setting up the next tree.
    }
};
class IdScopeManager {
    tagMOD *module;
    ScopeMap<ModuleId, Id>::Tree ids;
    std::_Tree_alloc<false, std::_Tree_base_types<Id, IdPool> > used;
    ScopeMap<tagMOD *, Id>::Tree modules;
    ScopeIds field_1c;
    unsigned field_28, field_2c, field_30;
    ScopeMap<tagSYMBOL *, FileLine>::Tree sourceLines;
    ScopeMap<tagSYMBOL *, FileIds>::Tree extraFiles;
    bool field_44;
    unsigned field_48;
public:
    IdScopeManager(tagMOD *);
};

// @ 0x100f8af0 forced frame align pad
IdScopeManager::IdScopeManager(tagMOD *mod)
    : module(mod), ids(ScopeMap<ModuleId, Id>::Pool()), used(IdPool()),
      modules(ScopeMap<tagMOD *, Id>::Pool()),
      field_28(0), field_2c(0), field_30(0),
      sourceLines(ScopeMap<tagSYMBOL *, FileLine>::Pool()),
      extraFiles(ScopeMap<tagSYMBOL *, FileIds>::Pool()), field_44(false), field_48(0)
{
}
