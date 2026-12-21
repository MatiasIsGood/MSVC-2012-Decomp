// build: ltcg
// Choose a wider, register-eligible member of a symbol's equivalence
// class. The member must start at exactly the source displacement.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &t) : bits(t.bits) {}
    int GetIndex() const;
    static bool EquivType(const TupleType &, const TupleType &);
    unsigned BaseType() const { return (bits >> 12) & 31; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    tagSYM *root;
    tagSYM *nextEquiv;
    char field_14[0x10];
    int size, offset;
    char field_2c[0x14];
    int field_40;
};

extern const int g_10002820[];
extern const TupleType g_103e793c, g_103e7940, g_103e7944, g_103e7948;
unsigned char TyMdCanEnReg(TupleType);

// This equality test leaves both argument registers intact in the linked build.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

static __forceinline bool SmallVector(const TupleType &type, unsigned base)
{
    return type.BaseType() == base && type.Size() <= 16;
}

static __forceinline bool Ordinary(const TupleType &type)
{
    return type.BaseType() != 5 && type.BaseType() != 15 &&
        type.bits != g_103e793c.bits && type.bits != g_103e7940.bits && type.bits != g_103e7944.bits &&
        !SmallVector(type, 12) && !SmallVector(type, 13) && !SmallVector(type, 14);
}

static __forceinline bool Compatible(const TupleType &from, const TupleType &to)
{
    if (!TupleType::EquivType(to, g_103e793c) && !TupleType::EquivType(to, g_103e7940) &&
        !TupleType::EquivType(to, g_103e7944) && !SmallVector(to, 12) &&
        !SmallVector(to, 13) && !SmallVector(to, 14))
        return false;
    unsigned fromBase = from.BaseType();
    unsigned toBase = to.BaseType();
    if (toBase == fromBase)
        return true;
    if ((TupleType::EquivType(to, g_103e7940) || SmallVector(to, 13)) &&
        (TupleType::EquivType(from, g_103e793c) || SmallVector(from, 12)))
        return true;
    return (to.bits == g_103e7948.bits || to.bits == g_103e7940.bits) && fromBase == 5;
}

// @ 0x100cc340 open 83% regalloc: the best member spills to the frame across the type checks
tagSYM *FindMapSym(tagSYM *sym, tagSYM *head)
{
    tagSYM *best = 0;
    int ordinary = sym->size < 8 && Ordinary(sym->type);
    int small = sym->size <= 8;
    if (!ordinary && !small)
        return best;
    if (sym->size >= head->size && sym->kind != 3)
        return best;
    if (!head->field_40) {
        for (tagSYM *p = head; p; p = p->nextEquiv) {
            if (p == sym)
                continue;
            int index = p->type.GetIndex();
            if (TyMdCanEnReg(p->type) != 1 && !g_10002820[index])
                continue;
            if (!(ordinary && Ordinary(p->type)) && !(small && Compatible(sym->type, p->type)))
                continue;
            if (p->offset <= sym->offset && p->offset + p->size >= sym->offset + sym->size &&
                p->offset == sym->offset && p->size > sym->size &&
                (!best || p->size > best->size))
                best = p;
        }
    }
    return best;
}
