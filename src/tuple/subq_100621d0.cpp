// @ 0x100621d0 open 76% layout: loop rotation and block order of the profiled original differ; the two match paths are merged by our build
// Tuple::FindUseSym (tuple.obj): the first operand of t's list that shares
// storage with a symbol; *out gets the matching leaf. Same shape as the
// matched FindSrcSym.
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
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
};
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

Tuple *__fastcall Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **out)
{
    Tuple *leaf;
    int symOff = sym->offset;
    int symSize = sym->size;
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1) {
            for (leaf = t->src; leaf; leaf = leaf->next)
                if ((1 << leaf->kind) & 6) {
                    tagSYM *s = leaf->sym;
                    if (s == sym || (s->base == sym->base &&
                                     s->offset < symSize + symOff &&
                                     symOff < s->size + s->offset)) {
                        if (out)
                            *out = leaf;
                        return t;
                    }
                }
        } else if ((1 << t->kind) & 0xffe) {
            tagSYM *s = t->sym;
            if (s == sym || (s->base == sym->base &&
                             s->offset < symSize + symOff &&
                             symOff < s->size + s->offset)) {
                if (out)
                    *out = t;
                return t;
            }
        }
    }
    return 0;
}
