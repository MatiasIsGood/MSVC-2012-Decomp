// The tuple a symbol's induction use depends on, if the use is of a copyable kind.
struct TupNode;

class Tuple {
public:
    void *vtable;                                  // 0
    Tuple *next;                                   // 4
    int opcode;                                    // 8
    unsigned char kind;                            // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned int type;                             // 0x10
    int field_14;
    int field_18;
    TupNode *node;                                 // 0x1c
    int field_20;
    void *sym;                                     // 0x24
};

struct TupNode {
    int field_0;                                   // 0
    int field_4;                                   // 4
    char pad_8[4];
    Tuple *tup;                                    // 0xc
};

struct tagSYM {
    char pad_0[0x1c];
    TupNode *node;                                 // 0x1c
};

// The mask of copyable kinds a tuple's opcode may have.
static __forceinline int CopyableKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1015b3d0 forced reg t152 eax; reg _t$1 esi
Tuple *__fastcall LoptTupConstK(tagSYM *a, tagSYM *b)
{
    Tuple *t = a->node->tup;
    if (CopyableKindMask(t) && t->sym == b)
        t = t->next;
    return t;
}
