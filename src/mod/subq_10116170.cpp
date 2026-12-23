// build: /Oy
// @ 0x10116170 open 63%
// mod.obj: ModCheckReplacedSymtabReferences. A symbol was referenced n times:
// count it, and mark it (or the symbol that replaces it) as referenced. The
// 2005 source gives the logic; the fields and helpers are the 2012 ones.
#include "mod.h"

tagSYMBOL *ModGetReplacedSymbol(tagSYMBOL *);
int ModMarkSymAsReferenced(tagSYMBOL *, int);
int SSSetIsVisited(tagSYMBOL *, int);
unsigned short InterlockedSaturatedAdd16(volatile unsigned short *, unsigned short);

void __fastcall ModCheckReplacedSymtabReferences(tagSYMBOL *s, unsigned short n)
{
    tagSYMBOL *t = s;
    int c = t->kind;
    if (c == 1)
        InterlockedSaturatedAdd16((volatile unsigned short *)&t->flags5c + 1, n);
    if (t->module == tls_850 || ((c != 1 || (t->flags & 0x20) == 0) && c != 4)) {
        if ((t->flags36 & 1) == 0 && t->module == tls_850)
            ModMarkSymAsReferenced(t, 0);
        return;
    }
    tagSYMBOL *r = ModGetReplacedSymbol(t);
    if (r == 0)
        return;
    c = r->kind;
    if (c == 4) {
        if ((r->typeInfo & 0x1e0) == 0xa0 && (r->typeInfo & 0x8000) && (r->flags5c & 0x20) == 0) {
            SSSetIsVisited(r, 1);
            ModMarkSymAsReferenced(r, 0);
            return;
        }
        if (r->typeInfo & 0x10000) {
            if ((r->flags36 & 1) == 0) {
                SSSetIsVisited(r, 1);
                ModMarkSymAsReferenced(r, 0);
            }
        }
    } else if (c == 1) {
        if ((r->typeInfo & 0x1e0) == 0x20 && (r->flags & 0x40) == 0) {
            if ((r->flags36 & 1) == 0) {
                SSSetIsVisited(r, 1);
                ModMarkSymAsReferenced(r, 0);
            }
        }
    }
}
