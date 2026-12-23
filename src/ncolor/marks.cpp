// build: ltcg
// Mark successors whose first tuple is available within the requested range.
struct tagSYM;
struct tagNCOLTUPRGN;
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

struct tagBLOCK;
struct tagEDGE {
    tagEDGE *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char pad[0xc];
    tagEDGE *succs;
    char pad_10[0xa8];
    unsigned cluster;
};
struct BlockCluster {
    unsigned entry, exit, start, stop;
    int marked, passThrough;
};
struct tagNCOLBLOCKDATA {
    char pad[0x24];
    unsigned start;
    char rest[0xc];
};

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;
extern __declspec(thread) tagBLOCK **tls_f64c;
extern __declspec(thread) tagNCOLTUPRGN **tls_f678;
extern __declspec(thread) BlockCluster *tls_f680;

// @ 0x100c9060 open 95% schedule: with counts entry=1000 fill and speed off only the block order is left, and that the original adds the offset to hot ([ecx+eax], ours [eax+ecx]) and spills it first; reading tls_f680 anew at each use gives [ecx+eax] at the first
unsigned __fastcall NColMarkSuccessors(unsigned index, tagSYM *reg, unsigned skip, unsigned low, unsigned high)
{
    unsigned result = index + 1;
    for (tagEDGE *edge = tls_f64c[index]->succs; edge; edge = edge->nextSucc) {
        unsigned block = edge->to->cluster;
        unsigned start = tls_f648[block].start;
        if (start > high || start < low || !tls_f678[start])
            continue;
        BlockCluster *hot = tls_f680;
        if (hot[block].entry == skip || !NColFindFirstOverlappingAvailRegion(reg, start, start))
            continue;
        if (block < result)
            result = block;
        hot[block].marked = 1;
    }
    return result;
}
