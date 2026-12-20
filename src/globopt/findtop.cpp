// Walk from a tuple's destination symbol to the top of its expression tree.
struct tagSYM {
    char pad_0[0xc];
    unsigned char kind;                          // +0xc
    char pad_d[0xb];
    void *field_18;                              // +0x18
    char pad_1c[8];
    tagSYM *field_24;                            // +0x24
};

// Testing the mask in a local before returning it keeps the full-width `and eax, 6`.
static __forceinline int IsSymRef(tagSYM *sym)
{
    int isRef = (1 << sym->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

class Tuple {
public:
    char pad_0[0xc];
    unsigned char kind;                          // +0xc
    char pad_d[0x27];
    tagSYM *dst;                                 // +0x34
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
};

// @ 0x1009bd00 exact
Tuple *__fastcall GoptFindTreeTop(Tuple *t)
{
    tagSYM *sym = t->dst;
    if (sym && IsSymRef(sym) && sym->field_24->field_18) {
        Tuple *use;
        // Re-read the field through t->dst rather than reuse sym: keeping the two loads
        // distinct gives the original's second load of field_24 for the call.
        Tuple *found = Tuple::FindUseSym(t, t->dst->field_24, &use);
        if (found)
            t = GoptFindTreeTop(found);
    }
    return t;
}
