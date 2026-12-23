// mdmisc.obj: parameter home locations, and saving an integer register.
#include "tuple.h"

// ---- the mdmisc view of the things these functions walk ----

struct MdmNode;

struct tagFUNC {
    char field_0[8];
    void *field_8;               // +08: holds the first tuple
    char field_c[0x30 - 0xc];
    MdmNode *field_30;           // +30: a list of things
    char field_34[0x8c - 0x34];
    int field_8c;                // +8c: the number of parameters
};

struct tagSYM {
    char field_0[0xc];
    int field_c;                 // +0c
    char field_10[0x10];
    int field_20;                // +20: register number
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

// One element of the list at tagFUNC+0x30.
struct MdmNode {
    void *field_0;
    MdmNode *next;               // +04
};

// What MdmNode::field_0 points at.
struct MdmNodeData {
    char field_0[4];
    int field_4;                 // +04: a kind
    char field_8[0x48 - 8];
    void *field_48;              // +48
};

struct MdmFuncBlock {
    char field_0[0x1c];
    Tuple *first;                // +1c
};
struct MdmFuncHolder {
    MdmFuncBlock *block;
};

// The lowering state at thread offset 8; the flag is at +0x116b0.
struct MdmTls8 {
    char field_0[0x116b0];
    int field_116b0;
};
extern __declspec(thread) MdmTls8 tls_8;

tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);
unsigned long __fastcall LoMoveOpcode(TupleType type);

// @ 0x1008fc00 open 78%
int __fastcall MdmUsesOneParamHomeLocation(tagFUNC *func, tagSYM *sym, int n)
{
    if (tls_8.field_116b0) {
        if (n < func->field_8c)
            return 1;
    }
    tagSYMLIST *syms = StkGetOverlayedSyms(sym);
    if (!syms && n >= func->field_8c)
        return 0;

    int symc = sym->field_c;
    for (MdmNode *node = func->field_30; node; node = node->next) {
        MdmNodeData *data = (MdmNodeData *)node->field_0;
        int k = data->field_4;
        if (k != 2 && k != 7 && k != 8 && k != 5 && k != 6)
            continue;
        if (!data->field_48)
            continue;
        Tuple *tu = ((MdmFuncBlock *)*(void **)data->field_48)->first;
        for (; tu; tu = tu->next) {
            if (!(tu->flags & 1))
                continue;
            Tuple *s = tu->src;
            int seen = 0;
            for (;;) {
                if (!s) {
                    if (seen++)
                        break;
                    s = tu->dst;
                    if (!s)
                        break;
                }
                while (s && !((1u << s->kind) & 0x60))
                    s = s->next;
                if (!s)
                    return 0;
                int reg;
                bool have = true;
                if (s->kind == 3) {
                    reg = ((tagSYM *)s->sym)->field_c;
                } else if ((1u << s->kind) & 0x60) {
                    tagSYM *p = (tagSYM *)s->indirectSym;
                    if (!p)
                        have = false;
                    else
                        reg = p->field_c;
                } else if (s->kind == 2) {
                    reg = ((tagSYM *)s->sym)->field_c;
                } else {
                    have = false;
                }
                if (have) {
                    if (reg == symc)
                        return 1;
                    if (syms) {
                        for (tagSYMLIST *q = syms; q; q = q->next)
                            if (q->sym->field_c == reg)
                                return 1;
                    }
                }
                s = s->next;
            }
        }
    }

    Tuple *first = ((MdmFuncBlock *)*(void **)func->field_8)->first;
    for (Tuple *t = first; t; t = t->next) {
        if (t->opcode == 0x595)
            return 0;
        if (!(t->flags & 1))
            continue;
        for (Tuple *d = t->dst; d; d = d->next) {
            if (d->kind != 6)
                continue;
            Tuple *s = d->src;
            if (!s)
                continue;
            if (s->kind != 1)
                continue;
            tagSYM *r = (tagSYM *)s->reg;
            if (r->field_20 != 5)
                continue;
            if (d->dst)
                continue;
            if (d->field_2c)
                continue;
            if (n * 8 + 8 != d->field_38)
                continue;
            Tuple *u = Tuple::FindNext(first, 0x16);
            if (!u)
                return 1;
            if (u->opcode != 0x595 && u->opcode != 0x596)
                return 1;
            if (t->opcode != LoMoveOpcode(d->type))
                return 1;
            Tuple::Remove(t, 0);
            return 0;
        }
    }
    return 0;
}
