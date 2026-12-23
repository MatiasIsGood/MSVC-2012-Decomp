// Late size optimisation over leaves and instructions: whether a leaf can change to a size, and
// whether an instruction can.
#include "tuple.h"

struct tagGLOBALSTATE;

#pragma pack(push, 1)
struct tagSYM {
    int field_0;                    // 0x00
    int field_4;                    // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9;          // 0x09
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *field_c;                // 0x0c
    int field_10;
    int field_14;
    int field_18;                   // 0x18
    int field_1c;
    int field_20;
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;
    int field_30;
    Tuple *field_34;                // 0x34
    union {
        unsigned short field_38w;   // 0x38
        struct { unsigned char field_38, field_39; };
    };
    unsigned char field_3a;         // 0x3a
    unsigned field_3b;              // 0x3b
};
#pragma pack(pop)

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned flags;                 // 0x398
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dcdc;
extern __declspec(thread) int tls_11698;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) tagGLOBALSTATE *tls_850;

static __forceinline int IsSymbolOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline tagSYM *Sym(Tuple *t)
{
    __assume(t->sym != 0);
    return t->sym;
}

// The last check every "yes" answer goes through.
static __forceinline int Result(Tuple *t, int n)
{
    if (tls_850->flags & 0x78000000) {
        tagSYM *sym = Sym(t);
        if (!(IsSymbolOperand(t) && sym->field_18) && (sym->field_9 & 2) &&
            sym->field_28 + n > ((tagSYM *)sym->field_c)->field_24)
            return 0;
    }
    return 1;
}

// @ 0x10144250 open 79%
int __fastcall SzoLeafChangeable(Tuple *t, int n)
{
    unsigned char kind = t->kind;
    int result = 0;
    switch (kind) {
    case 1: {
        if (IsSymbolOperand(t) && t->sym->field_18 && n < (int)(t->type.bits & 0xfff)) {
            Tuple *p = ((tagSYM *)t->sym->field_18)->field_34;
            for (;; p = p->next) {
                if (!p)
                    break;
                if (!IsSymbolOperand(p))
                    continue;
                if (p->sym->field_c != t->sym->field_c)
                    continue;
                if (p->sym != t->sym) {
                    if (p->sym->field_28 >= t->sym->field_24 + t->sym->field_28)
                        continue;
                    if (t->sym->field_28 < p->sym->field_24 + p->sym->field_28)
                        break;
                    continue;
                }
                break;
            }
            if (p->sym->field_28 >= n)
                return 0;
            result = 1;
            break;
        }
        tagSYM *sym = t->sym;
        if (!sym || n <= (int)(t->type.bits & 0xfff))
            result = 1;
        else if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6)
            result = 1;
        else {
            tagSYM *p = sym->field_c;
            tagSYM *q = (tagSYM *)p->field_4;
            int limit = p->field_24;
            if (sym->field_28 + n > limit) {
                if (q) {
                    unsigned sh = (q->field_3b >> 5) & 0xf;
                    if (sh == 3 || sh == 2)
                        return 0;
                }
                if (tls_11698 < n)
                    return 0;
                if (q->field_18 & (n - 1))
                    return 0;
            }
            if (sym->field_28 & 3) {
                if (limit < 4)
                    ;
                else if (tls_dd08)
                    return 0;
                else if (sym->field_28 + n > limit)
                    return 0;
            }
            if (t->operandFlags & 0x100)
                return 0;
            result = 1;
        }
        break;
    }
    case 2: {
        int size = (int)(t->type.bits & 0xfff);
        if (t->opcode == 0x4fc && !tls_123f4 && !(tls_dcdc && (t->sym->field_9 & 2))) {
            if (!(tls_850->flags & 0x78000000) || !(t->sym->field_9 & 2)) {
                if (n >= size || !(t->operandFlags & 0x100))
                    result = 1;
                break;
            }
        }
        if (n > size)
            return 0;
        if (t->operandFlags & 0x100)
            return 0;
        result = 1;
        break;
    }
    case 6:
        if (n > (int)(t->type.bits & 0xfff))
            return 0;
        if (!(t->operandFlags & 0x100))
            result = 1;
        break;
    case 7:
        return 1;
    }
    if (!result)
        return 0;
    return Result(t, n);
}

// @ 0x10144020 open 73%
int __fastcall SzoInstrChangeable(Tuple *t, int n)
{
    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    int size = (int)(t->type.bits & 0xfff);
    int shift = (8 - (n < size ? n : size)) * 8;
    if (!SzoLeafChangeable(dst, 4))
        return 0;
    dst = t->dst;
    if (IsSymbolOperand(dst) && dst->sym->field_18) {
        if (shift > dst->sym->field_39)
            return 0;
    } else {
        if (!IsSymbolOperand(dst) || !dst->sym)
            return 0;
        tagSYM *p = dst->sym->field_c;
        if (!p || p->field_24 > 8)
            return 0;
        switch (p->kind) {
        case 3:
        case 4:
        case 5:
        case 6: {
            tagSYM *q = (tagSYM *)p->field_4;
            if (q) {
                if ((q->field_3b & 0x1f) == 6)
                    return 0;
                if (q->field_1c > dst->sym->field_24)
                    return 0;
            }
            break;
        }
        default:
            return 0;
        }
    }
    switch (t->opcode) {
    case 0x510:
    case 0x515:
    case 0x516:
        return SzoLeafChangeable(t->src, n) != 0;
    case 0x52c:
    case 0x52d:
    case 0x52e:
    case 0x531:
    case 0x532:
    case 0x533:
        if (!SzoLeafChangeable(t->src, n))
            return 0;
        return SzoLeafChangeable(t->src->next, n) != 0;
    case 0x530:
        if (!SzoLeafChangeable(t->src, n))
            return 0;
        if (t->src->next->kind != 7)
            return 0;
        if ((t->type.bits & 0xfff) == 8 && n <= 4 && t->src->next->field_28 > 0x1f)
            return 0;
        return 1;
    case 0x534:
        return 0;
    case 0x537: {
        if (!SzoLeafChangeable(t->src, n))
            return 0;
        Tuple *next = t->src->next;
        if (next->kind != 7)
            return 0;
        if ((t->type.bits & 0xfff) == 8 && n == 4 && next->field_28 > 0x1f)
            return 0;
        return t->dst->sym->field_39 >= next->field_28 + shift;
    }
    }
    return 0;
}
