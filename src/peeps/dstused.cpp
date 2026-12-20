// build: ltcg
// Testing whether a destination is used in an address, SSA peepholes.
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[10];
    Tuple *prev;
    unsigned operandFlags;
    char field_20[4];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
};
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

// The original was linked knowing that FindSrcSym leaves edx alone (its own file: tuple/findsrcsym.cpp).
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// Whether the first use of what t defines, before the block ends, is inside an address.
// @ 0x100e8610 forced 0,3,4,1,2,5,7,8,6
int PpDstUsedInAddr(Tuple *t)
{
    tagSYM *sym = t->dst->sym;
    for (Tuple *p = t->next; p->flags & 1; p = p->next) {
        Tuple *use = Tuple::FindSrcSym(p, sym);
        if (use) {
            if (!(use->operandFlags & 0x80))
                break;
            return 1;
        }
    }
    return 0;
}
