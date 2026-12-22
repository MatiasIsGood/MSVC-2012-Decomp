// Whether copy propagation can rewrite an expression that has a single use.
struct tagSYM {
    char field_0[0x18];
    void *field_18;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    char pad_10[0x14];
    union { unsigned char field_24; tagSYM *sym; };
    char pad_28[8];
    Tuple *src;                                         // 0x30
};

// @ 0x10196680 forced 0,2,10,11,3,4,5,6,12,14,15,7,8,9,13,1
unsigned char __fastcall GoptSingleUseCopyPropOptimizeExprOk(Tuple *t, tagSYM *sym)
{
    if (t->field_24 != 0)
        return 0;
    for (Tuple *s = t->src; s; s = s->next) {
        if ((1 << s->kind) & 6 && s->sym->field_18) {
            if (!GoptSingleUseCopyPropOptimizeExprOk((Tuple *)s->sym->field_18, sym))
                return 0;
        } else if ((1 << s->kind) & 6 && s->sym != sym) {
            return 0;
        }
    }
    return 1;
}
