// @ 0x10116340 open 68%
// ModMarkSymAsReferenced from mod.obj: marks a symbol (and its init/weak entries) as
// referenced. Flow transcribed from the 2012 listing.
#include "pool.h"

struct tagSYMBOL;

struct InitRef {
    InitRef *next;                 // 0x00
    InitRef *field_4;              // 0x04
    tagSYMBOL *sym;                // 0x08
};

extern InitRef *InitRefList;
extern int tls_index;

void to_be_emitted(tagSYMBOL *, int);
void SSMarkIsInstantiate(tagSYMBOL *);
void ModMarkExtEntryReferenced(tagSYMBOL *, int);
void ModMarkSymKeyListAsReferenced(InitRef *);
void ModMarkWeakEntryReferenced(tagSYMBOL *, int);

int __fastcall ModMarkSymAsReferenced(tagSYMBOL *sym, int arg)
{
    unsigned char kind = *((unsigned char *)sym + 0x34);
    unsigned ebx = 1;
    if (kind == 4) {
        unsigned attr = *(unsigned *)((char *)sym + 0x3b);
        if (attr & 0x10000)
            return 0;
        if ((attr & 0x1e0) == 0x80) {
            tagSYMBOL *e = *(tagSYMBOL **)((char *)sym + 0x54);
            if (!e)
                e = 0;
            while (e) {
                if ((*(unsigned *)((char *)e + 0x3b) & 0x8000)
                    && !(*(unsigned *)((char *)e + 0x3b) & 0x20000)
                    && (*(unsigned *)((char *)sym + 0x3b) & 0x80000)) {
                    sym = e;
                    break;
                }
                e = *(tagSYMBOL **)e;
            }
            to_be_emitted(sym, (*((unsigned char *)sym + 0x36) >> 5) & ebx);
            if (*(unsigned *)((char *)sym + 0x3b) & 0x400)
                return 0;
            SSMarkIsInstantiate(sym);
            ModMarkExtEntryReferenced(sym, 0);
            return ebx;
        }
        if ((attr & 0x1e0) == 0x40)
            return 0;
        if ((*(unsigned *)((char *)sym + 0x3b) & 0x8000)
            && !(*(unsigned char *)((char *)sym + 0x5c) & 0x20)) {
            to_be_emitted(sym, (*((unsigned char *)sym + 0x36) >> 5) & ebx);
            if (*(unsigned *)((char *)sym + 0x3b) & 0x400)
                return 0;
            SSMarkIsInstantiate(sym);
            ModMarkExtEntryReferenced(sym, 0);
        }
    } else if (kind == 1) {
        unsigned f20 = *(unsigned *)((char *)sym + 0x20);
        if ((f20 & 0x20) && !(f20 & 0x40))
            *(unsigned *)((char *)sym + 0x20) = f20 | 0x40;
        if ((int)f20 < 0) {
            for (InitRef *p = InitRefList; p != 0; p = p->next)
                if (p->sym == sym) {
                    ModMarkSymKeyListAsReferenced(p->field_4);
                    break;
                }
        }
    } else if (!(*(unsigned char *)((char *)sym + 0x36) & 1)) {
        ModMarkWeakEntryReferenced(sym, ebx);
    }
    return ebx;
}
