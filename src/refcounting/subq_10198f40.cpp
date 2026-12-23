// refcounting.obj: RefCounting::CopySdsuLeaf - copies the definition tree of an operand leaf into the list at
// `where` and returns the copy.

// @ 0x10198f40 open
struct tagSYMBOL;
struct tagBV;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;      // 0x08
    unsigned char field_9;    // 0x09
    unsigned char field_a;    // 0x0a
    unsigned char field_b;    // 0x0b
    tagSYM *root;            // 0x0c
    int field_10;            // 0x10
    int lifetime;            // 0x14
    class Tuple *definition; // 0x18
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
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    tagSYM *reg;
    tagSYM *field_2c;
    Tuple *src;
    Tuple *dst;
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static unsigned char QueryDefsLeaf(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
};

class RefCounting {
    static Tuple *CopySdsuLeaf(Tuple *, Tuple *, Tuple **);
};

Tuple *SduReplicateDeftree(Tuple *, Tuple *, Tuple **, Tuple **);
void SduMoveTreeAfter(Tuple *, Tuple *);

// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    return 1 << kind & kinds;
}

// Moves one replicated leaf's definition tree after `saved`; returns it, or 0 when the leaf is not a
// temporary operand with a definition.
static __forceinline Tuple *CopyOneLeaf(Tuple *leaf, Tuple *t, Tuple *saved)
{
    Tuple *op = leaf->src;
    if (op && In(op->kind, 6) && op->sym->definition) {
        Tuple *first, *last;
        Tuple *replica = SduReplicateDeftree(t, 0, &first, &last);
        if (In(replica->kind, 6) || replica->kind != 6) {
        } else if (In(replica->src->kind, 6) && replica->src->sym->kind == 3 && !replica->src->sym->definition) {
            Tuple::InsertListAfter(saved, first, last);
            saved = last;
        }
        return replica;
    }
    return 0;
}

Tuple *RefCounting::CopySdsuLeaf(Tuple *leaf, Tuple *t, Tuple **where)
{
    Tuple *saved = *where;
    if (In(leaf->kind, 0x60)) {
        Tuple *copy = CopyOneLeaf(leaf, t, saved);
        if (!copy) {
            copy = CopyOneLeaf(leaf->dst ? leaf : leaf, t, saved);
        }
        return copy ? copy : leaf;
    }
    if (!In(leaf->kind, 6))
        return leaf;
    if (!leaf->sym->definition)
        return leaf;
    return leaf;
}
