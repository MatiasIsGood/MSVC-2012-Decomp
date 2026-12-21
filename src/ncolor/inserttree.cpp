// Inserting a region into the lifetime's tree of shorter/overlapping/longer ranges. The field at +0x3c
// is the generation tag: a region already stamped with it is not inserted twice.
struct tagNCOLREGION {
    int field_0;
    tagNCOLREGION *shorter;                     // 4
    tagNCOLREGION *overlap;                     // 8
    tagNCOLREGION *longer;                      // 0xc
    int field_10;
    int field_14;
    void *uses;                                 // 0x18
    int field_1c[4];                            // 0x1c
    unsigned start;                             // 0x2c
    unsigned end;                               // 0x30
    int order;                                  // 0x34
    int field_38;
    int field_3c;
};

// @ 0x100c87f0 forced 0,10,11,12,1,2,4,5,3,6,8,9,7
void __fastcall NColInsertIntoTree(tagNCOLREGION **link, tagNCOLREGION *region)
{
    tagNCOLREGION *root = *link;
    if (!root) {
        *link = region;
        return;
    }
    if (root->field_3c == region->field_3c)
        return;
    root->field_3c = region->field_3c;
    if (region->end < (*link)->start)
        NColInsertIntoTree(&(*link)->shorter, region);
    else if (region->start > (*link)->end)
        NColInsertIntoTree(&(*link)->longer, region);
    else {
        NColInsertIntoTree(&(*link)->overlap, region);
        if (region->start < (*link)->start)
            NColInsertIntoTree(&(*link)->shorter, region);
        if (region->end > (*link)->end)
            NColInsertIntoTree(&(*link)->longer, region);
    }
}
