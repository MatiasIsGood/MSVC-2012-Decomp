// Number definition operands and remember their numbers in the symbol's
// sparse vector. The optional second vector collects flagged definitions.
struct tagSBV {
    unsigned base;
    unsigned low;
    unsigned high;
    tagSBV *next;
};
struct tagBV {
    tagSBV *head;
};
struct DefInfo {
    tagBV *defs;
};
struct tagSYM {
    char pad_0[9];
    unsigned char flags;
    char pad_a;
    unsigned char flags_b;
    char pad_c[0x2c];
    DefInfo *info;
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[0xa];
    unsigned defNumber;
    char pad_1c[8];
    tagSYM *sym;
    char pad_28[0xc];
    Tuple *dst;
};
extern __declspec(thread) tagBV *tls_ec8c;
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];
tagSBV *__fastcall SbvAlloc(tagBV *);

static __forceinline void AddDefinition(tagBV *bv, unsigned index)
{
    unsigned base = index & ~63u;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node && node->base < base) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->base != base) {
        node = SbvAlloc(bv);
        node->base = base;
        node->next = *link;
        *link = node;
    }
    unsigned bit = index & 63;
    node->low |= (unsigned)BIT_masks[bit];
    node->high |= g_100013b4[bit * 2];
}

// @ 0x10052430 open 78% regalloc: sparse insertion cursors and bit masks share the frame
unsigned __fastcall EnumerateDefinitions(Tuple *t, unsigned next)
{
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *d = t->dst; d; d = d->next) {
            if (d->kind == 2 && (d->sym->flags & 8)) {
                d->defNumber = next;
                AddDefinition(d->sym->info->defs, next);
                if (d->sym->flags_b & 0x20)
                    AddDefinition(tls_ec8c, next);
                ++next;
            } else {
                d->defNumber = 0;
            }
        }
    }
    return next;
}
