struct tagBV;
struct tagBLOCK;
struct Exit {
    tagBLOCK *block;
    Exit *next;
    int field_8;
};
struct tagHOTZONE {
    tagHOTZONE *parent;
    int field_4;
    tagHOTZONE *next;
    tagBLOCK *first, *last;
    Exit *exits;
    __int64 count;
    int flagged;
};
struct Edge {
    Edge *next;
    int field_4, field_8;
    tagBLOCK *target;
};
struct tagBLOCK {
    tagBLOCK *prev;
    int field_4, field_8;
    Edge *successors;
    char pad_10[0x8c];
    tagBV *dominators;
    char pad_a0[0x14];
    tagHOTZONE *zone;
    unsigned number;
    int field_bc;
    short field_c0;
};
int NColHotZoneIsParent(tagHOTZONE *, tagHOTZONE *);
char *getmem(unsigned, unsigned);
unsigned char FbvTestBit(tagBV *, unsigned long);

// A block may leave several nested zones. Record it once in each exit list.
// @ 0x10082180 forced 0,24,25,1,4,13,14,15,16,20,21,22,2,3~,5,9,10,12~,23,6,7,8~,17,18,19,11; shrinkwrap off
void NColFindHotZoneEntryExits(tagHOTZONE *zone)
{
    for (; zone; zone = zone->next) {
        for (tagBLOCK *b = zone->first; b; b = b->prev) {
            for (Edge *e = b->successors; e; e = e->next) {
                tagBLOCK *target = e->target;
                for (tagHOTZONE *z = b->zone; z; z = z->parent) {
                    if (NColHotZoneIsParent(z, target->zone))
                        break;
                    Exit *exit = z->exits;
                    while (exit && exit->block != b)
                        exit = exit->next;
                    if (!exit) {
                        exit = (Exit *)getmem(8, sizeof(Exit));
                        exit->block = b;
                        exit->next = z->exits;
                        z->exits = exit;
                        if (!z->first || !FbvTestBit(b->dominators, z->first->number))
                            z->flagged = 1;
                    }
                }
            }
            if (b->field_c0)
                for (tagHOTZONE *z = b->zone; z; z = z->parent)
                    z->flagged = 1;
            if (b == zone->last)
                break;
        }
    }
}
