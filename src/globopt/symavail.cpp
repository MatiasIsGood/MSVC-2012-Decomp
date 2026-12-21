// Whether a symbol's bit is set in the sparse bit vector of available symbols.
typedef unsigned __int64 BitWord;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const BitWord BIT_masks[];

struct tagSYM {
    char pad_0[0x18];
    void *field_18;                         // 0x18
    void *field_1c;                         // 0x1c
    unsigned field_20;                      // 0x20
};

struct tagSBV {
    unsigned long firstBit;                 // 0
    unsigned low;                           // 4
    unsigned high;                          // 8
    tagSBV *next;                           // 0xc
};
struct tagBV {
    tagSBV *head;                           // 0
};

extern __declspec(thread) tagBV *tls_de08;

// @ 0x10156d20 open 72% regalloc: counts entry=1000 bi@5.0=0:0:0 fill and speed off recover the loop head, but the low node word loads separately instead of folding into and ecx,[edx+4]
unsigned char __fastcall GoptIsSymAvail(tagSYM *sym)
{
    unsigned bit = sym->field_20;
    if (sym->field_18)
        return 0;
    unsigned long first = bit & ~63UL;
    tagBV *bv = tls_de08;
    tagSBV *node = bv->head;
    while (node && node->firstBit < first)
        node = node->next;
    if (node) {
        if (node->firstBit != first)
            return 0;
    } else {
        node = 0;
    }
    if (node) {
        BitWord mask = BIT_masks[bit & 63];
        _ReadWriteBarrier(); // Load both halves of the mask before the node bits.
        if (((unsigned)mask & node->low) | ((unsigned)(mask >> 32) & node->high))
            return 1;
    }
    return 0;
}
