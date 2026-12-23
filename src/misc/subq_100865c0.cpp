// @ 0x100865c0 open 66% other: the TLS base load form and the register-bit computation c2 duplicates in the original differ
// MscExpandSaveLoc (misc.obj): moves a save location to the common dominator
// of the current ones. Reconstructed from the 2005 source plus the 2012
// listing (FbvAnd call, bit taken from the physical register symbol).
struct tagBV;
struct tagBLOCK;
struct GREDGE;

struct tagBLOCK {
    char field_0[0x10];
    tagBLOCK *post_next;                        // 0x10
    char field_14[0x10];
    unsigned spIn;                              // 0x24
    char field_28[0x74];
    tagBV *dominators;                          // 0x9c
    char field_a0[0x18];
    unsigned number;                            // 0xb8
};

struct GREDGE {
    char field_0[8];
    tagBLOCK *src;                              // 0x08
};

struct tagSHRINKLOC {
    tagSHRINKLOC *next;                         // 0x00
    tagBLOCK *block;                            // 0x04
    char field_8[4];
    GREDGE *edge;                               // 0x0c
};

struct tagFG {
    char field_0[8];
    tagBLOCK *post_first;                       // 0x08
};

struct tagFUNC {
    char field_0[8];
    tagFG *fg;                                  // 0x08
};

struct tagSYM {
    char field_0[0x2c];
    unsigned field_2c;                          // 0x2c
    char field_30[0x34];
};

extern __declspec(thread) unsigned long tls_dc50;
extern __declspec(thread) tagSYM *tls_113f4;

void __fastcall FbvSetAll(tagBV *bv, unsigned long value);
void __fastcall FbvAnd(tagBV *a, tagBV *b);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

int __fastcall MscExpandSaveLoc(tagFUNC *f, tagBV *tmp, tagSHRINKLOC **saves,
                                tagSHRINKLOC **restores, unsigned long reg)
{
    tagSHRINKLOC *s = saves[reg];
    tagSHRINKLOC *p;
    tagBLOCK *b;

    (void)restores;
    FbvSetAll(tmp, tls_dc50);
    for (p = s; p != 0; p = p->next) {
        tagBLOCK *blk = p->block;
        if (blk == 0)
            blk = (tagBLOCK *)((GREDGE *)p->edge)->src;
        FbvAnd(tmp, blk->dominators);
    }
    for (b = f->fg->post_first; b != 0; b = b->post_next) {
        unsigned bit;
        if (!FbvTestBit(tmp, b->number))
            continue;
        bit = 1u << (tls_113f4[reg].field_2c + (reg > 16 ? 16 : 0));
        if (b->spIn & bit)
            continue;
        b->spIn |= bit;
        s->block = b;
        return 1;
    }
    return 1;
}
