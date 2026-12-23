// Adjacent-copy recognition and assignment of disjoint duplicate-spill groups.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
};
struct tagNCOLDDSSYM {
    tagSYM *first, *second, *third;
    tagNCOLDDSSYM *next;
};
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind, flags;
    tagSYM *root, *next;
    char field_14[0x24];
    union { tagNCOLDDSSYM *group; tagPAS *members; };
    unsigned bits;
    int eligible, primary;
};

extern const TupleType g_103e7370, g_103e736c, g_103e7368;
int MscIsTupCopy(Tuple *, int);
unsigned char MscAvoidGlobalRefetching(Tuple *);

static __forceinline bool copyType(Tuple *t)
{
    if (TupleType::EquivType(t->type, g_103e7370) ||
        TupleType::EquivType(t->type, g_103e736c) ||
        TupleType::EquivType(t->type, g_103e7368))
        return true;
    // Tuple sizes are compared as 16-bit quantities for all three base types.
    unsigned kind = t->type.BaseType();
    return (kind == 12 && (unsigned short)(t->type.bits & 0xfff) <= 16) ||
           (kind == 13 && (unsigned short)(t->type.bits & 0xfff) <= 16) ||
           (kind == 14 && (unsigned short)(t->type.bits & 0xfff) <= 16);
}

// @ 0x1017aa90 forced 0,1,2,3,4,39,40,41,12,62,63,5,6,7,8,9,10,11~,43,44,45,46,47,48,49,51,52,53,54,55,56,57,58,59,60,61,42,37,38~,50~,13,14,15,16,19,20,22,23,24,25,26,27,30,31,33,34,35,36/17,18,21,28,29,32; frame align pad; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1
int NColDdsMatchCommonPattern(Tuple *a, Tuple *b)
{
    if (!b)
        return 0;
    switch ((unsigned)b->opcode) {
    case 0x151: case 0x33c:
        if (!copyType(b->src) || !copyType(b->dst))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if ((unsigned short)(b->type.bits & 0xfff) >= 16)
            return 0;
        // fall through
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x344: case 0x345:
        break;
    case 0x32a:                                     // these two apart: the original compares with each, not a range
        break;
    case 0x32b:
        break;
    default:
        return 0;
    }

    // A kind-6 destination can be a store, but this pattern needs a direct symbol.
    if (b->src->kind != KIND_REG || (b->dst->kind != 2 && b->dst->kind != 6))
        return 0;
    if (b->dst->kind != 2)
        return 0;
    if (!a->dst || a->dst->kind != KIND_REG || !b->src->sym || !a->dst->sym)
        return 0;
    if (MscIsTupCopy(a, 0) && (a->src->kind == 6 || a->src->kind == 2) &&
        MscAvoidGlobalRefetching(a->src))
        return 0;
    if (a->dst->sym != b->src->sym || a->dst->reg != b->src->reg ||
        b->dst->kind != 2 || b->dst->sym != b->src->sym)
        return 0;
    tagSYM *sym = b->dst->sym;
    if (sym->kind != 4 || (sym->flags & 2) || sym->root != sym || sym->next)
        return 0;
    if (a->src && (a->src->operandFlags & 0x1c00))
        return 0;
    return 1;
}

extern __declspec(thread) tagNCOLDDSSYM *tls_f6cc;
extern __declspec(thread) tagNCOLDDSSYM tls_f6bc;
int NColDdsMatchPatternX(Tuple *, Tuple *);
int NColDdsMatchPatternY(Tuple *);
void NColDdsDeleteCand(tagSYM *);
void NColDdsDeleteListTail(tagNCOLDDSSYM *);
void NColDdsConsider(tagSYM *, tagSYM *, tagSYM *);
tagPAS *ItfGetPas(unsigned);

static __forceinline void deleteAliases(Tuple *t)
{
    tagPAS *p = ItfGetPas(t->kind == KIND_PAS ? t->field_24 : t->field_28);
    tagPAS *outer = 0;
    while (p) {
        tagSYM *sym = p->sym;
        if (sym->kind == 12) {
            outer = p;
            p = sym->members;
            if (!p) {
                p = outer->next;
                continue;
            }
            sym = p->sym;
        }
        NColDdsDeleteCand(sym);
        p = p->next;
        if (!p && outer) {
            p = outer->next;
            outer = 0;
        }
    }
}

// A repeated destination keeps only partners shared with its previous group.
static __forceinline bool considerPair(Tuple *prev, Tuple *t)
{
    if (!prev || prev->next != t || !NColDdsMatchCommonPattern(prev, t))
        return false;
    tagSYM *y = NColDdsMatchPatternY(prev) ? prev->src->sym : 0;
    Tuple *next = Tuple::FindNextInstrBB(t);
    tagSYM *x = NColDdsMatchPatternX(prev, next) ? next->dst->sym : 0;
    if (!x && !y)
        return false;
    tagSYM *dst = t->dst->sym;
    if (!dst->eligible)
        return false;
    tagNCOLDDSSYM *group = dst->group;
    if (!group) {
        NColDdsConsider(dst, x, y);
    } else {
        if (group->second != x && group->third != x)
            x = 0;
        if (group->second != y && group->third != y)
            y = 0;
        if (!x && !y)
            return false;
        group->second = x;
        group->third = y;
    }
    return true;
}

// @ 0x1017a870 open 93% regalloc: with x in edx two things differ: the original loads the kind again for the second kind test, and at the end of the list it keeps the thread's base in memory and adds the offset again at each loop test
void NColDdsDetermineCandidatePairs(tagFUNC *func)
{
    Tuple *prev = 0;
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (!considerPair(prev, t)) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *dst = t->dst;
            if (dst) {
                // The binary tests for a non-register again after the kind-2 check.
                if (Read_kind(dst) == 2 && Read_kind(dst) != KIND_REG)
                    NColDdsDeleteCand(dst->sym);
                else if (Read_kind(t) == KIND_PAS || Read_kind(t) == 6)
                    deleteAliases(t);
            }
        }
        if (t->flags & TUPLE_IS_INSTR)
            prev = t;
    }

    // Use one bit per independent group. A symbol cannot belong to two.
    tagNCOLDDSSYM *g = tls_f6cc;
    unsigned bit = 1;
    for (; g != &tls_f6bc && bit; g = g->next, bit <<= 1) {
        tagSYM *a = g->first, *b = g->second, *c = g->third;
        if (a->bits || (b && b->bits) || (c && c->bits)) {
            NColDdsDeleteCand(a);
            continue;
        }
        if (b) {
            NColDdsDeleteCand(b);
            b->group = g;
        }
        if (c) {
            NColDdsDeleteCand(c);
            c->group = g;
        }
        a->bits |= bit;
        a->primary = 1;
        if (b)
            b->bits |= bit;
        if (c)
            c->bits |= bit;
    }
    if (!bit)
        NColDdsDeleteListTail(g);
}
