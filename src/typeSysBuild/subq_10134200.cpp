// build: ltcg /GS /Zc:wchar_t-
// TypeSystem::Builder::CreateVftable: makes the vftable of a rich type, or reuses one.
#include "pool.h"
#include <utility>

struct tagMOD {
    tagMOD *next;
    void *symtab;
};
struct tagSYMBOL {
    char field_0[4];
    char *name;                                 // 4
};
tagSYMBOL *newsym(int kind, int pool);
char *pstrdup(const char *, int pool);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
extern tagMOD *g_103e739c;

struct ThreadState {
    char field_0[0x850];
    tagMOD *module;
    void *symtab;
};
extern __declspec(thread) ThreadState tls_0;

struct tagRICHTYPE;
namespace TypeSystem {

struct Vftable {
public:
    unsigned short field_0;                     // 0
    int field_2;                                // 2
    char field_6[0xa];                           // 6
    unsigned field_10;                          // 10
    void *field_14;                             // 14
};
class TRP {
public:
    virtual void field_0();
    virtual Vftable *GetVftable(unsigned n);
    char field_4[8];
    void *hash;                                 // c
};
class Builder {
public:
    void CreateVftable(tagRICHTYPE *type, Vftable *vft, unsigned n, TRP *trp);
    void MemoizeSymbolInHashTables(tagSYMBOL *);
};

} // namespace TypeSystem

tagSYMBOL *GetSymbol(const char *name);
TypeSystem::Vftable *VftableAtOffset(void *trp, unsigned off);
void UnifyVftableSlots(TypeSystem::Builder *self, TypeSystem::Vftable *vft, void *type, void *out);
void BuildVftableSlots(TypeSystem::Builder *self, TypeSystem::Vftable *vft, void *type);
void LinkVftableAndOwner(TypeSystem::Vftable *vft, unsigned key);
char *getmem(unsigned pool, unsigned size);

// @ 0x10134200 open 30% partial: only the module/symbol fallback tail is reconstructed;
// the vftable lookup, allocation and recursive creation are sketched from the call list
void TypeSystem::Builder::CreateVftable(tagRICHTYPE *type, Vftable *vft, unsigned n, TRP *trp)
{
    Vftable *found = trp->GetVftable(n);
    void *hash = *(void **)((char *)trp + 0xc);
    unsigned key = *(unsigned *)((char *)found + 2);
    void *it = 0, *it2 = 0;

    (void)hash; (void)key; (void)it; (void)it2;
    tagMOD *mod = tls_0.module;
    if (!mod) {
        mod = g_103e739c;
        if (mod)
            tls_0.symtab = mod->symtab;
        tls_0.module = mod;
    }
    tagSYMBOL *sym = newsym(1, 0x27);
    sym->name = pstrdup((const char *)((char *)type + 0x12), 0x27);
    SSSetKey(sym, newkey());
    MemoizeSymbolInHashTables(sym);
    tls_0.module = mod;
    (void)vft;
}


