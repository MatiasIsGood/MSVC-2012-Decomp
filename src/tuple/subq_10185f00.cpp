// @ 0x10185f00 open 91%
// tuple.obj: Tuple::ListUsesRegInternal - walks a tuple list (following labels
// and branch targets) looking for a use of a physical register in src or dst.

struct tagSYM {
    char field_0[0x20];
    unsigned number;               // 0x20
    char field_24[0x13];
    void *field_37;                // 0x37: the list the symbol points at
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;
    unsigned char condition;
    int type;                      // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    void *block;                   // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    tagSYM *field_24;              // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    int field_3c;                  // 0x3c

    static int ListUsesRegInternal(Tuple *list, tagSYM *reg);
    static int HasBranchLabel(Tuple *t);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
};

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

extern __declspec(thread) unsigned tls_11508;

int Tuple::ListUsesRegInternal(Tuple *list, tagSYM *reg)
{
    Tuple *t = list;
    while (t) {
        unsigned char kind = t->kind;
        if (kind == 0x18)
            return 0;
        if (t->flags & 1) {
            if (FindSrcRegInterf(t, reg))
                return 0;
            if (FindDstRegInterf(t, reg))
                return 0;
            return 1;
        }
        if (kind == 0xf)
            return 0;
        if (kind == 0x11) {
            if (!HasBranchLabel(t))
                return 1;
            if (t->field_3c != 0 && t->opcode != 0x54d &&
                (t->opcode <= 0x5bb || !IsBranchOpcode(t->opcode))) {
                t = (Tuple *)t->src->field_24->field_37;
                continue;
            }
            if (ListUsesRegInternal((Tuple *)t->src->field_24->field_37, reg))
                return 1;
        } else if (kind == 0x1a) {
            if (t->field_3c == tls_11508)
                return 1;
            t->field_3c = tls_11508;
            t = (Tuple *)t->src->field_24->field_37;
            continue;
        }
        t = t->next;
    }
    return 1;
}
