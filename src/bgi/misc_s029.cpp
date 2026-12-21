// Miscellaneous buffer-overflow instrumentation helpers.
#include "fleet/bgi_s029.h"

// @ 0x101c87a0 open other: the original follows the tuple's def chain through FindDefSym and checks symbol flags at +0x34/+0x3f/+0x35; the build uses a simpler IsBetween loop
int __fastcall IsRetAssigment(tagFUNC *fn, Tuple *t, Tuple *end)
{
    if (!(((1 << t->kind) & 0x1000) != 0))
        return 0;
    Tuple *s = t->src;
    while (s && s != end) {
        if ((((1 << s->kind) & 0x1000) != 0) && IsBetween(s, t, end))
            return 1;
        s = (Tuple *)s->next;
    }
    return 0;
}

// @ 0x101c3b90 open other: the original uses a two-step TLS dereference through [tls+0x850] then +0x398 and ranges the flags value; the build uses the tls_850 symbol directly and folds the range check into add/cmp
void __fastcall AnalyzeEmittedSymbol(tagSYMBOL *sym, struct _tag_NSYMLIST *list)
{
    if (sym->b34 == 1)
        return;
    if (!GlobalIsUnsafeCandidate(sym) || !ShouldColorGlobal(sym))
        return;
    unsigned flags = *(unsigned *)((char *)tls_850 + 0x398) & 0x78000000;
    if (flags < 0x8000000 || flags > 0x18000000)
        return;
    InsertSymbol(list, sym);
    AnalyzeInit(sym);
}

// @ 0x101c9960 open other: the original copies both input strings then formats them with __snprintf_s and two format strings; the build concatenates a fixed _wrp suffix without formatting
const char *__fastcall _GetWrapperName(char *a, const char *b)
{
    unsigned len = 0;
    while (b[len])
        len++;
    char *dst = (char *)getmem(4, len + 9);
    unsigned i = 0;
    for (; i < len; i++)
        dst[i] = b[i];
    dst[len] = '_';
    dst[len + 1] = 'w';
    dst[len + 2] = 'r';
    dst[len + 3] = 'p';
    dst[len + 4] = 0;
    return dst;
}

// @ 0x101c6bb0 open other: the original copies the name with strcpy_s into getmem memory and computes an 8-byte-aligned symbol size from a4; the build passes the name directly to newnametabwithname
tagSYMBOL *__fastcall CreateInitializerSymbol(char *name, tagSYMBOL *sym, long a3, unsigned char a4)
{
    (void)sym;
    return newnametabwithname(name, (struct tagSYMTAB *)Symtab0, 0, 0, a3, (int)a4, 0, 0, 0, 0, 0);
}
