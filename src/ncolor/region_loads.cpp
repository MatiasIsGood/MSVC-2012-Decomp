// Place reloads at a range's first use, at block entry, or on the
// specific incoming edges where the value is missing.
#include "tuple.h"

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLREGION {
    char field_0[0x10];
    tagNCOLTUPRGN *ranges;
};
struct tagNCOLLIFETIME {
    unsigned field_0;
    tagSYM *sym;
};

struct InEdge {
    void *field_0;
    InEdge *next;
    tagBLOCK *from;
};
struct tagBLOCK {
    char field_0[8];
    InEdge *incoming;
    char field_c[0xac];
    unsigned number;
};
struct BlockData {
    char field_0[0x24];
    unsigned first;
    char field_28[0xc];
};
extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) tagBLOCK **tls_f64c;
extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) Tuple **tls_f654;

enum tagMEMPOOL { MP_8 = 8 };
struct tagBV {
    void *head;
    signed char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);
unsigned NColLoadPoint(unsigned, unsigned, tagSYM *);
void NColAddLoad(tagNCOLREGION *, unsigned, unsigned, unsigned, unsigned);
int NColLiveOutInRegion(tagNCOLREGION *, unsigned, tagSYM *);
int NColRepositionLoad(tagSYM *, unsigned, unsigned, unsigned,
                       tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLREGION *);

// @ 0x100c96a0 open 89% regalloc: moving the block-entry load to cold code and swapping the region and block slots leaves different TLS loads and edge-loop registers
int NColBuildRegionLoads(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                         tagSYM *reg, tagNCOLREGION *rest)
{
    tagSYM *sym = life->sym;
    int changed = 0;
    tagBV *moved = 0;
    for (tagNCOLTUPRGN *range = region->ranges; range; range = range->next) {
        unsigned start = range->start;
        if (moved && SbvTestBit(moved, start))
            continue;
        unsigned first = tls_f650[start];
        unsigned last = tls_f650[range->end];
        int noLoad = NColIsNoLoadDef(life, start);
        for (unsigned b = first; b <= last; ++b) {
            tagBLOCK *block = tls_f64c[b];
            if (b == first) {
                if (noLoad)
                    continue;
                if (tls_f654[start]->kind != KIND_BLOCK) {
                    unsigned pos = NColLoadPoint(start, range->end, sym);
                    NColAddLoad(region, pos, 0, b, 0);
                    range->start = pos;
                    changed = 1;
                    continue;
                }
            }

            unsigned live = 0;
            unsigned total = 0;
            InEdge *p;
            for (p = block->incoming; p; p = p->next) {
                ++total;
                live += NColLiveOutInRegion(region, p->from->number, reg);
            }
            if (!live) {
                NColAddLoad(region, tls_f648[b].first, 0, b, 8);
                changed = 1;
                continue;
            }
            if (total != live) {
                for (p = block->incoming; p; p = p->next) {
                    unsigned pred = p->from->number;
                    if (NColLiveOutInRegion(region, pred, reg))
                        continue;
                    unsigned pos = tls_f648[pred + 1].first - 1;
                    changed = 1;
                    if (pred >= b && reg &&
                        NColRepositionLoad(reg, pos, pred, b, life, region, rest)) {
                        if (!moved) {
                            moved = BvAllocPbv(MP_8);
                            moved->pool = MP_8;
                        }
                        SbvSetBit(moved, pos);
                    } else {
                        NColAddLoad(region, pos, pred, b, 1);
                    }
                }
            }
        }
    }
    if (moved)
        SbvFree(moved);
    return changed;
}
