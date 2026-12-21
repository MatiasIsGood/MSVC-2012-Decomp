// Fold a definition into the source or address operands of an instruction.
enum tagMEMPOOL { DefaultPool = 0 };
enum TyBaseType { IntegerType = 1 };
enum TyFEAlign { DefaultAlign = 0xfff };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &t) : bits(t.bits) {}
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
    unsigned base() const { return (bits >> 12) & 31; }
    void setInteger(unsigned short n) { Init(IntegerType, n, DefaultAlign); }
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x1f];
    long offset;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[8];
    union {
        unsigned flags;
        struct { unsigned scale : 4; };
    };
    int field_20;
    tagSYM *sym;
    union {
        __int64 value;
        struct { int field_28; tagSYM *indirectSym; };
    };
    Tuple *src;
    Tuple *dst;
    long offset;

    static Tuple *FindMemRef(Tuple *, Tuple *, Tuple **);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
};

extern const unsigned long SymExtractOpcode[];
unsigned long MapOpcode(unsigned long);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

static __forceinline void attachAddressPart(Tuple *instr, Tuple *&slot, Tuple *part)
{
    slot = Tuple::Copy(part, DefaultPool);
    slot->flags |= 0x80;
    slot->flags &= ~0x40;
    Tuple::AppendSrc(instr, slot);
}

// @ 0x100990f0 open 93% layout: address components, constant replacement and integer type conversion are placed differently
void NColMdFoldDef(Tuple *instr, Tuple *appear, Tuple *def)
{
    if (def->opcode == 0x114) {
        Tuple *source = def->src;
        Tuple *owner;
        Tuple *ref = Tuple::FindMemRef(instr, appear, &owner);
        appear->flags &= ~0x80;
        Tuple::RemoveSrc(instr, appear);
        if (source->src) {
            if (ref->src == appear) {
                attachAddressPart(instr, ref->src, source->src);
            } else {
                if (ref->scale)
                    ref->offset += (1U << ref->scale) * source->offset - source->offset;
                attachAddressPart(instr, ref->dst, source->src);
            }
            Tuple::Volatilize(instr, 0);
        } else if (ref->src == appear) {
            ref->src = 0;
        }
        if (source->dst) {
            if (ref->dst && ref->dst != appear)
                ref->src = ref->dst;
            attachAddressPart(instr, ref->dst, source->dst);
            ref->scale = source->scale;
            Tuple::Volatilize(instr, 0);
        }
        ref->offset += (unsigned long)source->offset;
        if (source->indirectSym)
            ref->indirectSym = source->indirectSym;
        unsigned long op;
        if (ref->src)
            op = ref->dst ? 0x4ff : 0x4fe;
        else if (ref->indirectSym && (ref->indirectSym->kind == 4 || ref->indirectSym->kind == 3 ||
                                      ref->indirectSym->kind == 5 || ref->indirectSym->kind == 6))
            op = 0x500;
        else
            op = 0x501;
        ref->opcode = MapOpcode(op);
        return;
    }

    Tuple *source = def->src;
    if (source->kind == 7 || ((1U << (source->kind & 31)) & 0x18)) {
        if (appear->flags & 0x80) {
            Tuple *ref = instr->src;
            while (ref && ref->kind != 6)
                ref = ref->next;
            if (!ref)
                ref = instr->dst;
            tagSYM *sym = source->sym;
            TupleType type = ref->type;
            tagSYM *equiv = SymMakeEquiv(sym, type, type.size(), ref->offset);
            Tuple *replacement = Tuple::MakeSym(SymExtractOpcode[sym->kind], type, equiv);
            if (ref->flags & 0x100)
                replacement->flags |= 0x100;
            if (ref == instr->dst)
                Tuple::ReplaceDst(instr, ref, replacement);
            else
                Tuple::ReplaceSrc(instr, ref, replacement);
        } else {
            if (appear->type.base() == 6 || appear->type.base() == 7) {
                TupleType type;
                type.setInteger(appear->type.size());
                appear->type = type;
            }
            Tuple *replacement = source->kind == 7
                ? Tuple::MakeIntConst(appear->type, source->value)
                : Tuple::Copy(source, DefaultPool);
            Tuple::ReplaceSrcMemOpt(instr, appear, replacement);
        }
    } else {
        long offset = appear->sym->offset;
        TupleType type = appear->type;
        Tuple *replacement = Tuple::ReplaceSrcMemOpt(instr, appear, source);
        if (replacement->type.size() != type.size()) {
            replacement->type = type;
            if (replacement->kind == 2)
                replacement->sym = SymMakeEquiv(replacement->sym, type, type.size(), offset);
            else
                replacement->offset += (unsigned long)offset;
        }
    }
}
