struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[11];
    int lifetime;
    class Tuple *definition;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[7];
    unsigned field_14;
    Tuple *link;
    char field_1c[8];
    tagSYM *sym;
    char field_28[8];
    Tuple *src, *dst;
    static Tuple *FindUse(Tuple *, Tuple **);
    unsigned char get_isRefPtr();
};
class RefCounting {
    Tuple *IsBirthedByCall(Tuple *);
};

// @ 0x1008cf70 forced 0,1,2,3,10,11,12,13,14,16,4,15,5,6,7,8,9; speed off
Tuple *RefCounting::IsBirthedByCall(Tuple *leaf)
{
    do {
        Tuple *def = leaf->link;
        if (!def)
            return 0;
        if ((leaf->field_14 & 3) == 1)
            return 0;
        def = def->link;
        if (def->kind == 0xe) {
            Tuple *dst = def->dst;
            if (((1u << dst->kind) & 6) && dst->sym->definition) {
                Tuple *use = Tuple::FindUse(def, 0);
                if (use->opcode == 0x510)
                    dst = use->dst;
            }
            return dst->get_isRefPtr() ? def : 0;
        }
        if (def->opcode != 0x510)
            break;
        leaf = def->src;
        if (leaf->next)
            break;
    } while (!((1u << leaf->kind) & 0xe) || leaf->sym->kind == 2 || !leaf->sym->lifetime);
    return 0;
}
