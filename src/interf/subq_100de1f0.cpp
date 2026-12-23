// @ 0x100de1f0 open 19% partial: only the sparse-word find/insert reconstructed; range checks and ItfPasInterf path missing
// BuildPASListForIndex from interf.obj: adds one bit to the PAS bit-vector of
// a value, allocating the sparse word and its set node on demand.
// Partial body: only the find-or-insert of the sparse word is reconstructed;
// the range checks and the ItfPasInterf path are missing.

typedef unsigned long long BitWord;
extern const BitWord BIT_masks[];
extern const BitWord g_100013b4[];      // BIT_masks + 1

struct tagSBV {
    unsigned key;                       // 0x00
    BitWord bits;                       // 0x04
    tagSBV *next;                       // 0x0c
};
struct tagBV {
    unsigned field_0;                   // 0x00
    BitWord bits;                       // 0x04
    struct tagSBV *field_c;             // 0x0c
};
tagBV *__fastcall BvAllocPbv(int);
tagSBV *__fastcall SbvAlloc(tagBV *);

struct InterfState {
    char field_0[0xebc0];
    tagBV **vectors;                    // 0xebc0
    char field_ebc4[0xec40 - 0xebc4];
    unsigned maxIndex;                  // 0xec40
};
extern __declspec(thread) char tls_0[];

void __fastcall BuildPASListForIndex(unsigned index, unsigned arg2)
{
    InterfState *st = (InterfState *)(tls_0 + 8);
    unsigned mask = index & 0xffffffc0;
    unsigned pos = index & 0x3f;
    tagBV **slots = st->vectors;
    if (!slots[index]) {
        tagBV *bv = BvAllocPbv(0);
        *((unsigned char *)bv + 4) = 0;
        slots[index] = bv;
    }
    tagSBV **link = (tagSBV **)slots[index];
    tagSBV *node = *link;
    while (node && node->key < mask) {
        link = &node->next;
        node = node->next;
    }
    if (!node) {
        node = SbvAlloc((tagBV *)link);
        node->key = mask;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[pos];
}
