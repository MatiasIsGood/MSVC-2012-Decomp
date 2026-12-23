// @ 0x100671c0 open 35% partial: only the block/tuple walk and the tracked-register skeleton; the inline SbvNextEx bit clearing and the per-register tables are not decoded yet
struct tagFUNC;
struct tagSBVNEXTPOS;
struct tagSym;

extern const unsigned long RegAttrib[];
extern const unsigned long BIT_masks[];
extern const unsigned long BIT_clear_masks[];
extern const unsigned long g_100013b4[];
extern const unsigned long g_100011b4[];

struct tagBV {
    void *nodes;        // 64-bit words
    signed char width;
};
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0;
    unsigned bits1;
};

struct tagTuple {
    char pad_0[4];
    tagTuple *next;      // +4
    int opcode;          // +8
    unsigned char kind;  // +0xc
    unsigned char flags; // +0xd
    char pad_e[6];
    int field_14;        // +0x14
    int field_18;        // +0x18
    void *field_1c;      // +0x1c
    char pad_20[4];
    int field_24;        // +0x24
    tagSym *field_28;    // +0x28
    char pad_2c[4];
    tagTuple *src;       // +0x30
    tagTuple *dst;       // +0x34
};

struct tagSym {
    char pad_0[4];
    tagSym *next;        // +4
    int field_8;         // +8
    unsigned char kind;  // +0xc
    char pad_d[3];
    tagSym *field_10;    // +0x10
    char pad_14[4];
    tagSym *field_18;    // +0x18
    int field_1c;        // +0x1c
    int field_20;        // +0x20
    int field_24;        // +0x24
};

struct tagBLOCK {
    void *vtable;        // +0
    tagBLOCK *next;      // +4
    char pad_8[0x14];
    tagTuple *first;     // +0x1c
    tagTuple *end;       // +0x20
    char pad_24[0x94];
    int number;          // +0xb8
};

struct tagFUNC {
    char pad_0[8];
    tagBLOCK *firstBlock;  // +8: fg->g.first
};

// One 0x64-byte slot of the register symbol table.
struct RegSymEntry {
    char pad_0[0xc];
    tagSym *base;        // +0xc
};

struct TlsBody {
    char pad_0[0x11cc8];
    tagTuple **defTable;      // +0x11cc8
    tagBV **trackedRegs;      // +0x11ccc
    char pad_11cd0[4];
    int *regnumToIndex;       // +0x11cd4
    char pad_11cd8[0x1c];
    RegSymEntry *regSym;      // +0x11cf4
};

extern __declspec(thread) char tls_0[];
static __forceinline TlsBody *State()
{
    TlsBody *p = (TlsBody *)(tls_0 + 8);
    __assume(p != 0);
    return p;
}

void CleanSsaMdUpdateSets(tagTuple *t);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);

// Is the register number one CleanSsa tracks?
static int CsTracked(unsigned rn)
{
    if (rn >= 0x5c)
        return 0;
    unsigned __int64 mask =
        ((unsigned __int64)g_100013b4[rn & 0x3f] << 32) | BIT_masks[rn & 0x3f];
    unsigned __int64 *words = (unsigned __int64 *)(*State()->trackedRegs)->nodes;
    return (words[rn >> 6] & mask) != 0;
}

void CleanSsaCollectLocalInfo(tagFUNC *f)
{
    tagTuple *t;

    for (t = (tagTuple *)f->firstBlock->first; t; t = t->next)
        t->field_1c = 0;
    for (tagBLOCK *b = f->firstBlock; b; b = b->next) {
        int num = b->number;

        for (t = b->first->next; t != b->end; t = t->next) {
            tagTuple *p;
            if (!(t->flags & 1))
                continue;
            CleanSsaMdUpdateSets(t);
            if ((t->kind == 0x14 && t->opcode != 0x2d9) || t->opcode == 0x2c1) {
                for (int i = 0; i < 16; i++)
                    State()->regnumToIndex[i] = -1;
            } else {
                for (p = t->dst; p; p = p->next) {
                    unsigned rn;
                    if (p->kind == 1 && p->field_28->kind == 1 &&
                        (rn = p->field_28->field_20, CsTracked(rn))) {
                        if (p->field_18 == 0)
                            State()->regnumToIndex[rn] = -1;
                        else
                            State()->defTable[p->field_14 >> 2] = p;
                    } else if (p->kind == 0xa) {
                        tagBV *rs = (tagBV *)p->field_24;
                        tagSBVNEXTPOS pos;
                        for (unsigned r = SbvNextEx(rs, &pos); r != 0xffffffff;
                             r = SbvNextEx(0, &pos)) {
                            unsigned rb = State()->regSym[r].base->field_20;
                            if (CsTracked(rb))
                                State()->regnumToIndex[rb] = -1;
                        }
                    }
                }
            }
        }
    }
}
