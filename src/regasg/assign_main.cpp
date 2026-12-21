// build: ltcg /Ob1
// The old allocator's main entry point, choosing a physical register for a value.
#include "tuple.h"

enum { RegCount = 0x160, LastUse = 0x4000 };
struct tagBV;
struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *base, *nextAlias;
    char pad_14[4];
    int field_18;
    char pad_1c[4];
    unsigned long number;
    int size, offset;
    char pad_2c[8];
    tagSYM *preferred;
    char pad_38[4];
    int field_3c;
    char pad_40[0x24];
};


struct RegState {
    char pad_0[0xdd08];
    int speed;
    char pad_dd0c[0x108f4 - 0xdd0c];
    tagSYM *regmap[RegCount];
    tagBV *conflicts[RegCount];
    tagSYM *physical;
    char pad_113f8[0x11608 - 0x113f8];
    unsigned enabled[17];
};
__declspec(thread) RegState tls_0;
extern unsigned RegAttrib[];
extern const unsigned short g_1002a8a8[];
void __declspec(noreturn) __fastcall assert(const unsigned short *, int);
unsigned char SbvTestBit(tagBV *, unsigned long);
tagSYM *RegAssigned(unsigned long, tagSYM *);
int RegFindPhysRegUse(Tuple *, unsigned long, Tuple **);
void RegSpill(unsigned long, Tuple *, Tuple *);

// As in peeps/storedst.cpp, the link drops the unused second argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}


__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

static __forceinline bool usable(tagSYM *s, unsigned long r)
{
    return !(s->flags & 0x80) || r < 6;
}

// @ 0x101e2a90 open 94% regalloc: the spill search keeps the best distance in a register and moves the assertion to the end
tagSYM *__fastcall RegAssign(Tuple *dst, Tuple *t)
{
    tagSYM *sym = dst->reg;
    unsigned long n = sym->number;
    if (!sym->preferred) {
        if (MscIsTupCopy(t, 0) && t->src->kind == KIND_REG &&
            !(RegAttrib[t->src->reg->base->base->number] & 2) &&
            t->dst->type.IsCompatibleWith(t->src->type))
            sym->preferred = t->src->reg->base;
        if (!sym->preferred && t->opcode == 0x114) {
            Tuple *mem = t->src;
            if (mem->kind == 5 && mem->src && !mem->indirectSym &&
                (!mem->dst || (!(mem->operandFlags & 15) && !mem->field_38)))
                sym->preferred = mem->src->reg;
        }
    }

    if (sym->preferred) {
        unsigned long r = sym->preferred->number;
        if (!tls_0.regmap[r] && usable(sym, r) && (r > 16 || tls_0.enabled[r]) &&
            !SbvTestBit(tls_0.conflicts[r], n))
            return RegAssigned(r, sym);
        if (usable(sym, r) && MscIsTupCopy(t, 0) && dst->sym->kind == 3 &&
            dst->sym->field_18 && sym->kind == 3) {
            Tuple *src = t->src;
            if (src->kind == KIND_REG && src->reg->kind == 1 && sym->preferred == src->reg->base) {
                Tuple *use;
                Tuple *next = Tuple::FindUse(t, &use);
                if (next == Tuple::FindNextInstrBB(t)) {
                    for (Tuple *s = next->src; s; s = s->next)
                        if (s->kind == KIND_REG && s->reg->kind == 1 && src->reg == s->reg &&
                            (s->operandFlags & LastUse))
                            return RegAssigned(r, sym);
                }
            }
        }
    }

    // As in RegFindAssignedReg the register order table starts at zero in this unused allocator.
    unsigned long *order = 0;
    if (tls_0.speed) {
        unsigned long *p = order;
        do {
            unsigned long r = *p;
            if (!r || r >= 4)
                break;
            ++p;
            if (r >= RegCount)
                assert(g_1002a8a8, 0x26e);
            if (!tls_0.regmap[r] && usable(sym, r) && !SbvTestBit(tls_0.conflicts[r], n))
                return RegAssigned(r, sym);
        } while (p);
    }
    for (unsigned long *p = order; *p;) {
        unsigned long r = *p++;
        if (!tls_0.regmap[r] && usable(sym, r) && !SbvTestBit(tls_0.conflicts[r], n))
            return RegAssigned(r, sym);
    }
    for (unsigned long *p = order; *p;) {
        unsigned long r = *p++;
        if (!tls_0.regmap[r] && usable(sym, r) && !Tuple::FindDstRegInterf(t, &tls_0.physical[r]))
            return RegAssigned(r, sym);
    }

    // Prefer spilling the register with the most distant next use.
    int furthest = 0;
    Tuple *stop = 0;
    // The original assumes a candidate exists. Use zero if the order has no eligible entry.
    unsigned long choice = 0;
    bool byteOnly = (sym->flags & 0x80) != 0;
    for (unsigned long *p = order; *p;) {
        unsigned long r = *p++;
        if ((!byteOnly || r < 6) && !Tuple::FindDstRegInterf(t, &tls_0.physical[r])) {
            Tuple *use;
            int count = RegFindPhysRegUse(t, r, &use);
            if (count > furthest) {
                stop = use;
                choice = r;
                furthest = count;
                if (stop->kind == KIND_BLOCK)
                    break;
            }
        }
    }
    RegSpill(choice, t, stop);
    return RegAssigned(choice, sym);
}
