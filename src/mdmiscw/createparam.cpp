// WvmMdCreateParam (mdmiscw.obj): uses copy-constructing TupleType for Tuple::MakeSym.
#include "tuple.h"

struct tagSYMTAB;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, MEMPOOL_4 = 4 };

tagSYMBOL *newnametab(tagSYMTAB *tab, unsigned a, long b, unsigned short c,
                      tagMEMPOOL pool, int d, unsigned long e, unsigned char f);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *sym, unsigned long key);
char *pstrdup(const char *str, tagMEMPOOL pool);
tagSYM *SymMakeUserVar(tagSYMBOL *sym);

extern TupleType g_103fa138;

// @ 0x101f7aa0 forced frame align pad
Tuple *WvmMdCreateParam(tagFUNC *func, const char *name, unsigned n)
{
    tagSYMTAB *tab = *(tagSYMTAB **)((char *)func + 0x18);
    tagSYMBOL *sym = newnametab(tab, 3, 0, 3, MEMPOOL_DEFAULT, 1, 0x100, 0);
    SSSetKey(sym, newkey());
    char *copy = pstrdup(name, MEMPOOL_4);
    *(char **)((char *)sym + 4) = copy;
    *(unsigned *)((char *)sym + 0x1c) = 8;
    tagSYM *var = SymMakeUserVar(sym);
    *(unsigned *)((char *)*(void **)((char *)var + 4) + 0x18) = n;
    return Tuple::MakeSym(0x4fc, g_103fa138, var);
}
