// build: /O2 /Oy-
#include "tuple.h"
#include "sym.h"

unsigned __fastcall OptHashNode(Tuple *t);
int __fastcall OptCmpHashVal(Tuple *a, Tuple *b);
template<class T> T *MscMergeSort(T *list, int (*cmp)(T *, T *), T **tail);

// The attributes of an intrinsic, by intrinsic number.
struct tagINTR_INFO {
    unsigned __int64 flags;     // 0x800000: the intrinsic is commutative
    char field_8[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];

// Tuple's accessors (tupleGetSet.obj, the bodies of src/tupleGetSet/operands.cpp); the whole-program build inlines
// them, and the copies of a SYM's definition they leave give the original its reload of it.
Tuple *Tuple::get_src() { return src; }
Tuple *Tuple::get_dst() { return dst; }
tagSYM *Tuple::get_sym() { return sym; }
unsigned long Tuple::get_opcode() { return opcode; }
unsigned char Tuple::get_kind() { return kind; }
unsigned short Tuple::get_intrinNum() { return intrinNum; }

// While the operands are weighed, +0x18 of each one (Tuple::prev) holds its sort weight: bits 24..31 the
// Sethi-Ullman number, 16..23 the node count, 0..15 the hash (OptHashNode). OptCmpHashVal sorts by it.
#define WEIGHT(t) (*(unsigned *)&(t)->prev)
#define WEIGHT_COUNT(t) ((WEIGHT(t) >> 16) & 0xff)
#define WEIGHT_SU(t) (WEIGHT(t) >> 24)

// Tuple kinds: 1 and 2 are symbol leaves (a SYM at +0x24), 5 and 6 memory leaves (base at +0x30, index at +0x34),
// 7 and 8 constants; 1..11 are leaves, the rest instructions (14 a call, 0x12 an intrinsic).
#define IS_SYM_LEAF(t) ((1 << (t)->get_kind()) & 6)
#define IS_MEM_LEAF(t) ((1 << (t)->get_kind()) & 0x60)
#define IS_LEAF(t) ((1 << (t)->get_kind()) & 0xffe)
#define IS_CONST(t) ((1 << (t)->get_kind()) & 0x180)

// The single tuple that defines a symbol leaf's symbol, or null.
#define DEFINITION(t) ((t)->get_sym()->sdsu.definition)
#define HAS_DEF(t) ((t) && IS_SYM_LEAF(t) && DEFINITION(t))

Tuple *__fastcall OptLeftWeightTree(Tuple *t);

// The 2005 and 2008 compilers have this as a function of its own, OptNodeComplexity.
static unsigned OptNodeComplexity(Tuple *t)
{
    unsigned su, count;
    if (IS_LEAF(t)) {
        su = 0;
        count = !IS_CONST(t);
    } else {
        Tuple *s = t->get_src(), *next;
        if (s) {
            count = WEIGHT_COUNT(s) + 1;
            su = WEIGHT_SU(s);
            for (s = s->next; s; s = next) {
                next = s->next;
                count += WEIGHT_COUNT(s);
                if (WEIGHT_SU(s) > su)
                    su = WEIGHT_SU(s) + 1;
                else if (WEIGHT_SU(s) == su)
                    su++;
            }
        } else {
            su = 0;
            count = 0;
        }
        if (t->get_kind() == 0xe)
            su += 7;
        else if (t->get_kind() == 0x12)
            su += 5;
    }
    return (su << 24) | ((unsigned char)count << 16) | (OptHashNode(t) & 0xffff);
}

// @ 0x100abf60 open 44% inline: the profile inlined OptNodeComplexity at both calls (forced, with frame align pad and
// cse L8#5 L10#5 L12#5 L15#5 L15#6 L15#12 off, 761 bytes against the original's 853 + 195 cold); cse: the original
// recomputes 1 << kind for every kind test; regalloc: t stays in a register there, ours goes to the stack; speed: the
// hot leaf count is a set-on-condition there, the carry form here; MscMergeSort's unread third argument is a stray
// register there (ltcg and a stand-in callee); block order
Tuple *__fastcall OptLeftWeightTree(Tuple *t)
{
    Tuple *s;
    if (!t->get_src())
        return t;
    for (s = t->get_src(); s; s = s->next) {
        if (IS_SYM_LEAF(s) && DEFINITION(s))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(s)));
        else if (IS_MEM_LEAF(s) && HAS_DEF(s->get_src()))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(s->get_src())));
        else if (IS_MEM_LEAF(s) && HAS_DEF(s->get_dst()))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(s->get_dst())));
        else if (!IS_LEAF(s))
            OptLeftWeightTree(s);
        else
            WEIGHT(s) = OptNodeComplexity(s);
    }
    for (s = t->get_dst(); s; s = s->next) {
        if (IS_MEM_LEAF(s) && HAS_DEF(s->get_src()))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(s->get_src())));
        else if (IS_MEM_LEAF(s) && HAS_DEF(s->get_dst()))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(s->get_dst())));
    }
    switch (t->get_opcode()) {
    case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53f: case 0x540:
        t->src = MscMergeSort(t->get_src(), OptCmpHashVal, (Tuple **)0);
        break;
    default:
        if (t->get_kind() == 0x12 && (Intrin_attrs[t->get_intrinNum()].flags & 0x800000))
            t->src = MscMergeSort(t->get_src(), OptCmpHashVal, (Tuple **)0);
        break;
    }
    WEIGHT(t) = OptNodeComplexity(t) | OptHashNode(t);
    return t;
}
