// build: /GS
#include "tuple.h"
#include <string.h>
#pragma intrinsic(memcpy)

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    tagSYM *equiv;
    char field_10[0x14];
    long size;
    char field_28[8];
    unsigned char alignment;
};
struct tagFUNC { char field_0[0xe4]; unsigned flags; };
struct Module { char field_0[0x398]; unsigned flags; };
extern __declspec(thread) Module *tls_850;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_dd08; // Optimize for speed.
extern __declspec(thread) int tls_1073c;
extern const TupleType g_103e7370, g_103e736c, g_103e7368;

union tagYMMVALTYPE { unsigned __int64 lanes[4]; };
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);
int MscIsVectorZero(tagYMMVALTYPE, int);
int MscIsTupCopy(Tuple *, int);
int NColCanReplaceCandWithImmed(Tuple *, tagSYM *);
int NColMdCanReplaceCandWithMemWithAlignment(Tuple *, tagSYM *, int);
Tuple *NColInstrContainsImmed(Tuple *, Tuple *);
unsigned MdmOprEncodeCost(Tuple *);

enum { NoFold = 0x7fffffff };

static __forceinline unsigned short width(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

static __forceinline bool isVectorType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e7370) ||
           TupleType::EquivType(type, g_103e736c) ||
           TupleType::EquivType(type, g_103e7368) ||
           (type.BaseType() == 12 && width(type) <= 16) ||
           (type.BaseType() == 13 && width(type) <= 16) ||
           (type.BaseType() == 14 && width(type) <= 16);
}

static __forceinline __int64 immediate(Tuple *op)
{
    // An immediate occupies the adjacent low and high words of the operand.
    __int64 value;
    memcpy(&value, &op->field_28, sizeof(value));
    return value;
}

static __forceinline bool fitsByte(__int64 value)
{
    return value >= -128 && value <= 127;
}

static __forceinline int immediateCost(Tuple *t, Tuple *def, Tuple *op, tagSYM *candidate)
{
    if (width(op->type) > 4 && (immediate(op) > 0x7fffffff || immediate(op) < -0x80000000LL))
        return NoFold;
    if (!NColCanReplaceCandWithImmed(t, candidate))
        return NoFold;
    if (!(tls_850->flags & 0x40) && width(def->type) != 2 &&
        width(Tuple::FindSrcSym(t, candidate)->type) == 2)
        return NoFold;

    if (tls_dd08)
        return width(t->type) >= 4 && immediate(op) == 0 &&
               t->opcode == 0x13b && t->dst->kind != KIND_REG;
    if (!immediate(op)) {
        if (t->opcode == 0x13b)
            return t->dst->kind != KIND_REG;
        if (t->opcode == 0x32)
            return t->src->kind != KIND_REG;
        return 1;
    }
    if (t->opcode == 0x13b)
        return width(t->type) - 1;
    return fitsByte(immediate(op)) ? 1 : width(t->type);
}

static __forceinline int addressCost(Tuple *t, Tuple *op, tagSYM *candidate)
{
    if (op->kind == 3 && (Tuple::FindSrcSym(t, candidate)->operandFlags & 0x80)) {
        Tuple *p = t->src;
        while (p && p->kind != 6 && p->kind != 5)
            p = p->next;
        if (p && p->kind == 5)
            return NoFold;
        if (!p)
            p = t->dst;
        return p->opcode == 0x4fe && !p->indirectSym && p->field_38 >= 0 ? 0 : NoFold;
    }
    if (width(t->type) != 8 || t->dst->kind != KIND_REG || t->opcode != 0x13b ||
        t->src->kind != KIND_REG || t->src->sym != candidate)
        return NoFold;
    if (!tls_dd08)
        return 4;
    if (t->dst->kind == KIND_REG && t->dst->reg && t->dst->reg->kind == 1)
        return 0;
    if (op->kind == 3 && (!op->sym->symbol || !(op->sym->symbol->flags & 0x400)))
        return 1;
    return 0;
}

