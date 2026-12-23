// Functions still open; notes record what differs.
#include "pogolayout.h"

// @ 0x10212280 open other: large component-merge routine; several nested arc walks with register-pressure differences
tagPOGOCOMP *__fastcall PogoLayoutCombineComponents(tagPOGOCOMP **a, tagPOGOCOMP *b, tagPOGOCOMP *c)
{
    return *a;
}

// @ 0x102128a0 open regalloc: builds the initial component list; the original's loop lives in different registers
tagPOGOCOMP *__fastcall PogoLayoutInsertComponents(unsigned long *count)
{
    return 0;
}

enum PPAFF { PPAFF_NONE = 0, PPAFF_ONE = 1, PPAFF_TWO = 2 };

// @ 0x10212500 open other: weight split over two __int64 divisions per arc; alldiv sequence differs with current source
void __fastcall PogoLayoutComputeAffinity(tagPOGOCOMP *a, tagPOGOCOMP *b, __int64 * const out, int)
{
}

struct tagPOGODATASET;

// @ 0x10212670 open other: two loops over inlining sites with sign-extended weights; the build's source differs
void __fastcall PogoLayoutInline(tagSYMBOL *a, tagSYMBOL *b, tagPOGODATASET *dataset, __int64 weight)
{
}

// @ 0x102129d0 open other: component placement loop with profile counters and affinity marks; source not recovered
void __fastcall PogoLayoutPlaceProcedures()
{
}
