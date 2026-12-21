// Remove a closed tuple window from a region, trim its loads and reconnect live exits.
#include "tuple.h"

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    char pad_4[0xc];
    unsigned block;
    unsigned position;
    int field_18;
    unsigned char flags;
};
struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;
    char pad_14[0xc];
    tagNCOLLOAD *loads;
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) Tuple **tls_f654;

char *getmem(unsigned, unsigned);
void NColCleanupLoad(tagNCOLLOAD *);
int NColBlPostDominatesBl(unsigned, unsigned);
void NColExtraLoad(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned, unsigned, tagNCOLLIFETIME *);
void NColAddTransferLoads(tagNCOLLIFETIME *, tagNCOLREGION *, unsigned, tagNCOLLIFETIME *, unsigned, unsigned);

static __forceinline tagNCOLTUPRGN *rangeAt(tagNCOLREGION *region, unsigned pos)
{
    for (tagNCOLTUPRGN *p = region->ranges; p; p = p->next) {
        if (p->start <= pos && p->end >= pos)
            return p;
    }
    return 0;
}

// @ 0x100c6e50 open 90% frame: the original spills the thread-local base and next load, and splits the no-reload transfer call into a cold block.
void NColSubtractWindowFromRegion(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                                  tagNCOLLIFETIME *other, unsigned first, unsigned *lastPos)
{
    unsigned last = *lastPos;
    Tuple *t = tls_f654[last];
    unsigned reload;
    if ((1u << (t->kind & 31)) & 0xa0000) {
        if (Tuple::FindSrcSym(t, other->sym) || Tuple::FindDstSym(t, other->sym)) {
            reload = 0;
        } else {
            reload = last;
            *lastPos = --last;
        }
    } else {
        reload = last + 1;
    }

    tagNCOLTUPRGN *prev = 0;
    for (tagNCOLTUPRGN *r = region->ranges, *next; r; r = next) {
        next = r->next;
        if (r->start > last)
            break;
        if (r->end >= first) {
            if (r->start >= first) {
                if (r->end > last) {
                    r->start = last + 1;
                } else {
                    if (prev)
                        prev->next = next;
                    else
                        region->ranges = next;
                    if (next)
                        next->prev = prev;
                    continue;
                }
            } else if (r->end > last) {
                tagNCOLTUPRGN *tail = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
                tail->start = last + 1;
                tail->end = r->end;
                r->end = first - 1;
                tail->next = r->next;
                if (r->next)
                    r->next->prev = tail;
                r->next = tail;
                tail->prev = r;
                r = tail;
            } else {
                r->end = first - 1;
            }
        }
        prev = r;
    }

    tagNCOLLOAD *prior = 0;
    for (tagNCOLLOAD *load = region->loads, *after; load; load = after) {
        after = load->next;
        unsigned pos = load->position;
        if (load->flags & 1) {
            unsigned block = load->block;
            unsigned finish = tls_f650[last];
            if (block != finish && !NColBlPostDominatesBl(finish, block)) {
                prior = load;
                continue;
            }
            pos = tls_f648[block].start;
        }
        if (pos >= first && pos <= last) {
            NColCleanupLoad(load);
            if (prior)
                prior->next = after;
            else
                region->loads = after;
        } else {
            prior = load;
        }
    }

    if (!reload)
        NColAddTransferLoads(life, region, last, other, 0, 0);
    else if (rangeAt(region, reload))
        NColExtraLoad(life, region, reload, tls_f650[last], other);

    unsigned finish = tls_f650[last];
    for (unsigned block = tls_f650[first]; block < finish; ++block)
        NColAddTransferLoads(life, region, tls_f648[block].start, other, block, finish);
}