// A folded address may contribute up to two register terms, one scale,
// one symbol and a signed 32-bit displacement.
static __forceinline int foldedAddressCost(Tuple *t, Tuple *def, tagSYM *candidate, unsigned char extra)
{
    for (Tuple *p = t->src; p; p = p->next) {
        if (p->kind == KIND_REG && p->sym->equiv == candidate && !(p->operandFlags & 0x80))
            return NoFold;
    }
    Tuple *mem = t->src;
    for (; mem; mem = mem->next) {
        if (mem->kind != 6 && mem->kind != 5)
            continue;
        if ((mem->src && mem->src->sym->equiv == candidate) ||
            (mem->dst && mem->dst->sym->equiv == candidate))
            break;
    }
    if (!mem)
        mem = t->dst;

    int uses = 0;
    if (mem->src && mem->src->sym->equiv == candidate)
        ++uses;
    if (mem->dst && mem->dst->sym->equiv == candidate)
        ++uses;
    Tuple *addr = def->src;
    if (uses > 1 && ((addr->operandFlags & 15) || addr->indirectSym))
        return NoFold;

    int terms = addr->src != 0;
    if (addr->dst)
        ++terms;
    if (addr->opcode == 0x500)
        ++terms;
    int retained = 0;
    if (mem->src) {
        if (mem->src->sym->equiv != candidate)
            ++retained;
        // The base path repeats the scaled-operand check after counting terms.
        else if ((addr->operandFlags & 15) && uses > 1)
            return NoFold;
    }
    if (mem->dst) {
        if (mem->dst->sym->equiv != candidate)
            ++retained;
        else if ((mem->operandFlags & 15) && (terms > 1 || addr->indirectSym))
            return NoFold;
    }
    if (mem->opcode == 0x500)
        ++retained;
    if (extra && ((tls_dccc->flags & 0x80) || tls_1073c == 1))
        extra = 0;
    if (terms * uses + (extra != 0) + retained > 2)
        return NoFold;
    if ((mem->operandFlags & 15) && (addr->operandFlags & 15))
        return NoFold;
    if (mem->indirectSym && addr->indirectSym)
        return NoFold;

    // Compare the displacement encoding before and after folding.
    int oldDisp = mem->field_38;
    int added = def->src->field_38;
    __int64 sum = (__int64)oldDisp + added;
    if (sum > 0x7fffffff || sum < -0x80000000LL)
        return NoFold;
    if (tls_dd08)
        return 0;

    int cost = terms - 1;
    if (def->src->indirectSym && def->src->opcode != 0x500) {
        if (!oldDisp)
            return cost + 4;
        if (fitsByte(oldDisp))
            return cost + 3;
    } else if (added) {
        if (!oldDisp)
            return cost + (fitsByte(added) ? 1 : 4);
        // Bias the signed byte range to 0..255 in unsigned arithmetic.
        if (fitsByte(oldDisp) && (unsigned)((int)sum + 128U) > 255U)
            return cost + 3;
    }
    return cost;
}

// @ 0x100cb140 open 86% regalloc: the local vector buffer lacks the original aligned frame and the address terms spill differently
int NColMdNoFoldBenefit(Tuple *t, Tuple *def, tagSYM *candidate, unsigned char extra)
{
    if (def->opcode == 0x114)
        return foldedAddressCost(t, def, candidate, extra);

    Tuple *op = def->src;
    if (op->kind == 7)
        return immediateCost(t, def, op, candidate);
    if ((1u << (op->kind & 31)) & 0x18)
        return addressCost(t, op, candidate);

    tagYMMVALTYPE value;
    if (MscIsFloatOrVectorConstant(op, &value)) {
        if (!NColMdCanReplaceCandWithMemWithAlignment(t, candidate, op->sym->alignment))
            return NoFold;
        if (MscIsVectorZero(value, width(op->type)))
            return MscIsTupCopy(t, 0) ? 0 : 5;
        return tls_dd08 ? 1 : 4;
    }

    unsigned char kind = op->kind;
    if ((kind == 6 || isVectorType(t->src->type)) && width(t->src->type) > width(op->type))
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
    if (kind == 2 && op->sym->equiv->size < candidate->size)
        return NoFold;
    if (tls_dd08)
        return 1;
    int cost = MdmOprEncodeCost(op);
    if (t->opcode == 0x32) {
        Tuple *imm = NColInstrContainsImmed(t, op);
        if (imm && imm->kind == 7 && !immediate(imm))
            ++cost;
    }
    return cost;
}
