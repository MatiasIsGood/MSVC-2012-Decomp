// @ 0x10136ca0 open 67%
// The restrictness node of a symbol, made on first use (ip-restrict.obj).
#include "nodes.h"

template<int Pool, class T> class UTCPoolAllocator;
template<int Pool, class T> T *Allocate();
template<int Pool, class T, class A> T *Allocate(A &&);
namespace std {
template<class T> struct less;
template<class K, class V> struct pair;
template<class K, class V, class C, class A, bool Multi> class _Tmap_traits;
template<class Traits> class _Tree {
public:
    unsigned count(const unsigned long &) const;
};
template<class K, class V, class C, class A> class map : public _Tree<_Tmap_traits<K, V, C, A, false> > {
public:
    V &operator[](const K &);
};
}

namespace InterProceduralRestrictAnalysis {
typedef std::map<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> > > SymbolMap;
struct Pending {
    char field_0[0x14];
    void *edges;
    void *effects;
    SymbolMap *symbols;
};
}

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    InterProceduralRestrictAnalysis::Pending *pending;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };
extern __declspec(thread) tagFUNC *tls_dccc;

namespace InterProceduralRestrictAnalysis {

RestrictnessNode *__fastcall GetSymbolRestrictnessNode(tagSYMBOL *symbol)
{
    SymbolMap *symbols = tls_dccc->symbol->entry->pending->symbols;
    if (!symbols) {
        symbols = Allocate<45, SymbolMap>();
        tls_dccc->symbol->entry->pending->symbols = symbols;
    }
    if (symbols->count(symbol->id))
        return (*symbols)[symbol->id];
    SymbolRestrictnessNode *node = Allocate<45, SymbolRestrictnessNode>(symbol);
    (*symbols)[symbol->id] = node;
    return node;
}

}
