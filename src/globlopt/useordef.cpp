// build: ltcg
// Searching a range of instructions for one that uses or defines a symbol.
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
    int type;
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

// The first instruction from t up to end that reads or writes the symbol of symTuple.
// @ 0x101a6330 forced 0,5,6,1,2,3,4,8,9,7
Tuple *LoptUseOrDefInRange(Tuple *t, Tuple *end, Tuple *symTuple)
{
    tagSYM *sym = symTuple->sym;
    Tuple *stop = end->next;
    for (Tuple *s = t; s != stop; s = s->next) {
        if (s->flags & 1) {
            if (Tuple::FindSrcSym(s, sym))
                return s;
            if (Tuple::FindDstSym(s, sym))
                return s;
        }
    }
    return 0;
}
