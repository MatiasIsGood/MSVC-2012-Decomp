// @ 0x100faa00 open 81%
// WrnIsMMIntrinApparentlyLegalUseBeforeDef from warn.obj: the mm intrinsic variant
// of the C4700 false-positive test. Logic from the 2005 source of the same name.
struct SYM;

union TY {
    unsigned bits;
    struct {
        unsigned short size : 12;
        unsigned short cls_lo : 4;
        unsigned short cls_hi : 1;
        unsigned short rest : 15;
    };
};
#define TY_CLASS(x) (((x).bits >> 12) & 0x1f)
#define TY_SIZE(x) ((x).size)

class Tuple {
public:
    char pad_0[8];
    unsigned opcode;    // 0x08
    unsigned char kind; // 0x0c
    char pad_d[3];
    TY type;            // 0x10
    char pad_14[0x10];
    SYM *sym;           // 0x24
    char pad_28[0xc];
    Tuple *dst;         // 0x34
};

struct SYM {
    char pad_0[0xc];
    void *base;   // 0x0c
    char pad_10[8];
    void *def;    // 0x18
    int size;     // 0x24
    int offset;   // 0x28
};

Tuple *__fastcall FindUse(Tuple *t, Tuple **useLeaf);
int __fastcall WrnIsPackedBitfieldIntrin(Tuple *u);
int __fastcall WrnIsMMIntrinProvidesDefOfArg(Tuple *u, Tuple *useLeaf);

int __fastcall WrnIsMMIntrinApparentlyLegalUseBeforeDef(Tuple *t, Tuple *leaf)
{
    Tuple *useLeaf = leaf;
    Tuple *u;
    Tuple *v;
    unsigned char found;
    unsigned char cls;

    if (t->opcode != 0x50d && t->opcode != 0x524)
        return 0;
    cls = (unsigned char)TY_CLASS(t->type);
    switch (cls) {
    case 0xc:
    case 0xd:
    case 0xe:
        if (TY_SIZE(t->type) > 0x10)
            return 0;
        break;
    case 0xf:
        break;
    default:
        return 0;
    }
    u = FindUse(t, &useLeaf);
    if (u->kind != 0x12)
        return 0;
    found = WrnIsPackedBitfieldIntrin(u);
    v = u;
    while (v->dst != 0 && ((1 << v->dst->kind) & 6) && v->dst->sym->def != 0) {
        v = FindUse(v, 0);
        if (WrnIsPackedBitfieldIntrin(v))
            found = 1;
    }
    if (found && v->dst != 0 && v->dst->kind == 2) {
        SYM *d = v->dst->sym;
        SYM *ls = leaf->sym;
        if (d->base == ls->base && (d == ls ||
            (d->offset < ls->offset + ls->size && ls->offset < d->offset + d->size)))
            return 1;
    }
    return WrnIsMMIntrinProvidesDefOfArg(u, useLeaf) != 0;
}

