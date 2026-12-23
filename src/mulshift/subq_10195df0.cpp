// One more copy of a tuple that is used again: *pp is re-pointed at a fresh copy,
// *out gets the second copy.
class TupleType {
public:
    unsigned bits;
    TupleType() { }
    TupleType(const TupleType &other) { bits = other.bits; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};
class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char kind;                         // 8
    char field_9[0xf];
    Tuple *def;                                 // 18
};
class Tuple {
public:
    void *vtable;                               // 0
    Tuple *next;                                // 4
    int opcode;                                 // 8
    unsigned char kind;                         // c
    unsigned char flags;                        // d
    char field_e[2];
    TupleType type;                             // 10
    char field_14[0x10];
    tagSYM *sym;                                // 24
    char field_28[8];
    Tuple *src;                                 // 30
    Tuple *dst;                                 // 34
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                              void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeReg(unsigned long reg, TupleType type, tagSYM *a);
    static Tuple *MakeTmpVar(TupleType type);
};

int CanEnreg(const TupleType &type);
static __forceinline int In(unsigned kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
tagSYM *SymMakeTmpVar(TupleType type, int unused);

// @ 0x10195df0 open 96% frame: the original frame is 0x10, ours 0xc, so the address &src->type is kept in a local and reloaded through it; the MakeTmpVar cold block also stays inline in ours
void __fastcall MsCreateRealCopy(Tuple **pp, Tuple **out, int)
{
    Tuple *src = *pp;
    Tuple *def = src->sym->def;
    Tuple *a;
    Tuple *b;
    Tuple *c;
    Tuple *leaf;

    if (def->opcode == 0x510) {
        Tuple *dsrc = def->src;
        if (In(dsrc->kind, 6) && dsrc->sym->kind == 3 && dsrc->sym->def == 0
            && TupleType::EquivType(src->type, dsrc->type)) {
            *out = Tuple::MakeTmpUnary(0x510, src->type, dsrc, Tuple::InsertAfter, def)->dst;
            return;
        }
    }
    if (CanEnreg(src->type))
        leaf = Tuple::MakeReg(0x4fb, (*pp)->type, SymMakeTmpVar((*pp)->type, 0));
    else
        leaf = Tuple::MakeTmpVar((*pp)->type);
    a = Tuple::MakeUnary(0x510, (*pp)->type, leaf, *pp, Tuple::InsertAfter, def);
    b = Tuple::MakeTmpUnary(0x510, (*pp)->type, leaf, Tuple::InsertAfter, a);
    *pp = b->dst;
    c = Tuple::MakeTmpUnary(0x510, leaf->type, leaf, Tuple::InsertAfter, b);
    *out = c->dst;
}

