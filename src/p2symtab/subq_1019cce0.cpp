// @ 0x1019cce0 open 61%
// p2symtab.obj: libname - the library-reference data symbol for a name: found in LibTab
// (0x80 slots, open addressing by ModHashName) or made in Symtab0 and entered.
// The 2005 compiler has the same function (p2symtab.c), used as the guide.
#include "fleet/bgi_s029.h"

#pragma intrinsic(strcmp)

extern tagSYMBOL *g_103ea220[0x80];               // LibTab
extern const unsigned short g_10018870[];

void __fastcall AcquireExclusive(int lock);
void __fastcall Release(int lock);
char *__fastcall pstrdup(const char *s, unsigned int pool);
tagSYMBOL *__fastcall putsym(void *tab, tagSYMBOL *sym, int flags);
void __fastcall assert(const unsigned short *expr, int line);

tagSYMBOL *__fastcall libname(char *name, unsigned int basetype, long size, int a4)
{
    int lock = global_symtab_lock;
    AcquireExclusive(lock);
    unsigned h = ModHashName(name) & 0x7f;
    unsigned i = h;
    tagSYMBOL *s;
    for (;;) {
        s = g_103ea220[i];
        if (s == 0) {
            char *copy = pstrdup(name, 4);
            s = newnametabwithname(copy, (tagSYMTAB *)Symtab0, basetype, size, 2, 4, 2, 0, 0, 0, 0);
            if (((s->flags_3b >> 5) & 0xf) != 2)
                s->flags_20 |= 0x2000;
            s->b35 = 0x59;
            if (((s->flags_3b >> 5) & 0xf) == 2) {
                s = putsym((void *)Symtab0, s, 0);
            }
            g_103ea220[i] = s;
            if (a4 != 0)
                to_be_emitted(s, (s->b36 >> 5) & 1);
            Release(lock);
            return s;
        }
        if (strcmp(s->name, name) == 0) {
            if (a4 != 0)
                to_be_emitted(s, (s->b36 >> 5) & 1);
            Release(lock);
            return s;
        }
        i = (i + 1) & 0x7f;
        if (i == h) {
            assert(g_10018870, 0x172a);
            break;
        }
    }
    return 0;
}
