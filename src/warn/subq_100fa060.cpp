// @ 0x100fa060 open 95% regalloc: leaf/t/found live ranges pick ebx for t instead of leaf, so one extra frame slot and the loop condition is hoisted differently
// ApparentlyLegalUseBeforeDef from warn.obj: C4700 false positive, the use is an
// and/or/xor feeding back into the same variable, directly or through single-def
// temps, or the mm intrinsic variant. Logic from the 2005 source of the same name.
struct SYM;

class Tuple {
public:
    char pad_0[8];
    unsigned opcode;    // 0x08
    unsigned char kind; // 0x0c
    char pad_d[0x17];
    SYM *sym;           // 0x24
    char pad_28[0xc];
    Tuple *dst;         // 0x34
};

struct SYM {
    char pad_0[0xc];
    void *base;   // 0x0c
    char pad_10[8];
    void *def;    // 0x18
    char pad_1c[8];
    int size;     // 0x24
    int offset;   // 0x28
};

struct LeafInfo {
    char pad_0[0x1c];
    unsigned char lflags; // 0x1c
};

Tuple *__fastcall FindUse(Tuple *cur, Tuple **scratch);
int __fastcall WrnIsMMIntrinApparentlyLegalUseBeforeDef(Tuple *t, Tuple *leaf);

int __fastcall ApparentlyLegalUseBeforeDef(Tuple *t, Tuple *leaf)
{
    SYM *ls;
    int found;
    Tuple *cur;
    Tuple *scratch;
    if (!(((LeafInfo *)leaf)->lflags & 0x80)) {
        ls = leaf->sym;
        found = (t->opcode == 0x531 || t->opcode == 0x532 || t->opcode == 0x533);
        cur = t;
        while (cur->dst != 0 && ((1 << cur->dst->kind) & 6) && cur->dst->sym->def != 0) {
            cur = FindUse(cur, &scratch);
            if (cur->opcode == 0x531 || cur->opcode == 0x532 || cur->opcode == 0x533)
                found = 1;
        }
        if (found && cur->dst != 0 && cur->dst->kind == 2) {
            SYM *d = cur->dst->sym;
            if (d->base == ls->base && (d == ls ||
                (d->offset < ls->offset + ls->size && ls->offset < d->offset + d->size)))
                return 1;
        }
        return WrnIsMMIntrinApparentlyLegalUseBeforeDef(t, leaf) != 0;
    }
    return 0;
}


