// Transfer two liveness bits across a range of blocks.
struct tagBV;
unsigned char SbvTransferSetBit(tagBV *, unsigned long, unsigned long);

struct BlockData {
    tagBV *field_0;                                 // 0x0
    tagBV *field_4;                                 // 0x4
    char pad[0x34 - 0x8];
};

extern __declspec(thread) BlockData *tls_f648;

// @ 0x101870e0 forced shrinkwrap off
void NColReplaceLivenessBits(unsigned start, unsigned end, unsigned from, unsigned to)
{
    for (unsigned i = start; i <= end; ++i) {
        BlockData *block = &tls_f648[i];
        SbvTransferSetBit(block->field_0, from, to);
        SbvTransferSetBit(block->field_4, from, to);
    }
}
