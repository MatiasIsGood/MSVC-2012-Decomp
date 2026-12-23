// ssa_alias.obj: marks the webs of the phis that no use needs.

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    unsigned type;                                      // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    int field_1c;
    int field_20;
    unsigned char field_24;                             // 0x24
    unsigned char field_25;                             // 0x25
    int field_28;
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
};

struct tagBLOCK {
    char field_0[0xc];
    tagBLOCK *succ;                                     // 0x0c
    char field_10[8];
    unsigned field_18;                                  // 0x18
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
};

struct tagBV {
    int field_0;
    unsigned size;                                      // 0x04
};

int __fastcall SsaMarkWeb(Tuple *t, tagBV *bv);

// @ 0x1008e770 open 12% partial: only the entry tuple walk and the successor recursion are outlined; the phi-web merge (BIT_masks/g_100013b4, per-thread tables at tls+0x448/0x504) and SsaMarkWeb are not
void __fastcall SsaMarkWebsOfUselessPhis(tagBLOCK *block, tagBV *bv)
{
    Tuple *t = block->first->next;
    while (t != block->last) {
        if (t->opcode == 0x529) {
            if (t->field_24)
                break;
            // merge the phi's web into bv
        } else if (t->kind == 0x1a)
            break;
        t = t->next;
    }
    block->field_18 |= 1;
    for (tagBLOCK *s = block->succ; s; s = s->succ) {
        if (!(s->field_18 & 1))
            SsaMarkWebsOfUselessPhis(s, bv);
    }
    (void)SsaMarkWeb;
}
