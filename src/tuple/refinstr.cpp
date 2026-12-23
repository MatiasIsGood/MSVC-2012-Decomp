// Replacing a leaf in every instruction of a reference list.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

enum { TUPLE_IS_INSTR = 1 };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    char field_14[0x1c];
    Tuple *src, *dst;
    int field_38;
    Tuple *references;                  // the instructions whose operands belong to this one

    static int CmpLeafs(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *ReplaceRefInstrLeaf(Tuple *, Tuple *, Tuple *);
};

// @ 0x101e7950 exact
Tuple *Tuple::ReplaceRefInstrLeaf(Tuple *t, Tuple *old, Tuple *leaf)
{
    for (Tuple *ref = t->references; ref; ref = ref->next) {
        if (ref->flags & TUPLE_IS_INSTR) {
            Tuple *next;
            for (Tuple *src = ref->src; src; src = next) {
                next = src->next;
                if (!CmpLeafs(src, old)) {
                    TupleType type = src->type;
                    Tuple *replaced = ReplaceSrc(ref, src, leaf);
                    ChangeLeafType(replaced, type);
                }
            }
        }
    }
    ReplaceSrc(t, old, leaf);
    return leaf;
}
