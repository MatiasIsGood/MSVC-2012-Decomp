// build: /O2
// Whether a value found by copy propagation may replace a source operand (globopt.obj). Returns the operand to
// put there, adjusted to the operand's place in the symbol (or shifted, for a constant), or 0.

class Tuple;
struct tagSYM;
struct tagBV;
enum tagMEMPOOL { Mempool_0 = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int GetIndex() const;
    int CanEnreg() const;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    void *field_4;                                  // 0x04
    char field_8[0x2c];
    unsigned char field_34;                         // 0x34
    char field_35[0xa];
    unsigned char field_3f;                         // 0x3f: bits 1..3 a class
    __forceinline int Class3f() const { return (field_3f >> 1) & 7; }
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08: 3: a temporary
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *root;                                   // 0x0c
    tagSYM *nextEquiv;                              // 0x10
    int field_14;
    Tuple *definition;                              // 0x18
    struct tagHSHENTRY *value;                      // 0x1c
    unsigned long number;                           // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char field_2c[0xe];
    unsigned short flag_3a_0 : 1;                   // 0x3a
    unsigned short flag_3a_1 : 1;
    unsigned short flag_3a_2 : 5;
    unsigned short flag_3a_7 : 1;
    char field_3c[0xc];
    tagBV *conflicts;                               // 0x48
    char field_4c[0x10];
    int field_5c;                                   // 0x5c
};

struct tagHSHENTRY {
    void *field_0;
    int opcode;                                     // 0x04
};

