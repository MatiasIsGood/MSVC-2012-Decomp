enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

// Which leaves an unrolled copy of the body names the induction variable by, and their new names (lur.obj).
struct SymBase {
    unsigned char field_0[0x10];
    void *field_10;                 // 0x10
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char storage;          // 0x08
    unsigned char field_9;          // 0x09
    unsigned char field_a;          // 0x0a
    unsigned char field_b;
    SymBase *base;                  // 0x0c
    unsigned char field_10[0x28 - 0x10];
    int offset;                     // 0x28
    unsigned char field_2c[0x44 - 0x2c];
    unsigned char field_44;         // 0x44
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 2 a symbol, 5 and 6 memory through a base, 7 a constant
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *udLink;                  // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    union { __int64 ival; unsigned align; };    // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long offset;                    // 0x38
    unsigned char field_3c;         // 0x3c

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned align, unsigned char flag);
    static Tuple *ReplaceSrc(Tuple *instr, Tuple *old, Tuple *with);
    static void InsertBefore(Tuple *where, Tuple *t);
};

extern int NoCodeGenPass;
void assert(const wchar_t *file, int line);
Tuple *LurGenBinary(unsigned long opcode, Tuple *dst, Tuple *a, Tuple *b, Tuple *where);
Tuple *LurInsertIntermediateIv(Tuple *instr, Tuple *iv, Tuple *src, __int64 delta);
int LurSymsEqual(tagSYM *a, tagSYM *b);

// Whether the symbol may live in a register.
static __forceinline int IsRegisterSymbol(tagSYM *sym)
{
    if (sym->base->field_10)
        return 0;
    if (sym->storage == 4 || sym->storage == 5 || sym->storage == 3 || sym->storage == 6)
        return !(sym->field_9 & 2) || !(sym->field_a & 0x80);
    return 0;
}

static __forceinline int IsRegisterLeaf(Tuple *t)
{
    if (NoCodeGenPass)
        return t->kind == 1 || (t->kind == 2 && (t->sym->field_44 & 4));
    return t->kind == 1 || (t->kind == 2 && IsRegisterSymbol(t->sym));
}

// Whether the increment t adds a positive constant to a leaf with a known definition.
// @ 0x10089d70 open 83%
int LurAdmissibleConstIvInc(Tuple *t)
{
    Tuple *a = t->src;
    Tuple *b = a->next;
    if ((IsRegisterLeaf(b) || b->kind == 2) && b->udLink && a->kind == 7 && a->ival > 0)
        return 1;
    if ((IsRegisterLeaf(a) || a->kind == 2) && b->kind == 7 && a->udLink && b->ival > 0)
        return 1;
    return 0;
}

// Puts iv + n * stride in the place of every source of t that is iv; the last instruction made, or 0.
// @ 0x1008a9f0 open 94%
Tuple *LurRenameInstr(Tuple *t, Tuple *iv, int n, __int64 stride)
{
    tagSYM *sym = iv->sym;
    Tuple *result = 0;
    Tuple *next;
    for (Tuple *s = t->src; s; s = next) {
        next = s->next;
        if (s->kind == 6 || s->kind == 5) {
            if (LurSymsEqual(s->src->sym, sym)) {
                if (result)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\lur.c", 0x271e);
                result = LurInsertIntermediateIv(t, iv, s, n * stride);
                break;
            }
        } else if (IsRegisterLeaf(s) || s->kind == 2) {
            if (s->sym->base == sym->base && s->sym->offset == sym->offset)
                result = LurInsertIntermediateIv(t, iv, s, n * stride);
        }
    }
    return result;
}

// Puts iv + delta, calculated before instr, in the place of its source src (or of the base of the memory src).
// @ 0x1008ab40 open 88%
Tuple *LurInsertIntermediateIv(Tuple *instr, Tuple *iv, Tuple *src, __int64 delta)
{
    TupleType type = src->kind == 6 || src->kind == 5 ? src->src->type : src->type;
    if (!iv->type.IsCompatibleWith(type)) {
        Tuple *convert = Tuple::MakeTmpUnary(0x514, type, Tuple::Copy(iv, MEMPOOL_DEFAULT), Tuple::InsertBefore, instr);
        convert->line = instr->line;
        iv = convert->dst;
        type = iv->type;
    }
    Tuple *sum;
    if (delta >= 0)
        sum = LurGenBinary(0x52c, 0, Tuple::Copy(iv, MEMPOOL_DEFAULT), Tuple::MakeIntConst(type, delta), instr);
    else
        sum = LurGenBinary(0x52d, 0, Tuple::Copy(iv, MEMPOOL_DEFAULT), Tuple::MakeIntConst(type, -delta), instr);
    sum->line = instr->line;
    if (src->kind == 6 || src->kind == 5)
        Tuple::ReplaceSrc(instr, src, Tuple::MakeIndir(0x4fe, src->type, 0, src->offset,
                                                       Tuple::Copy(sum->dst, MEMPOOL_DEFAULT), 0, src->align,
                                                       src->field_3c));
    else
        Tuple::ReplaceSrc(instr, src, Tuple::Copy(sum->dst, MEMPOOL_DEFAULT));
    return sum;
}
