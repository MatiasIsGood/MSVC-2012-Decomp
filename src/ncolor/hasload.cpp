// Whether there is a load of the candidate at a point in the lifetime.
struct tagNCOLLIFETIME {
    char pad[0x8];
    void *field_8;                                  // 0x8
};

// A link in the lifetime's instruction list. Its detail lives at +0x20.
struct InstrLink {
    InstrLink *next;                                // 0x0
    char pad_4[0x1c];
    struct Instr *details;
};

// The instruction detail: flags at 0x1c, the point at 0x14, a block index at 0x10.
struct Instr {
    Instr *next;
    char pad_4[0xc];
    unsigned field_10;                              // 0x10
    unsigned field_14;                              // 0x14
    char pad_18[0x4];
    unsigned flags;                                 // 0x1c
};

struct BlockData {
    char pad[0x24];
    unsigned field_24;                              // 0x24
    char pad_28[0x34 - 0x28];
};

extern __declspec(thread) BlockData *tls_f648;

// @ 0x100c6580 forced 0,1,2,8,9,10,12,13,3,5,6,7,4,11
int NColHasLoadAtPoint(tagNCOLLIFETIME *life, unsigned point)
{
    for (InstrLink *l = (InstrLink *)life->field_8; l; l = l->next) {
        for (Instr *i = l->details; i; i = i->next) {
            if (i->flags & 1) {
                if (tls_f648[i->field_10].field_24 == point)
                    return 1;
            } else if (i->field_14 == point) {
                return 1;
            }
        }
    }
    return 0;
}
