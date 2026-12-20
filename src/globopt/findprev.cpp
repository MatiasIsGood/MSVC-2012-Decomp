// Walk back over the tuples that pop a call's state without arguments, looking for the one that uses t.
class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    char pad[11];               // 0x0d
    Tuple *prev;                // 0x18
    char pad2[8];               // 0x1c
    void *field_24;             // 0x24
    char pad3[12];              // 0x28
    Tuple *dst;                 // 0x34
    static Tuple *FindUse(Tuple *t, Tuple **def);
};

struct tagSYM {
    char pad[0x18];
    void *field_18;
};

// @ 0x101b2f60 forced 0,6,7/1,2,3,4,5; spill t150
Tuple *GoptFindPrevTupNoArgPopState(Tuple *t, Tuple *cur)
{
    while (cur->opcode == 0x57a) {
        Tuple *dst = cur->dst;
        if (!dst)
            break;
        if (((1u << dst->kind) & 6) == 0)
            break;
        tagSYM *sym = (tagSYM *)dst->field_24;
        if (!sym->field_18)
            break;
        if (t != Tuple::FindUse(cur, 0))
            break;
        cur = cur->prev;
    }
    return cur;
}
