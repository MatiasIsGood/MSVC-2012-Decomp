#include "symtab.h"

extern __declspec(thread) FESYMMAP tls_858;

// @ 0x10101b20 exact
void SSSetBESym(tagSYMBOL *sym, tagSYM *beSym)
{
    tls_858.SetBeSym(sym, beSym);
}

// @ 0x10084f00 exact
int SSGetIsExpanding(tagSYMBOL *sym)
{
    return tls_858.GetIsExpanding(sym);
}

// @ 0x10197eb0 exact
int SSGetIsBottomUpSafe(tagSYMBOL *sym)
{
    return tls_858.GetIsBottomUpSafe(sym);
}

// @ 0x100f5480 forced conv ?SetIsBottomUpSafe@FESYMMAP@@QAEXPAUtagSYMBOL@@H@Z dead=2
void SSMarkIsBottomUpSafe(tagSYMBOL *sym)
{
    tls_858.SetIsBottomUpSafe(sym, 1);
}

// @ 0x1019b210 exact
int SSSetIsVisited(tagSYMBOL *sym, int value)
{
    tls_858.SetIsVisited(sym, value);
    return value;
}

// @ 0x1005e880 exact
unsigned SSSetPASIndex(tagSYMBOL *sym, unsigned index)
{
    return tls_858.GetEntry(sym, true, false)->pasIndex = index;
}
