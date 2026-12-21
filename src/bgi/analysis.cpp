// Analysis helpers from bgi.obj.
#include "fleet/bgi_s028.h"

// @ 0x101c8d40 exact
void SetProtected(_tag_NSYMLIST list)
{
    for (tagSYMLIST *p = list.head; p; p = p->next) {
        tagSYM *sym = SSGetBESym(p->sym);
        if (!sym)
            continue;
        sym = SSGetBESym(p->sym);
        if (!sym->sym)
            continue;
        sym->sym->field_3c = 1;
    }
}

// @ 0x101c8940 exact
int MaxAlignment(_tag_NSYMLIST *list)
{
    (void)list;
    int max = 0;
    tagSYMLIST *p = (tagSYMLIST *)tls_b960;
    for (; p; p = p->next) {
        int a = 1 << (p->sym->field_40 >> 4);
        if (max <= a)
            max = a;
    }
    return max;
}

// @ 0x101c8df0 exact
int ShouldInsertGuard(tagSYMBOL *sym)
{
    tagSYMLIST *a = (tagSYMLIST *)tls_b960;
    tagSYMLIST *b = (tagSYMLIST *)tls_b964;
    if (sym == a->sym || sym == b->sym || sym == a->next->sym)
        return 0;
    return 1;
}

// @ 0x101c5f00 exact
void CollectCatchObjects(tagSYMBOL *sym)
{
    if (sym->field_34 != 1)
        return;
    if ((sym->field_3f & 0xe) != 2)
        return;
    if (sym->flags != 0x800)
        return;
    InsertSymbol((_tag_NSYMLIST *)&tls_b95c, sym);
}

// @ 0x101c8a20 open other: CeilDiv's divisor is already in EDX in the original, saving `push 8; pop edx`
int NextMaskFits(tagFUNC *func, tagSYMBOL *sym, tagSYMBOL *sym2, unsigned off)
{
    (void)func;
    tagSYM *s = SSGetBESym(sym2);
    int words = CeilDiv(s->field_24, 8);
    unsigned zeros = NumZeroBits(sym, sym2);
    unsigned total = zeros + off;
    return words + total <= 0x39;
}
