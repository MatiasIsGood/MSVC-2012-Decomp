// Branch-tuning block check: whether a block is a tail-merge / branch-split candidate.

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 4
    int opcode;                                     // 8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    char pad_e[0x10 - 0xe];
    unsigned type;                                  // 0x10
    char pad_14[0x18 - 0x14];
    int field_18;                                   // 0x18
    int field_1c;                                   // 0x1c
    int field_20;                                   // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

struct tagARC {
    tagARC *field_0;                                // 0
    char pad_4[8];
    tagARC *field_c;                                // 0xc
    char pad_10[0xa8];
    int field_b8;                                   // 0xb8
};

struct tagBLOCK {
    char pad_0[0xc];
    tagARC *field_c;                                // 0xc
    char pad_10[8];
    Tuple *field_18;                                // 0x18
    Tuple *field_1c;                                // 0x1c
    Tuple *field_20;                                // 0x20
    int field_24;                                   // 0x24
    char pad_28[0x90];
    int field_b8;                                   // 0xb8
};

class btopt {
    char pad_24[0x24];
public:
    Tuple *field_24;                                // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    char pad_30[8];
    unsigned field_38;                              // 0x38
    char pad_3c[0x18];
    Tuple *field_54;                                // 0x54
private:
    char pad_58[0x2da8 - 0x58];
    int field_2da8;                                 // 0x2da8
    int BtCheckBlock(tagBLOCK *block);
};

Tuple *__fastcall FindPrevInstrBB(Tuple *t);
Tuple *__fastcall FindUseSym(Tuple *t, void *sym, int flag);
Tuple *__fastcall FindUse(Tuple *t, int flag);

// @ 0x10102e80 open 55% layout: whole body approximated from the listing; the arc-weight loop, the
int btopt::BtCheckBlock(tagBLOCK *block)
{
    int n = 0;
    tagARC *arc = block->field_c;
    if (arc) {
        if (++n > 2)
            return 0;
        do {
            if (arc->field_c->field_b8 <= block->field_b8)
                return 0;
            arc = arc->field_0;
        } while (arc);
    }
    int flag = field_2c == 0;
    if (n == 1) {
        if (flag)
            return -1;
    }
    for (;;) {
        Tuple *prev = FindPrevInstrBB(block->field_20);
        if (!prev || prev->opcode != 0x546)
            return 0;
        Tuple *x;
        if (field_2da8 != 0) {
            Tuple *p = (Tuple *)prev->field_28;
            if (p->opcode == 0)
                return 0;
            x = prev;
            if (flag) {
                field_2c = x->src->field_24;
                field_38 = x->src->type;
                field_24 = (Tuple *)x->field_18;
                return 2;
            }
        } else {
            x = FindPrevInstrBB(prev);
            if (!x || x->opcode != 0x53d)
                return 0;
            if (x->src->type != x->src->next->type)
                return 0;
            Tuple *dst = x->dst;
            if (!dst || ((1u << dst->kind) & 6) == 0 || !((Tuple *)dst->field_24)->field_18)
                return 0;
            if (FindUseSym(x, (void *)dst->field_24, 0) != prev)
                return 0;
            Tuple *src = x->src;
            Tuple *sn = src->next;
            if (sn->kind != 7) {
                if (src->kind != 7)
                    return 0;
                src = src->next;
            }
            Tuple *s2 = src;
            if (((1u << s2->kind) & 6) == 0)
                return 0;
            Tuple *st = (Tuple *)s2->field_24;
            if (st->kind != 3)
                return 0;
            if ((x->type & 0x1f000) != 0x2000)
                return 0;
            Tuple *p = (Tuple *)prev;
            if ((p->flags & 0x1f) != 4)
                return 0;
            Tuple *q = FindPrevInstrBB(x);
            if (!q || q->opcode != 0x52d)
                return 0;
            Tuple *qc = q->src;
            if (qc->kind != 2 || ((Tuple *)qc->next)->kind != 7)
                return 0;
            if (qc->type != q->src->next->type)
                return 0;
            Tuple *qd = q->dst;
            if (!qd || ((1u << qd->kind) & 6) == 0 || !((Tuple *)qd->field_24)->field_18)
                return 0;
            if (FindUse(q, 0) != x)
                return 0;
            if (((Tuple *)q->dst->field_24)->field_24 != ((Tuple *)s2->field_24)->field_24)
                return 0;
            x = q;
            s2 = q->src;
            field_2c = s2->field_24;
            field_38 = s2->type;
            field_24 = (Tuple *)x->field_18;
            return 3;
        }
        return 0;
    }
}
