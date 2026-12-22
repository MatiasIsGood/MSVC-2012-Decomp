// What the global optimiser does with one instruction of a block: share it, fold it, propagate copies into it, look for
// an available alias for the pointers it reads through, and record what it makes available (GoptOptimizeInstr).
// build: ltcg /O2 /Oy- /EHs-c-
#include "pool.h"
#include <map>
#include <intrin.h>
#undef assert
#pragma intrinsic(_BitScanForward)

class Tuple;
struct tagBV;
struct tagSYM;
struct tagBLOCK;
struct tagFUNC;

__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

enum {
    OP_COMPARE = 0x53d,
    OP_SWITCH = 0x550,
    KIND_MEM = 6,
};

struct TupleType {
    unsigned short size : 12;                       // bits 0..11: the size
    unsigned short base : 4;
    unsigned short field_2;
};

struct tagHSHENTRY {
    void *field_0;
    int opcode;
    TupleType type;                                 // 0x08
    Tuple *operands;                                // 0x0c
};

struct tagSYM {
    char field_0[0x1c];
    tagHSHENTRY *value;                             // 0x1c: the expression this symbol stands for
    unsigned long number;                           // 0x20: its bit in the symbol vectors
};

struct AliasRef {
    unsigned alias;                                 // index of the memory operand's live set
    unsigned field_4;
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                                    // 0x24
    AliasRef ref;                                   // 0x28
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *tuple;
};

#pragma pack(push, 4)
struct tagSBVNODE {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBVNODE *next;                               // 0x0c
};
struct tagSBVNEXTPOS {
    tagSBVNODE *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)
struct tagBV {
    tagSBVNODE *head;
};

typedef std::map<unsigned, tagBV *, std::less<unsigned>,
                 UTCPoolAllocator<13, std::pair<unsigned, tagBV *> > > PointerMap;
typedef std::_Tree<std::_Tmap_traits<unsigned, tagBV *, std::less<unsigned>,
                                     UTCPoolAllocator<13, std::pair<unsigned, tagBV *> >, false> > PointerTree;
// The hinted insert is out of line in the original.
template<> template<> PointerTree::iterator
PointerTree::insert<std::pair<unsigned, tagBV *> >(PointerTree::const_iterator where,
                                                   std::pair<unsigned, tagBV *> &&value);

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];

extern __declspec(thread) unsigned char tls_dde0;
extern __declspec(thread) tagBV *tls_de08;          // values that are available
extern __declspec(thread) tagGOPTLIST *tls_de44;    // instructions waiting to be folded again
extern __declspec(thread) unsigned char tls_de58;   // common-subexpression elimination is on
extern __declspec(thread) unsigned char tls_de59;   // only compares are shared
extern __declspec(thread) unsigned char tls_de60;
extern __declspec(thread) tagBV **tls_e298;         // the live set of each alias
extern __declspec(thread) PointerMap *tls_eac4;     // for a base pointer, the symbols equal to it

Tuple *__fastcall GoptCommonSubExpression(Tuple *t, tagBLOCK *blk, tagFUNC *func);
void __fastcall GoptRehashValue(Tuple *t);
unsigned char __fastcall GoptCopyPropagation(Tuple *t);
Tuple *__fastcall GoptConstantFold(Tuple *t, tagBLOCK *blk, tagFUNC *func);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b, unsigned char c, unsigned char d);
int __fastcall GoptRangeCmpFold(Tuple *t, tagFUNC *func);
void __fastcall GoptUpdateAvail(Tuple *t, int kind);
tagGOPTLIST *__fastcall GoptListPop(tagGOPTLIST *list, void **item);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
unsigned long __fastcall SbvCount(tagBV *bv);
unsigned long __fastcall BvGetNextSetPos(unsigned __int64 bits);

static __forceinline tagSBVNODE *SbvFindNode(tagBV *bv, unsigned long bit)
{
    for (tagSBVNODE *n = bv->head; n; n = n->next)
        if (n->firstBit >= (bit & ~63UL)) {
            if (n->firstBit != (bit & ~63UL))
                return 0;
            return n;
        }
    return 0;
}

static __forceinline int SbvTest(tagBV *bv, unsigned long bit)
{
    tagSBVNODE *n = SbvFindNode(bv, bit);
    if (!n)
        return 0;
    return (n->bits & BIT_masks[bit & 63]) != 0;
}

