// build: ltcg /Ob1 /Oi
#include "managed.h"
#include <string.h>
enum tagMEMPOOL { symbolPool = 4 };
enum PutSymFlags { noFlags = 0 };
struct tagSYMTAB;
extern tagSYMTAB Symtab0;
extern const char g_100163b1[];
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
void SsrSegmap(tagSYMBOL *, int);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
int to_be_emitted(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// As in emit/section_suffix.cpp, the last argument is unused in the linked image.
char *pstrconcatdup(const char *left, const char *right, int)
{
    unsigned a = strlen(left), b = strlen(right);
    char *result = getmem(4, a + b + 1);
    memcpy(result, left, a);
    memcpy(result + a, right, b + 1);
    return result;
}

// @ 0x101b24d0 open 88% inline: after padding, LTCG specializes the constant prefix of pstrconcatdup and drops its ecx load.
void WvmMdMakeUnmanagedThunkNativeEntry(tagSYMBOL *sym)
{
    if (!sym->nativeEntry) {
        tagSYMBOL *entry = dupsym(sym, symbolPool);
        entry->flags &= ~3;
        entry->field_24 = 0;
        entry->typeFlags = (entry->typeFlags & 0xfffd7e9f) | 0x80;
        SsrSegmap(entry, 0);
        SSSetKey(entry, newkey());
        entry->name = pstrconcatdup(g_100163b1, entry->name + 6, symbolPool);
        sym->nativeEntry = putsym(&Symtab0, entry, noFlags);
        if (sym->flags & 1)
            to_be_emitted(sym->nativeEntry);
    }
}
