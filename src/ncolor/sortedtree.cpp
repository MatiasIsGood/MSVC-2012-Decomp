// Numbering the regions of a sorted tree in order, then inserting them into another tree.
struct tagNCOLREGION {
    int field_0;
    tagNCOLREGION *left;                            // 0x4, tagNCOLREGION::shorter
    int field_8;
    tagNCOLREGION *right;                           // 0xc, tagNCOLREGION::longer
    char field_10[0x2c];
    int order;                                      // 0x3c
};

void NColInsertIntoTree(tagNCOLREGION **, tagNCOLREGION *);

// @ 0x100c87a0 forced 0,1,3,2; counts entry=1000 bi@1.0=0:0:0 fill; speed off; shrinkwrap off
void NColWalkSortedTree(tagNCOLREGION **root, tagNCOLREGION *region, unsigned *counter)
{
    while (region) {
        tagNCOLREGION *left = region->left;
        tagNCOLREGION *right = region->right;
        region->left = 0;
        region->right = 0;
        NColWalkSortedTree(root, left, counter);
        region->order = ++*counter;
        NColInsertIntoTree(root, region);
        region = right;
    }
}
