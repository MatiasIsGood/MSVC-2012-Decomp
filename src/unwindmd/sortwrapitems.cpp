// Comparator for sorting unwind wrapper list entries by location and symbol offset.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagWRAPSYM {
    char pad_00[0x04];
    int offset;            // 0x04
};

struct tagWRAPLOC {
    char pad_00[0x04];
    int offset;            // 0x04
    char pad_08[0x04];
    int seg;               // 0x0c
};

struct tagWRAPITEM {
    char pad_00[0x1c];
    tagWRAPLOC *loc;       // 0x1c
    tagWRAPSYM *sym;       // 0x20
};

struct tagWRAPLST {
    int field_00;          // 0x00
    tagWRAPITEM *item;     // 0x04
};

// @ 0x10192c40 forced 0,2,4,6,7,9,8,3,1,5
int __fastcall UWSortWrapItems(tagWRAPLST *a, tagWRAPLST *b)
{
    tagWRAPITEM *ia = a->item;
    tagWRAPITEM *ib = b->item;
    tagWRAPLOC *la = ia->loc;
    tagWRAPLOC *lb = ib->loc;
    if (!la)
        return lb != 0 ? 1 : 0;
    if (!lb)
        return -1;
    if (la->seg != lb->seg)
        return la->seg - lb->seg;
    int left = la->offset;
    int right = lb->offset;
    _ReadWriteBarrier(); // Both offsets are loaded before the comparison.
    if (left != right)
        return left - right;
    return ia->sym->offset - ib->sym->offset;
}
