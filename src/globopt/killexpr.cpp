// Killing the expressions that depend on a symbol.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagBV;
void SbvMinus(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
extern __declspec(thread) tagBV *tls_de08;
extern __declspec(thread) tagBV *tls_de0c;
extern __declspec(thread) unsigned tls_de4c;

struct tagSYM {
    char field_0[0xc];
    tagSYM *base, *next;
    char field_14[0x10];
    int size, offset;
    char field_2c[0x1c];
    tagBV *expressions;
    int field_4c;
    unsigned generation;
};

// @ 0x10055e90 forced 0,1,2,3,4,5,6,7,11,12/8,9,10; frame align on
void GoptKillExpr(tagSYM *sym, tagSYM *parent)
{
    if (sym->generation == tls_de4c)
        return;
    if (sym->expressions) {
        SbvMinus(tls_de08, sym->expressions);
        if (tls_de0c)
            SbvOr(tls_de0c, sym->expressions);
        sym->generation = tls_de4c;
    }
    _ReadWriteBarrier(); // Finish the generation update before loading the alias chain.
    tagSYM *base = sym->base;
    if (base == parent)
        return;
    for (tagSYM *s = base; s; s = s->next) {
        if (s == sym)
            continue;
        if (s->offset >= sym->size + sym->offset)
            continue;
        if (sym->offset >= s->size + s->offset)
            continue;
        GoptKillExpr(s, base);
    }
}
