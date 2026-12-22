// build: /Ob1
#include "type_builder.h"

struct tagSYMBOL {
    tagSYMBOL *next;
    char *name;
    tagMOD *module;
    char field_c[0x20];
    unsigned typeIndex;
    union { unsigned functionTypeIndex; tagRICHTYPE *type; };
    unsigned char kind;
    char field_35[0x23];
    struct tagCALLGRAPHNODE *node;
};
struct tagSYMTAB { tagSYMBOL *buckets[0x400]; };
struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
extern tagL2SYMTAB L2Symtab;
enum tagMEMPOOL { SymbolPool = 39 };
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
char *pstrdup(const char *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

namespace TypeSystem {
extern AccessControlled<int, ValidateNoWorkerWrite> SymbolRichTypesPopulated;
tagRICHTYPE *GetType(tagMOD *, unsigned);

// @ 0x101189a0 exact
void Builder::StoreVirtualFuncSymbol(tagSYMBOL *symbol, tagMOD *mod)
{
    if (field_0) {
        tagSYMBOL *copy = dupsym(symbol, SymbolPool);
        copy->name = pstrdup(symbol->name, SymbolPool);
        SSSetKey(copy, newkey());
        MemoizeSymbolInHashTables(copy);
        AddSSRMapForVirtualFunctionSymbol(symbol, copy, mod);
        copy->node = 0;
    }
}

static __forceinline unsigned TypeIndex(tagSYMBOL *symbol, unsigned char kind)
{
    unsigned index = symbol->typeIndex;
    switch (kind) {
    case 4:
    case 14:
    case 16:
        index = symbol->functionTypeIndex;
    }
    return index;
}

// @ 0x101350a0 open 89% frame: with AddEllipsisParameter dead=0 (it never reads this) and layout 0,1,2,11,3,6,7,9,10,12,13,14,4,5,8 every instruction matches but the ebp frame and its unused word (push ebp / mov ebp, esp / push ecx / leave). Not frame align pad: that saves esi at the entry, the original after the early exit. Unused, dead and address-taken locals leave no slot here
void Builder::TypeSymbolsInPrivateTable()
{
    if (!symbols)
        return;
    for (int i = 0; i < 0x400; ++i) {
        for (tagSYMBOL *s = symbols->buckets[i]; s; s = s->next) {
            s->type = GetType(s->module, TypeIndex(s, s->kind));
            if (s->kind == 4 || s->kind == 14)
                AddEllipsisParameter(s, s->type);
        }
    }
}

// @ 0x10135110 forced 0,1,11,2,3,4,5,7,8,10,12,13,6,9; conv ?AddEllipsisParameter@Builder@TypeSystem@@QAEXPAUtagSYMBOL@@PAUtagRICHTYPE@@@Z dead=0
void Builder::TypeAllGlobalSymbols()
{
    for (int i = 0; i < 0x4000; ++i) {
        for (tagSYMBOL *s = L2Symtab.buckets[i]; s; s = s->next) {
            if (!s->module)
                continue;
            unsigned char kind = s->kind;
            s->type = GetType(s->module, TypeIndex(s, kind));
            if (kind == 4 || kind == 14)
                AddEllipsisParameter(s, s->type);
        }
    }
    TypeSymbolsInPrivateTable();
    SymbolRichTypesPopulated.value = 1;
}
}
