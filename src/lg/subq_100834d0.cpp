// @ 0x100834d0 open 80% regalloc: the loop's blocks (fg in esi vs ebx), free-list branch polarity, and constants materialised instead of lea from the known zero; the reach/BV logic itself matches
// BLOCK.reach: the set of blocks that reach each block (fixed point over the predecessors), lg.obj.
struct tagFBV {
    unsigned __int64 *bits;        // 0x00
    unsigned kind : 8;             // 0x04
    unsigned nbits : 24;           // 0x05
};
struct tagARC {
    tagARC *nextOut;               // 0x00
    tagARC *nextPred;              // 0x04
    struct tagBLOCK *source;       // 0x08
    struct tagBLOCK *destination;  // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    tagARC *incoming;              // 0x08
    tagARC *outgoing;              // 0x0c
    char field_10[0x98];
    tagFBV *reach;                 // 0xa8
    char field_ac[0xc];
    int number;                    // 0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct LgThreadState {
    char field_0[0xdc48];
    unsigned long blockCount;      // 0xdc50 of the thread's block
};
extern __declspec(thread) unsigned long tls_dc50;   // block count
extern __declspec(thread) tagFBV *tls_5e4;           // reach bit-vector free list
extern __declspec(thread) char tls_8[0x13000];       // thread state, at TLS offset 8
extern const unsigned __int64 BIT_masks[];

char *getmem(unsigned, unsigned);
tagFBV *BvAllocPbv(unsigned, unsigned long);
tagFBV *FbvInit(tagFBV *, unsigned);

void __fastcall LgFindReachableGraph(tagFLOWGRAPH *fg)
{
    tagBLOCK *b;
    tagARC *a;
    tagFBV *tmp;
    int changed;
    int i, n;

    for (b = fg->first; b; b = b->next) {
        if (b->number != -1) {
            tagFBV *v = tls_5e4;
            if (v != 0) {
                tls_5e4 = (tagFBV *)v->bits;
                v->bits = 0;
            } else {
                v = (tagFBV *)getmem(7, sizeof(*v));
                v->nbits = tls_dc50;
            }
            v->bits = (unsigned __int64 *)getmem(7, ((tls_dc50 + 63) >> 6) * 8);
            v->kind = 7;
            b->reach = v;
            v->bits[(unsigned)b->number >> 6] |= BIT_masks[b->number & 63];
        }
    }
    char *state = tls_8 + 8;
    __assume(state != 0);
    tmp = FbvInit(BvAllocPbv(7, ((LgThreadState *)state)->blockCount), 7);
    do {
        changed = 0;
        for (b = fg->first; b; b = b->next) {
            unsigned __int64 *tp;
            unsigned __int64 *bp;

            if (b->number == -1)
                continue;
            n = (b->reach->nbits + 63) >> 6;
            tp = tmp->bits;
            bp = b->reach->bits;
            i = n;
            do {
                *tp++ = *bp++;
            } while (--i);
            for (a = b->incoming; a; a = a->nextPred) {
                if (a->source->number != -1) {
                    tagFBV *r = a->source->reach;
                    unsigned __int64 *rp = r->bits;

                    bp = tmp->bits;
                    i = (r->nbits + 63) >> 6;
                    do {
                        *bp++ |= *rp++;
                    } while (--i);
                }
            }
            if (tmp->nbits == b->reach->nbits) {
                unsigned __int64 *rp = b->reach->bits;

                i = 0;
                for (; i < n; i++)
                    if (tmp->bits[i] != rp[i])
                        break;
                if (i == n)
                    continue;
            }
            bp = b->reach->bits;
            tp = tmp->bits;
            i = n;
            do {
                *bp++ = *tp++;
            } while (--i);
            changed = 1;
        }
    } while (changed);
}