// BvGetNextSetPos's body, which the first step of the walk has in line.
static __forceinline unsigned long FirstSetPos(unsigned __int64 bits)
{
    unsigned long word = (unsigned long)bits;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long pos;
    if (_BitScanForward(&pos, word))
        return pos + base;
    return ~0UL;
}

static __forceinline unsigned long SbvFirst(tagBV *bv, tagSBVNEXTPOS *pos)
{
    pos->node = bv->head;
    pos->remaining = pos->node ? pos->node->bits : 0;
    unsigned long bit = FirstSetPos(pos->remaining);
    if (bit != ~0UL) {
        bit += pos->node->firstBit;
        pos->remaining &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

static __forceinline unsigned long SbvNext(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long bit = BvGetNextSetPos(pos->remaining);
    if (bit != ~0UL) {
        bit += pos->node->firstBit;
        pos->remaining &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

// @ 0x1005a7a0 open 85% layout: the profile moved the compare, copy-propagation and switch paths and the map's end() cases elsewhere and aligned the loops; ours also keeps func in a register where the original pushes it from the frame (0x34 frame against 0x38). Built ltcg /O2 so lower_bound is in line; operator[] is written out, and the hinted insert stays a call as in the original
void __fastcall GoptOptimizeInstr(Tuple *t, tagBLOCK *blk, tagFUNC *func)
{
    if (tls_de58 || (tls_de59 && t->opcode == OP_COMPARE)) {
        t = GoptCommonSubExpression(t, blk, func);
        if (!t)
            return;
        GoptRehashValue(t);
    }

    if (t->opcode == OP_COMPARE) {
        t = GoptConstantFold(t, blk, func);
        if (!t)
            return;
        GoptRehashLexicalHelper(t, 0, 0, 0, 1);
        if (!tls_de58 && !tls_dde0)
            GoptRangeCmpFold(t, func);
    }

    if (GoptCopyPropagation(t) || (tls_de44 && tls_de44->tuple == t)) {
        if (tls_de44 && tls_de44->tuple == t) {
            void *item;
            tls_de44 = GoptListPop(tls_de44, &item);
        }
        t = GoptConstantFold(t, blk, func);
        if (!t)
            return;
        unsigned char flag = tls_de60;
        GoptRehashLexicalHelper(t, 0, flag, 0, 1);
        if (tls_de58 || (tls_de59 && t->opcode == OP_COMPARE)) {
            t = GoptCommonSubExpression(t, blk, func);
            if (!t)
                return;
        }
    }

    if (t->opcode == OP_SWITCH) {
        t = GoptConstantFold(t, blk, func);
        if (!t)
            return;
        GoptRehashLexicalHelper(t, 0, 0, 0, 1);
    }

    // The memory operands, destinations first: a base pointer that is not available is replaced by an equal one
    // that is, when that does not make the live range much longer.
    Tuple *s = t->dst;
    int sources = 0;
    unsigned char changed = 0;
    for (;;) {
        if (!s) {
            if (sources++)
                break;
            s = t->src;
            if (!s)
                break;
        }
        if (s->kind == KIND_MEM) {
            if (!SbvTest(tls_de08, s->src->sym->number)) {
                unsigned long base = s->src->sym->number;
                if (tls_eac4->find(base) != tls_eac4->end()) {
                    // operator[], written out so that lower_bound and the test are in line as in the original.
                    PointerMap::iterator where = tls_eac4->lower_bound(base);
                    if (where == tls_eac4->end() || base < where->first)
                        where = tls_eac4->insert(where, std::pair<unsigned, tagBV *>(base, (tagBV *)0));
                    tagBV *equals = where->second;
                    if (equals) {
                        tagSBVNEXTPOS pos;
                        for (unsigned long bit = SbvFirst(equals, &pos); bit != ~0UL; bit = SbvNext(&pos)) {
                            if (!SbvTest(tls_de08, bit))
                                continue;
                            if (s->sym->number == bit)
                                assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globopt.c",
                                       0x1d15);
                            tagSYM *other = SymKeyToSym(bit);
                            AliasRef ref = other->value->operands->next->ref;
                            if (other->value->type.size != s->type.size)
                                continue;
                            int oldCount = SbvCount(tls_e298[s->ref.alias]);
                            int newCount = SbvCount(tls_e298[ref.alias]);
                            if (newCount - oldCount <= 30) {
                                s->ref.alias = ref.alias;
                                changed = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
        s = s->next;
    }

    if (changed)
        GoptRehashLexicalHelper(t, 0, 0, 0, 1);
    GoptUpdateAvail(t, 0);
}
