// Whether a symbol's bit is set in the sparse bit vector of available symbols.
// TLS is reached the way the original does: fs:[0x2c] -> tls_index slot -> block base,
// then the tagBV * sits at block offset 0xde08 (constant.cpp reads tls[0xde08] the
// same way).  __declspec(thread) would emit fs:[0] instead of fs:[0x2c], so use
// __readfsdword directly (see lur/lurdefpulled.cpp).
extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;                  // plain global: the module's TLS slot index

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord g_100013b4[];   // high half of each BIT_masks entry (&BIT_masks[0]+4)

struct tagSBV {
    unsigned long firstBit;   // 0
    unsigned low;             // 4
    unsigned high;            // 8
    tagSBV *next;             // 0xc
};
struct tagBV {
    tagSBV *head;             // 0
};

struct tagSYM {
    char pad_0[0x18];
    void *field_18;                 // 0x18
    void *field_1c;                 // 0x1c
    unsigned field_20;              // 0x20  (bit index)
};

// @ 0x10156d20 open 83%
unsigned char __fastcall GoptIsSymAvail(tagSYM *sym)
{
    unsigned bit = sym->field_20;
    if (sym->field_18)
        return 0;
    unsigned long first = bit & ~63UL;
    tagBV *bv = *(tagBV **)((char *)((void **)__readfsdword(0x2c))[tls_index] + 0xde08);
    tagSBV *node = bv->head;
    while (node && node->firstBit < first)
        node = node->next;
    if (!node || node->firstBit != first)
        return 0;
    if (((unsigned)BIT_masks[bit & 63] & node->low) | ((unsigned)g_100013b4[bit & 63] & node->high))
        return 1;
    return 0;
}
