// @ 0x10136ca0 open 51%
// ip-restrict.obj: InterProceduralRestrictAnalysis::GetSymbolRestrictnessNode - the
// restrictness node of a symbol, made and entered into the symbol's map on first use.
#include "pool.h"
#include <map>
#include <utility>

struct tagSYMBOL {
    char field_0[0x24];
    unsigned long field_24;
    unsigned long field_28;     // the symbol's unique id, the map key
};

struct tagFUNC;
extern __declspec(thread) tagFUNC *tls_dccc;

namespace InterProceduralRestrictAnalysis {

class RestrictnessNode {
public:
    char field_0[0x24];
    unsigned field_24;
};

class SymbolRestrictnessNode : public RestrictnessNode {
};

typedef std::map<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> > > RestrictnessMap;

struct SymbolTable {
    char field_0[0x1c];
    RestrictnessMap restrictness;   // 0x1c
};

template <int Pool, class T> T *Allocate(tagSYMBOL *&symbol);   // 0x10137170, ip-restrict.obj

RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol)
{
    SymbolTable *table = *(SymbolTable **)((char *)*(void **)tls_dccc + 0x58);
    SymbolTable *holder = *(SymbolTable **)((char *)table + 0x96);
    unsigned long key = symbol->field_28;
    if (holder->restrictness.count(key) != 0)
        return holder->restrictness[key];
    SymbolRestrictnessNode *node = Allocate<45, SymbolRestrictnessNode>(symbol);
    holder->restrictness[symbol->field_28] = node;
    return node;
}

} // namespace InterProceduralRestrictAnalysis

