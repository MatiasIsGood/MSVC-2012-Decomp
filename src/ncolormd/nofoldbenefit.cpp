// What a use costs when the definition of a spilled candidate is put into the instruction itself: extra bytes of code,
// or NoFold when it cannot be done. The definition is an address computation, a constant, an address or a load.
// build: ltcg /GS
#include "tuple.h"

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    tagSYM *base; // the symbol whose storage this one shares
    char field_10[0x14];
    int size;
    int offset;
    char field_2c[4];
    unsigned char alignment;
};
struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;
};
struct Module {
    char field_0[0x398];
    unsigned flags;
};

struct CompilerState {
    char pad_8[0x848];
    Module *module;                       // 0x850
    char pad_854[0xdccc - 0x854];
    tagFUNC *func;                        // 0xdccc
    char pad_dcd0[0x38];
    int favorSpeed;                       // 0xdd08
    char pad_dd0c[0x1073c - 0xdd0c];
    int field_1073c;
};
struct ThreadBlock {
    int field_0[2];
    CompilerState state;
};
__declspec(thread) ThreadBlock tls_0;

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

union tagYMMVALTYPE {
    unsigned __int64 lanes[4];
};
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);
int MscIsVectorZero(tagYMMVALTYPE, int);
int NColMdCanReplaceCandWithMemWithAlignment(Tuple *, tagSYM *, int);
Tuple *NColInstrContainsImmed(Tuple *, Tuple *);
unsigned __fastcall MdmOprEncodeCost(Tuple *);

enum { NoFold = 0x7fffffff };

// The base type and the size, read in place: with a profile the member functions of the class would be called.
static __forceinline unsigned BaseTypeOf(const TupleType &type)
{
    return (type.bits >> 12) & 0x1f;
}

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

// The value of an integer constant (kind 7).
static __forceinline const __int64 &ValueOf(Tuple *constant)
{
    return *(const __int64 *)&constant->field_28;
}

// The option through the address of the state, as a checked accessor gives it: the original adds the 8 first.
static __forceinline int FavorSpeed()
{
    CompilerState *state = &tls_0.state;
    __assume(state != 0);
    return state->favorSpeed;
}

// The bit of the operand's kind when the set has it, else 0. (`return mask` alone tests without the `and`.)
static __forceinline unsigned KindMask(unsigned char kind, unsigned set)
{
    unsigned mask = (1u << kind) & set;
    return mask ? mask : 0;
}

// Tests that stand in several places. They are macros because the profile has numbers of its own for each place.
#define IS_CANDIDATE(reg) ((reg)->sym->base == candidate)
// The range tests read the field in place: of a named local the compiler makes one unsigned compare.
#define FITS_BYTE(value) ((value) >= -0x80 && (value) <= 0x7f)
#define FITS_LONG(value) ((value) <= 0x7fffffff && (value) >= -0x80000000LL)
#define SIZE(type) ((unsigned short)(type).bits & 0xfff)
#define SCALE(op) ((op)->operandFlags & 0xf)
// A vector of at most 16 bytes.
#define IS_VECTOR_TYPE(type)                                                                                          \
    (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||                              \
     TupleType::EquivType(type, g_103e7368) || (BaseTypeOf(type) == 12 && SizeOf(type) <= 16) ||                      \
     (BaseTypeOf(type) == 13 && SizeOf(type) <= 16) || (BaseTypeOf(type) == 14 && SizeOf(type) <= 16))

// Four callees with bodies, for the link: which registers they leave alone and which arguments they do not use.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base &&
                             (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned different = a.bits ^ b.bits;
    return ((different & 0xfff) | (different >> 12)) == 0;
}

// Stands in for src/ncolormd/canreplacewithimmed.cpp: the lists of opcodes are left out.
__declspec(noinline) int __fastcall NColCanReplaceCandWithImmed(Tuple *t, tagSYM *candidate)
{
    for (Tuple *s = t->src; s; s = s->next)
        if (s->kind == KIND_REG && IS_CANDIDATE(s) && (s->operandFlags & 0x80))
            return 0;
    return 1;
}

// As in src/ncolor/replacewithmem.cpp.
__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!IS_VECTOR_TYPE(t->src->type) || !IS_VECTOR_TYPE(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return SIZE(t->type) < 16;
    default:
        return 0;
    }
}

