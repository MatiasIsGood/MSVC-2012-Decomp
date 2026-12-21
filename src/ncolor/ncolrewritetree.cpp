// Rebuild a lifetime's region tree: fill in each region's range from its range chain, clear its tree links,
// sort the regions, then walk the sorted tree into the lifetime.
struct Range {
    Range *next;                                    // 0x0
    char pad_4[0x4];
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLREGION {
    tagNCOLREGION *next;                            // 0x0
    tagNCOLREGION *shorter;                         // 0x4
    unsigned field_8;                               // 0x8
    tagNCOLREGION *longer;                          // 0xc
    Range *ranges;                                  // 0x10
    char pad_14[0x2c - 0x14];
    unsigned start;                                 // 0x2c
    unsigned end;                                   // 0x30
    int order;                                      // 0x34
};

struct tagNCOLLIFETIME {
    char pad_0[0x8];
    tagNCOLREGION *regions;                         // 0x8
    tagNCOLREGION *tree;                            // 0xc
};

// The callee is kept in the same translation unit as the caller (a `static`
// `noinline` definition). The register allocator then sees that NColTreeSortByRange
// preserves `edx` - the region pointer is only read, never written - so it keeps
// the loop's region in `edx` across the call, exactly as the original whole-program
// build did. `noinline` preserves the call instead of folding the body in.
static void __declspec(noinline) NColTreeSortByRange(tagNCOLREGION **root, tagNCOLREGION *region)
{
    for (;;) {
        tagNCOLREGION *r = *root;
        if (!r) {
            *root = region;
            return;
        }
        unsigned mine = region->end - region->start, theirs = r->end - r->start;
        if (mine > theirs)
            root = &r->shorter;
        else if (mine < theirs)
            root = &r->longer;
        else
            root = region->order > r->order ? &r->shorter : &r->longer;
    }
}
void NColWalkSortedTree(tagNCOLREGION **out, tagNCOLREGION *sorted, unsigned *state);

// @ 0x100c8710 exact
void NColRewriteAsTree(tagNCOLLIFETIME *life)
{
    unsigned state = 0;
    tagNCOLREGION *sorted = 0;
    life->tree = 0;
    for (tagNCOLREGION *r = life->regions; r; r = r->next) {
        Range *range = r->ranges;
        r->start = range->start;
        while (range->next)
            range = range->next;
        r->end = range->end;
        r->shorter = 0;
        r->field_8 = 0;
        r->longer = 0;
        NColTreeSortByRange(&sorted, r);
    }
    NColWalkSortedTree(&life->tree, sorted, &state);
}
