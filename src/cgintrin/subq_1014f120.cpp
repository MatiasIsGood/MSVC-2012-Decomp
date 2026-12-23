// CgiAllUsesCompareWithZero: are all uses of the register t defines compares with zero?
#include "tuple.h"

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char field_8;   // 0x08: register kind
    char field_9[3];
    int field_c;             // 0x0c: register number
};

struct BlockHead {
    char field_0[0x1c];
    Tuple *firstTuple;       // 0x1c
};
struct FlowGraph {
    BlockHead *firstBlock;   // 0x00
};
struct tagFUNC {
    void *sym;               // 0x00
    int field_4;
    FlowGraph *flowGraph;    // 0x08
};
struct State {
    char pad_8[8];
    tagFUNC *func;           // 0xdccc
};
struct ThreadBlock {
    char pad_0[0xdcc4];
    State state;
};
extern __declspec(thread) ThreadBlock tls_0;

unsigned char __fastcall CCPTupCondcode(Tuple *);
Tuple *__fastcall FindUse(Tuple *t, Tuple **out);

static __forceinline int IsRegKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1014f120 open 85%
int __fastcall CgiAllUsesCompareWithZero(Tuple *t, int flag, int *out)
{
    int reg = t->dst->sym->field_c;
    Tuple *first = tls_0.state.func->flowGraph->firstBlock->firstTuple;
    int all = 1;
    int count = 0;
    for (Tuple *use = first; use; use = use->next) {
        if (!(use->flags & 1))
            continue;
        for (Tuple *src = use->src; src; src = src->next) {
            if (!IsRegKind(src))
                continue;
            tagSYM *sym = src->sym;
            if (sym->field_8 != 3 || sym->field_c != reg)
                continue;
            if (!out)
                return 1;
            if (++count > 1)
                break;
            if (src->operandFlags & 0x80)
                return 0;
            Tuple *c = use->src;
            if (use->opcode == 0x32) {
                if (c == src)
                    c = c->next;
            } else if (use->opcode != 0x53d) {
                return 0;
            }
            if (c->kind != 7 || c->field_28 || c->field_2c)
                return 0;
            unsigned char cc = CCPTupCondcode(FindUse(use, 0));
            if (cc != 1 && cc != 2)
                all = 0;
        }
    }
    if (flag == 0) {
        *out = all;
        return 1;
    }
    return 0;
}
