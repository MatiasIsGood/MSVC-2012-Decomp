// Hash-table rebuild and rehash helpers of the global optimiser.
#include "globopt.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcbc;         // line of the instruction being rebuilt
extern __declspec(thread) int tls_dcb0;         // that line plus the function's base
extern __declspec(thread) unsigned char tls_de61;

struct RbSym {
    char pad_0[0x18];
    void *field_18;
    void *field_1c;
};

struct RbHead {
    char pad_0[0x1c];
    Tuple *first;
};

struct RbTail {
    char pad_0[0x20];
    Tuple *sentinel;
};

struct RbFuncFields {
    RbHead *head;
    RbTail *tail;
};

struct tagFUNC {
    char pad_0[8];
    RbFuncFields *field_8;
    char pad_c[0x3c];
    int field_48;
};

struct RbUsePos { char pad_0[4]; };

void GoptRehashLexicalHelper(Tuple *t, unsigned char a, int b, int c, int d);
unsigned char GoptLocalForwardCopyPropagation(Tuple *t);
Tuple *FindUse(Tuple *t, RbUsePos *out);

// Nonzero for a register or symbol leaf. The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100a6240 open 87% regalloc: this build moves the TLS index out of the second loop into ebx and spills fn; the original reads it again in each pass, keeps fn in ebx and spills end
void GoptRebuildHashTable(tagFUNC *fn)
{
    Tuple *t;
    for (t = fn->field_8->head->first; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->dst && LeafMask(t->dst))
            ((RbSym *)t->dst->sym)->field_1c = 0;
    }

    Tuple *end = fn->field_8->tail->sentinel;
    Tuple *next;
    for (t = fn->field_8->head->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = t->line + fn->field_48;
        if (t->opcode == 0x510) {
            Tuple *dst = t->dst;
            if (LeafMask(dst) && ((RbSym *)dst->sym)->field_18 && GoptLocalForwardCopyPropagation(t))
                continue;
        }
        if (t->opcode == 0x53d) {
            RbUsePos pos;
            if (FindUse(t, &pos)->kind == 0x10)
                continue;
        } else if (t->kind == 0x10) {
            t = (Tuple *)((RbSym *)t->src->sym)->field_18;
        }
        GoptRehashLexicalHelper(t, 1, 0, 1, 0);
    }
    tls_de61 = 0;
}