// @ 0x100cb140 open 88% regalloc: the constant zero gets a register, def->src is not read again for the sum, and the number of terms less one is folded into the four results
int NColMdNoFoldBenefit(Tuple *t, Tuple *def, tagSYM *candidate, unsigned char extra)
{
    if (def->opcode == 0x114) {
        // An address computation goes into the memory operand that uses the candidate as base or index: at most two
        // registers, one scale, one symbol and a signed 32-bit offset.
        for (Tuple *s = t->src; s; s = s->next)
            if (s->kind == KIND_REG && IS_CANDIDATE(s) && !(s->operandFlags & 0x80))
                return NoFold;
        Tuple *mem;
        for (mem = t->src; mem; mem = mem->next)
            if ((mem->kind == 6 || mem->kind == 5) &&
                ((mem->src && IS_CANDIDATE(mem->src)) || (mem->dst && IS_CANDIDATE(mem->dst))))
                break;
        if (!mem)
            mem = t->dst;

        int uses = 0;
        if (mem->src && IS_CANDIDATE(mem->src))
            uses++;
        if (mem->dst && IS_CANDIDATE(mem->dst))
            uses++;
        Tuple *address = def->src;
        if (uses > 1 && (SCALE(address) || address->indirectSym))
            return NoFold;

        int terms = address->src != 0;
        if (address->dst)
            terms++;
        if (address->opcode == 0x500)
            terms++;
        int others = 0; // the registers and the symbol the memory operand keeps
        if (mem->src) {
            if (!IS_CANDIDATE(mem->src))
                others++;
            else if (SCALE(address) && uses > 1)
                return NoFold;
        }
        if (mem->dst) {
            if (!IS_CANDIDATE(mem->dst))
                others++;
            else if (SCALE(mem) && (terms > 1 || address->indirectSym))
                return NoFold;
        }
        if (mem->opcode == 0x500)
            others++;
        if (extra && ((tls_0.state.func->flags & 0x80) || tls_0.state.field_1073c == 1))
            extra = 0;
        if (terms * uses + (extra ? 1 : 0) + others > 2)
            return NoFold;
        if (SCALE(mem) && SCALE(address))
            return NoFold;
        if (mem->indirectSym && address->indirectSym)
            return NoFold;

        if (!FITS_LONG((__int64)mem->field_38 + def->src->field_38))
            return NoFold;
        if (FavorSpeed())
            return 0;

        terms--;
        int cost = terms;
        if (def->src->indirectSym && def->src->opcode != 0x500) {
            if (!mem->field_38)
                cost = terms + 4;
            else if (FITS_BYTE(mem->field_38))
                cost = terms + 3;
        } else if (def->src->field_38) {
            if (!mem->field_38) {
                if (FITS_BYTE(def->src->field_38))
                    cost = terms + 1;
                else
                    cost = terms + 4;
            } else if (FITS_BYTE(mem->field_38) && (unsigned)(def->src->field_38 + 0x80 + mem->field_38) > 0xff)
                cost = terms + 3;
        }
        return cost;
    }

    Tuple *op = def->src;
    unsigned char kind = op->kind;
    if (kind == 7) {
        if (SizeOf(op->type) > 4 && (ValueOf(op) > 0x7fffffff || ValueOf(op) < -0x80000000LL))
            return NoFold;
        if (!NColCanReplaceCandWithImmed(t, candidate))
            return NoFold;
        if (!(tls_0.state.module->flags & 0x40) && SizeOf(def->type) != 2 &&
            SizeOf(Tuple::FindSrcSym(t, candidate)->type) == 2)
            return NoFold;
        if (tls_0.state.favorSpeed) {
            if (SizeOf(t->type) >= 4 && !ValueOf(op) && t->opcode == 0x13b && t->dst->kind != KIND_REG)
                return 1;
            return 0;
        }
        if (!ValueOf(op)) {
            if (t->opcode == 0x13b)
                return t->dst->kind != KIND_REG;
            if (t->opcode == 0x32)
                return t->src->kind != KIND_REG;
            return 1;
        }
        if (t->opcode == 0x13b)
            return SizeOf(t->type) - 1;
        if (FITS_BYTE(ValueOf(op)))
            return 1;
        return SizeOf(t->type);
    }

    if (KindMask(kind, 0x18)) {
        if (kind == 3 && (Tuple::FindSrcSym(t, candidate)->operandFlags & 0x80)) {
            Tuple *mem = t->src;
            while (mem && mem->kind != 6 && mem->kind != 5)
                mem = mem->next;
            if (mem) {
                if (mem->kind == 5)
                    return NoFold;
            } else {
                mem = t->dst;
            }
            if (mem->opcode != 0x4fe || mem->indirectSym || mem->field_38 < 0)
                return NoFold;
            return 0;
        }
        if (SizeOf(t->type) != 8 || t->dst->kind != KIND_REG || t->opcode != 0x13b || t->src->kind != KIND_REG ||
            t->src->sym != candidate)
            return NoFold;
        if (!tls_0.state.favorSpeed)
            return 4;
        if (t->dst->kind == KIND_REG && t->dst->reg && t->dst->reg->kind == 1)
            return 0;
        if (kind == 3 && (!op->sym->symbol || !(op->sym->symbol->flags & 0x400)))
            return 1;
        return 0;
    }

    tagYMMVALTYPE value;
    if (MscIsFloatOrVectorConstant(op, &value)) {
        if (!NColMdCanReplaceCandWithMemWithAlignment(t, candidate, op->sym->alignment))
            return NoFold;
        if (MscIsVectorZero(value, SIZE(op->type)))
            return MscIsTupCopy(t, 0) ? 0 : 5;
        return tls_0.state.favorSpeed ? 1 : 4;
    }

    kind = op->kind;
    if ((kind == 6 || IS_VECTOR_TYPE(t->src->type)) && SizeOf(t->src->type) > SizeOf(op->type))
        return NoFold;
    int alignment;
    if (kind == 2)
        alignment = op->sym->alignment;
    else if (op->opcode == 0x504 || !op->src || op->src->kind == 7)
        alignment = 1;
    else
        alignment = (unsigned char)op->field_3c;
    if (!NColMdCanReplaceCandWithMemWithAlignment(t, candidate, alignment))
        return NoFold;
    if (kind == 2 && op->sym->base->size < candidate->size)
        return NoFold;
    if (FavorSpeed())
        return 1;
    int cost = MdmOprEncodeCost(op);
    if (t->opcode == 0x32) {
        Tuple *constant = NColInstrContainsImmed(t, op);
        if (constant && constant->kind == 7 && !ValueOf(constant))
            cost++;
    }
    return cost;
}
