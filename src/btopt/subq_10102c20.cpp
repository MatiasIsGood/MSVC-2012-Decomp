// BtIdentifyGroup (btopt.obj): identify a group of blocks around one block.
// Reconstructed from the listing; the btopt class layout follows src/btopt/intervals.cpp.

struct tagBLOCK;
struct tagARC;

struct tagSBV {
    unsigned long firstBit;                        // 0
    unsigned low;                                  // 4
    unsigned high;                                 // 8
    tagSBV *next;                                  // 0xc
};

struct tagBV {
    tagSBV *head;
    unsigned char pool;
};

extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];

struct tagBLOCK {
    tagBLOCK *next;                                // 0
    char pad_4[8];
    tagARC *outgoing;                              // 0xc
    char pad_10[0xa8];
    unsigned field_b8;                             // 0xb8
};

struct tagARC {
    tagARC *nextOut;                               // 0
    tagARC *nextIn;                                // 4
    tagBLOCK *source;                              // 8
    tagBLOCK *destination;                         // 0xc
};

tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
void __fastcall SbvFreeList(tagBV *);
unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);

class btopt {
    void *func;                                    // 0
    char field_4[0x14];
    tagBLOCK *field_18;                            // 0x18
    tagBLOCK *lastBlock;                           // 0x1c
    unsigned short field_20;                       // 0x20
    char field_22[2];
    int field_24;                                  // 0x24
    int field_28;                                  // 0x28
    int field_2c;                                  // 0x2c
    int field_30;                                  // 0x30
    char field_34[4];
    int field_38;                                  // 0x38
    char field_3c[0xc];
    int field_48;                                  // 0x48
    int field_4c;                                  // 0x4c
    char field_50[4];
    int field_54;                                  // 0x54
    int field_58;                                  // 0x58
    char field_5c[4];
    tagBV *blocks;                                 // 0x60
    int BtCheckBlock(tagBLOCK *);
    int BtIdentifyGroup(tagBLOCK *);
public:
};

// @ 0x10102c20 open 66% other: entry reset, the arc-distance loop with the bit-vector marks and the block-chain loop with BtCheckBlock and the field_48/field_4c update are in place; the exact second-phase branches (SAT selection, the countA/countB bookkeeping) and the register/slot roles differ
int btopt::BtIdentifyGroup(tagBLOCK *block)
{
    lastBlock = block;
    field_18 = block;
    field_2c = 0;
    field_24 = 0;
    field_54 = 0;
    SbvFreeList(blocks);
    if (BtCheckBlock(block) == -1)
        return 0;

    int countA = 2;
    int flag = 1;
    int outer = 1;
    int countB = 2;
    unsigned base = block->field_b8;
    unsigned best = 0;
    tagBLOCK *bestBlock = 0;
    unsigned second = 0;
    tagBLOCK *secondBlock = 0;
    for (tagARC *arc = block->outgoing; arc != 0; arc = arc->nextOut) {
        tagBLOCK *d = arc->destination;
        unsigned delta = d->field_b8 - base;
        if (delta > best) {
            if (best > second) {
                second = best;
                secondBlock = bestBlock;
            }
            best = delta;
            bestBlock = d;
            tagSBV *node = SbvGetOrAddNode(blocks, delta);
            node->low |= (unsigned)BIT_masks[delta & 0x3f];
            node->high |= g_100013b4[(delta & 0x3f) * 2];
        } else if (delta > second) {
            second = delta;
            secondBlock = d;
        }
    }
    tagBLOCK *b = block->next;
    unsigned n = 0;
    for (;;) {
        if (b == 0)
            return 0;
        if (n >= 0x7f)
            return 0;
        ++n;
        unsigned limit = b->field_b8 - base;
        if (limit > 0x80)
            return 0;
        int r = BtCheckBlock(b);
        if (r == -1)
            return flag > 1;
        countA += r;
        for (tagARC *arc = b->outgoing; arc != 0; arc = arc->nextOut) {
            tagBLOCK *d = arc->destination;
            unsigned delta = d->field_b8 - base;
            if (delta <= second || delta >= best)
                continue;
            second = delta;
            secondBlock = d;
            if (!SbvTestAndSetBit(blocks, delta))
                ++countB;
        }
        if (--countB == 2) {
            field_48 = (int)secondBlock;
            field_4c = (int)bestBlock;
            field_20 = (unsigned short)countA;
            field_28 = field_2c;
            field_30 = field_38;
            lastBlock = b;
            field_58 = field_54;
            flag = outer;
        }
        b = b->next;
    }
}