struct tagHASHENTRY {
    char field_0[0x10];
    tagSYM *sym;                                    // 0x10
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {                                         // 0x24
        tagSYM *sym;                                //   operands
        unsigned short intrinsic;
        struct {                                    //   instructions
            unsigned char pendingFolds;
            unsigned char cseState;
        };
    };
    union {                                         // 0x28
        __int64 value;                              //   constants (kind 7)
        tagSYM *reg;                                //   registers
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[4];
    unsigned char field_3c;                         // 0x3c

    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
};

struct tagINTRINSIC {
    char field_0[0x48];
    unsigned short number;                          // 0x48
};

struct CanCopyTls {
    char pad_0[0xde08];
    tagBV *available;                               // 0xde08
    char pad_de0c[0x4f];
    unsigned char field_de5b;                       // 0xde5b
    char pad_de5c[3];
    unsigned char inLoopOpt;                        // 0xde5f
    char pad_de60[0xe2a4 - 0xde60];
    tagBV *busy;                                    // 0xe2a4
    char pad_e2a8[0x1073c - 0xe2a8];
    int probeKind;                                  // 0x1073c
    char pad_10740[0x123f4 - 0x10740];
    int wvmMode;                                    // 0x123f4
};
extern __declspec(thread) CanCopyTls tls_0;

extern const unsigned __int64 BIT_masks[];
extern int g_10002820[];                            // per type index: whether it can live in a register

unsigned char __fastcall LoptIsInductionVariableSym(tagSYM *sym);
unsigned char __fastcall LoptCantCopyPropVariable(Tuple *t);
unsigned char __fastcall TyMdCanEnReg(TupleType type);
tagSBV *__fastcall SbvGetNode(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
unsigned char __fastcall GoptIsRedundantStore(Tuple *a, Tuple *b);
unsigned long __fastcall HshGetAssertionOpcode(unsigned char condition);
void __cdecl HshMakeSrcList(unsigned int count, ...);
unsigned int __fastcall HshGetKey(unsigned long op, TupleType type);
tagHASHENTRY *__fastcall HshFindEntry(unsigned int key, unsigned long op, TupleType type);
int __fastcall GoptDetermineCondition(tagBV *available, tagSYM *cond);
void __fastcall GoptChangeSDSUtoSDMU(tagSYM *sym);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

// The operand kinds that name a symbol (1, 2).
static __forceinline int IsSymRef(Tuple *t)
{
    int isRef = (1 << t->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

static __forceinline int IsFloatType(TupleType type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

static __forceinline int IsScalarType(TupleType type)
{
    return ((1 << type.BaseType()) & 0x1e) || type.BaseType() == 6 || type.BaseType() == 7;
}

static __forceinline int IsInductionLeaf(Tuple *t)
{
    return IsSymRef(t) && LoptIsInductionVariableSym(t->sym);
}

// The symbol's storage is of the front end's class 1 and has no field_4.
static __forceinline int IsClass1Symbol(tagSYM *sym)
{
    return sym->root->symbol && sym->root->symbol->field_34 == 1 && sym->root->symbol->Class3f() == 1 &&
           !sym->root->symbol->field_4;
}

// Whether one of the instruction's sources already is this value.
static __forceinline int UsesValue(Tuple *instr, Tuple *val)
{
    for (Tuple *s = instr->src; s; s = s->next)
        if (!Tuple::CmpLeafs(s, val))
            return 1;
    return 0;
}

static __forceinline int StartsInside(tagSYM *a, tagSYM *b)
{
    return a->offset < b->offset + b->size && b->offset < a->offset + a->size;
}

// Whether a symbol overlapping this one conflicts with the value's symbol.
static __forceinline int ConflictsWithAny(tagSYM *sym, tagSYM *valSym)
{
    for (tagSYM *p = sym->root; p; p = p->nextEquiv) {
        if (p == sym || StartsInside(p, sym) || StartsInside(sym, p)) {
            if (p->conflicts && SbvTestBit(p->conflicts, valSym->number))
                return 1;
        }
    }
    return 0;
}

static __forceinline int CanEnregInline(const TupleType &type)
{
    int index = type.GetIndex();
    if (TyMdCanEnReg(type) == 1)
        return 1;
    return g_10002820[index];
}

static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetNode(bv, bit);
    return node && (BIT_masks[bit & 63] & node->bits) != 0;
}

// Replacing a temporary by another temporary: whether the value's symbol allows it here.
static __forceinline int TempValueAllowed(Tuple *src, tagSYM *sym, tagSYM *s, Tuple *val, tagSYM *valSym)
{
    if (tls_0.wvmMode) {
        Tuple *def = valSym->definition;
        if (def && def->kind == 0x12) {
            unsigned short number = ((tagINTRINSIC *)def)->number;
            if (number == 0xba5 || number == 0xba6)
                return 0;
        }
    }
    if (tls_0.field_de5b && IsSymRef(src) && src->sym->storage == 3) {
        if (!src->sym->flag_3a_0 && !src->sym->flag_3a_7 && !((src->sym->field_b ^ valSym->field_b) & 4))
            return 1;
    }
    if (tls_0.field_de5b && IsSymRef(src) && IsClass1Symbol(src->sym)) {
        if (!(IsSymRef(val) && valSym->definition) && CanEnregInline(val->type) && tls_0.busy &&
            !TestBit(tls_0.busy, val->sym->number) && !ConflictsWithAny(sym, valSym))
            return 1;
    }
    if (valSym->flag_3a_0 && sym->offset - s->offset > 0)
        return 0;
    if (valSym->flag_3a_0 || valSym->flag_3a_1 || valSym->flag_3a_7) {
        if (!sym->conflicts || !SbvTestBit(sym->conflicts, valSym->number))
            return 1;
    }
    if (src->kind == 6 && src->type.CanEnreg())
        return 1;
    if (sym->value && sym->value->opcode == 0x512)
        return 1;
    return 0;
}

// The same for a conditional branch: the condition the new operands would test has to be decided already.
static __forceinline int BranchValueAllowed(Tuple *instr, Tuple *src, Tuple *val)
{
    if (UsesValue(instr, val))
        return 1;
    if (src->operandFlags & 0x80)
        return 0;

    Tuple *left;
    Tuple *right;
    if (src == instr->src) {
        right = instr->src->next;
        left = val;
    } else {
        left = instr->src;
        right = val;
    }
    Tuple *out;
    Tuple *use = Tuple::FindUseSym(instr, instr->dst->sym, &out);
    unsigned char condition = use->kind == 0x10 ? use->field_3c : (unsigned char)(use->condition & 0x1f);
    unsigned long op = HshGetAssertionOpcode(condition);
    TupleType type = instr->type;
    HshMakeSrcList(2, left, right);
    unsigned int key = HshGetKey(op, type);
    tagHASHENTRY *entry = HshFindEntry(key, op, type);
    if (!entry || !entry->sym)
        return 0;
    int decided = GoptDetermineCondition(tls_0.available, entry->sym);
    if (decided <= 0 || decided > 2)
        return 0;
    return 1;
}

// @ 0x1010f280 open 79% layout: profile block order and its copied return paths (ours is 333 bytes shorter), registers, stack slots. Built /O2: the original is compiled for speed.
Tuple *__fastcall GoptCanCopyValue(Tuple *instr, Tuple *src, tagSYM *sym, tagSYM *s, Tuple *val)
{
    int alreadyUsed = 1;                            // the instruction has this value as a source already
    int asIs = 0;                                   // no need to compare the value with the operand

    if (instr->opcode != 0x53d || !UsesValue(instr, val)) {
        if (tls_0.inLoopOpt) {
            if (IsSymRef(val) && IsInductionLeaf(val) && LoptCantCopyPropVariable(src))
                return 0;
            if (IsSymRef(val)) {
                tagSYM *valSym = val->sym;
                if (LoptIsInductionVariableSym(valSym) && !valSym->field_5c)
                    return 0;
            }
        }
        if (tls_0.probeKind == 1 && instr->kind == 0xe && src == instr->src && val->kind == 4)
            return 0;
        if (IsFloatType(src->type) && ((1 << val->kind) & 0x180))
            return 0;
        if (IsSymRef(src) && src->sym->storage == 3 && !IsFloatType(src->type)) {
            asIs = 1;
        } else {
            if (instr->opcode == 0x510 && IsFloatType(instr->type)) {
                if (ItfPartialInterf(instr->dst, val))
                    return 0;
            }
            if (instr->opcode == 0x510 && !IsFloatType(instr->type) &&
                (!Tuple::CmpLeafs(instr->dst, val) || GoptIsRedundantStore(instr, val))) {
                asIs = 1;
            } else {
                if (IsSymRef(val)) {
                    tagSYM *valSym = val->sym;
                    if (valSym->storage == 3 && !TempValueAllowed(src, sym, s, val, valSym)) {
                        if (instr->opcode != 0x53d || !BranchValueAllowed(instr, src, val))
                            return 0;
                    }
                }
                alreadyUsed = 0;
            }
        }
    }

    if (!asIs) {
        if ((1 << val->kind) & 0x60) {
            if (!IsFloatType(val->type) || !IsFloatType(src->type) || (src->operandFlags & 0x80) ||
                (unsigned short)src->type.Size() != (unsigned short)val->type.Size())
                return 0;
        }
        if (!alreadyUsed && IsSymRef(val) && val->sym->storage == 7 && sym->storage != 7 && !IsClass1Symbol(sym))
            return 0;

        if (val->type.bits != src->type.bits) {
            if (!IsScalarType(val->type) || !IsScalarType(src->type) || val->type.Size() < src->type.Size())
                return 0;
        }
        if (src->operandFlags & 0x80) {
            if (((1 << val->kind) & 0x180) || val->kind == 4)
                return 0;
        }
        if (val->kind == 7) {
            if (src->type.BaseType() == 5 && (unsigned short)val->type.Size() > 4)
                return 0;
            if (IsFloatType(src->type))
                return 0;
        }
        if (instr->cseState == 2 && ((1 << val->kind) & 0x180)) {
            Tuple *first = val->src;
            if (((1 << first->kind) & 0x180) || ((1 << first->next->kind) & 0x180))
                return 0;
        }
    }

    if (IsSymRef(val) && val->sym->definition) {
        if (val->reg && val->kind == 1 && val->reg->storage == 1)
            return 0;
        GoptChangeSDSUtoSDMU(val->sym);
    }
    if (val->operandFlags & 0x40)
        val = Tuple::Copy(val, Mempool_0);

    if (IsSymRef(val)) {
        if (!val->sym->flag_3a_0)
            val->sym = SymMakeEquiv(val->sym, sym->type, sym->size, sym->offset - s->offset);
        if (IsSymRef(val)) {
            tagSYM *newSym = val->sym;
            if (newSym->storage == 3 && IsSymRef(src) && src->sym->storage == 3 && (src->sym->field_b & 4))
                newSym->field_b |= 4;
        }
    } else if (val->kind == 7) {
        int offset = sym->offset - s->offset;
        if (offset) {
            if (sym->type.BaseType() == 1)
                val->value >>= offset * 8;
            else
                val->value = (unsigned __int64)val->value >> (offset * 8);
        }
    } else if (((1 << val->kind) & 0x18) && (unsigned short)src->type.Size() != (unsigned short)val->type.Size()) {
        Tuple::Free(val);
        val = 0;
    }
    return val;
}
