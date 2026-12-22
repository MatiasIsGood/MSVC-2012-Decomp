// Comparing two nodes by their dynamic instruction counts.
#include "accessors.h"

CHECKED_READ(field_64)

#pragma pack(push, 1)
struct PGDInfo {
    char field_0[0x5c];
    int countLo;
    int countHi;
    int field_64;
    char pad[4];
    int field_6c;
};

struct tagSymbol {
    char field_0[0x9e];
    PGDInfo *pgd;
};
#pragma pack(pop)

struct NodeRef {
    tagSymbol *sym;
};

// @ 0x102174b0 open 81% other: the original's three-way comparisons use `sbb eax,eax / neg eax` for the field_6c tie-break; the build uses `setle al / dec eax` and orders its early returns differently
int __cdecl FCmpNodeDynInstr(const void *ap, const void *bp)
{
    const NodeRef *a = (const NodeRef *)ap, *b = (const NodeRef *)bp;
    if (a == b)
        return 0;
    PGDInfo *pa = a->sym->pgd, *pb = b->sym->pgd;
    int alo = pa->countLo, ahi = pa->countHi;
    if (ahi < pb->countHi)
        return 1;
    if (ahi > pb->countHi)
        return -1;
    if (alo > pb->countLo)
        return -1;
    if (alo < pb->countLo)
        return 1;
    if (Read_field_64(pa) < Read_field_64(pb))
        return 1;
    if (Read_field_64(pa) > Read_field_64(pb))
        return -1;
    int d = pa->field_6c - pb->field_6c;
    return d > 0 ? -1 : 0;
}
