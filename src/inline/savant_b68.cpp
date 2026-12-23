// inline.obj / fg.obj / fgopt.obj functions of 17.00.61030, reconstructed from the disassembly:
//   BuildArgMap          pair a call's actual arguments with the callee's formal parameters
//   FgBuildBasicBlocks   insert block markers into a function's tuple list
//   FgCrossJumpRemove    merge two branch targets whose blocks are interchangeable
// Declarations are local: only what each function reads is declared, at the offsets the code shows.

#include <string.h>
#include <new>

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

struct tagSYMBOL;
struct tagGRAPHNODE;
struct tagGRAPH;
struct tagBLOCK;

class Tuple;

class TupleType {
public:
    unsigned bits;                                   // 0x0  base type in bits 12..16, size in 0..11
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    int IsCompatibleWith(TupleType other) const;
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

// A backend symbol: the offset-0 type is the one of the value, +0xc the symbol it belongs to,
// +0x10 the next of that chain, +0x18 the tuple that defines it.
struct tagSYM {
    TupleType type;                                  // 0x0
    int field_4;                                     // 0x4
    unsigned char kind;                              // 0x8
    unsigned char field_9;                           // 0x9
    unsigned char field_a;                           // 0xa
    unsigned char field_b;                           // 0xb
    tagSYM *base;                                    // 0xc
    tagSYM *next;                                    // 0x10
    int field_14;                                    // 0x14
    Tuple *definition;                               // 0x18
    int field_1c;                                    // 0x1c
    unsigned flags;                                  // 0x20
    int size;                                        // 0x24
    int offset;                                      // 0x28
    int field_2c;                                    // 0x2c
    unsigned char field_30;                          // 0x30
    unsigned char field_31;                          // 0x31
    char pad_32[2];                                  // 0x32
    void *field_34;                                  // 0x34
    int field_38;                                    // 0x38
    unsigned char field_3c;                          // 0x3c
};

class Tuple {
public:
    void *vtable;                                    // 0x0
    Tuple *next;                                     // 0x4
    int opcode;                                      // 0x8
    unsigned char kind;                              // 0xc
    unsigned char flags;                             // 0xd
    unsigned char field_e;                           // 0xe
    unsigned char condition;                         // 0xf
    TupleType type;                                  // 0x10
    int field_14;                                    // 0x14
    Tuple *prev;                                     // 0x18
    unsigned field_1c;                               // 0x1c
    unsigned short line;                             // 0x20
    unsigned short field_22;                          // 0x22
    tagSYM *sym;                                     // 0x24
    tagSYM *reg;                                     // 0x28
    union { void *indirectSym; Tuple *field_2c; };    // 0x2c
    Tuple *src;                                      // 0x30
    Tuple *dst;                                      // 0x34
    Tuple *field_38;                                 // 0x38
    int field_3c;                                    // 0x3c
    int field_40;                                    // 0x40
    int field_44;                                    // 0x44
    unsigned short field_48;                         // 0x48
    unsigned short field_4a;                         // 0x4a
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindPrevLabelOrInstrBB(Tuple *t);
    static int __fastcall HasBranchLabel(Tuple *t);
    static unsigned char __fastcall AreSameFinalLeaf(Tuple *a, Tuple *b);
    static void __fastcall RemoveBranch(Tuple *t);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InvertCBranch(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *target, int a);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall MoveBefore(Tuple *where, Tuple *t);
};

// The block marker's real class; its vtable carries the public name the original stores.
class BlockTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    BlockTuple() : Tuple(0x19) { opcode = 0x591; line = 0; }
};

// One entry of the argument map: a list link, the formal's definition, its symbol and a copy.
struct tagARGMAP {
    tagARGMAP *next;                                 // 0x0
    Tuple *field_4;                                  // 0x4
    tagSYM *field_8;                                 // 0x8
    Tuple *field_c;                                  // 0xc
};

struct tagFUNC {
    char field_0[4];                                 // 0x0
    tagSYMBOL *field_4;                              // 0x4
    tagGRAPH *graph;                                 // 0x8
    char field_c[0x10];                              // 0xc
    int field_1c;                                    // 0x1c
    char field_20[0xc4];                             // 0x20
    unsigned char field_e4;                          // 0xe4
};

struct tagBLOCK {
    tagBLOCK *next;                                  // 0x0
    tagBLOCK *prev;                                  // 0x4
    char field_8[0x10];                              // 0x8
    int field_18;                                    // 0x18
    union { Tuple *marker; Tuple *first; };           // 0x1c
    Tuple *last;                                     // 0x20
    char field_24[0x94];                             // 0x24
    int number;                                      // 0xb8
    unsigned char profiled;                          // 0xbc
    char field_bd;                                   // 0xbd
    short field_be;                                  // 0xbe
    short field_c0;                                  // 0xc0
};

struct tagGRAPH {
    tagBLOCK *first;                                 // 0x0
    tagBLOCK *last;                                  // 0x4
    char field_8[8];                                 // 0x8
    unsigned pool;                                   // 0x10
    unsigned nodeSize;                               // 0x14
    int field_18;                                    // 0x18
    tagBLOCK *freeNodes;                             // 0x1c
};

// The branch target a branch operand keeps, packed.
#pragma pack(push, 1)
struct BranchTarget68 {
    char pad_0[0x37];
    Tuple *target;
};
struct BranchInfo68 {
    char pad_0[0x24];
    BranchTarget68 *field_24;
};
#pragma pack(pop)

extern TupleType g_103e7370, g_103e736c, g_103e7368;
extern unsigned char g_10108d8f[];
extern unsigned char g_10109304[];
extern unsigned char g_1010935c[];

// The thread state starts 8 bytes into the thread block.
struct InlThreadState {
    char field_0[0x123ec];
    int field_123ec;                                 // 0x123f4 in the thread block
};
extern __declspec(thread) InlThreadState tls_8;

struct FgThread68 {
    char field_0[0x7cc];
    Tuple *freeTuples;                               // 0x7cc
    char pad_7d0[0xdc44 - 0x7d0];
    int field_dc44;                                  // 0xdc44
    char pad_dc48[4];
    int field_dc4c;                                  // 0xdc4c
    char pad_dc50[0xdd08 - 0xdc50];
    int field_dd08;                                  // 0xdd08
    char pad_dd0c[0xdd20 - 0xdd0c];
    int field_dd20;                                  // 0xdd20
    char pad_dd24[4];
    int field_dd28;                                  // 0xdd28
    char pad_dd2c[0x1073c - 0xdd2c];
    int pogoMode;                                    // 0x1073c
    char pad_10740[0x10748 - 0x10740];
    int field_10748;                                 // 0x10748
    char pad_1074c[0x1159c - 0x1074c];
    unsigned char field_1159c;                        // 0x1159c
};
extern __declspec(thread) FgThread68 tls_0;

char *__fastcall getmem(unsigned pool, unsigned size);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
int __fastcall IsDPDebugCodegen();
int __fastcall KilledBetween(Tuple *a, Tuple *b, Tuple *c);
int __fastcall TreeKilledBetween(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall SduTreeRoot(Tuple *t);
void __fastcall SduHoistTuple(Tuple *t);
Tuple *__fastcall SduMoveExpr(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int __fastcall PogoBiasedBranch(Tuple *t, int n);
tagGRAPHNODE *__fastcall GrAllocNode(tagGRAPH *graph);
int __fastcall EhFirstCatch(Tuple *t);
void __fastcall PogoFgSplitBlock(tagBLOCK *a, tagBLOCK *b, Tuple *t);

// Is the operand a register or variable (kind 1 or 2)? The mask is kept in a local and
// returned by value: that is what keeps the original's `and eax, 6`.
static __forceinline int MaskKind(const Tuple *t, unsigned mask)
{
    int bit = (1 << t->kind) & mask;
    if (!bit)
        return 0;
    return bit;
}

static __forceinline int IsValue(const Tuple *t)
{
    return MaskKind(t, 6);
}

// @ 0x100b9e10 open 75% regalloc: the two-list walk is rebuilt; c2 keeps the function, the parameter and the argument in other registers and slots (frame 0x1c against 0x18), and the profile block order is not reproduced
tagARGMAP *__fastcall BuildArgMap(tagFUNC *func, Tuple *callee, Tuple *call)
{
    tagARGMAP *head = 0;
    tagARGMAP *last = 0;
    Tuple *arg = call->src;

    if (func->field_4) {
        tagARGMAP *r = (tagARGMAP *)getmem(8, sizeof(tagARGMAP));
        Tuple *def = arg->next->sym->definition;
        r->field_4 = def;
        r->field_c = Tuple::Copy(def->src, MEMPOOL_ZERO);
        r->field_c->prev = 0;
        r->field_8 = SSGetBESym(func->field_4);
        r->field_8->field_34 = r;
        r->field_8->base->field_1c = (int)func;
        head = r;
        last = r;
        arg = arg->next;
    }

    Tuple *param = callee->field_2c;
    for (arg = arg->next; arg; param = param->next, arg = arg->next) {
        if (!IsValue(arg))
            break;
        tagSYM *sym = arg->sym;
        Tuple *def = sym->definition;
        if (!def)
            break;
        if (def->opcode != 0x50d && def->opcode != 0x524)
            break;

        tagARGMAP *r = (tagARGMAP *)getmem(8, sizeof(tagARGMAP));
        r->field_4 = def;
        r->field_8 = param->sym;
        r->field_8->base->field_34 = r;
        r->field_8->base->field_1c = (int)func;

        int ok = 1;
        if (tls_8.field_123ec) {
            Tuple *s = arg->sym->definition->src;
            if (s->kind == 4 && (s->sym->flags & 0x40))
                ok = 0;
        }
        if (ok && IsDPDebugCodegen()) {
            Tuple *s = r->field_4->src;
            if (!IsValue(s) || s->sym->definition)
                ok = 0;
        }
        if (ok && !arg->type.IsCompatibleWith(param->type))
            ok = 0;
        if (ok) {
            tagSYM *s2 = r->field_8;
            for (tagSYM *q = s2->base; q; q = q->next) {
                if (q != s2 && (q->offset >= s2->offset + s2->size || s2->offset >= q->offset + q->size))
                    continue;
                if ((q->type.BaseType() == 5) != (s2->type.BaseType() == 5) || q->size > s2->size) {
                    ok = 0;
                    break;
                }
            }
        }
        if (!(r->field_8->field_31 & 1) && ok && !(r->field_8->field_9 & 2)) {
            Tuple *p = r->field_4->src;
            r->field_c = p;
            if (IsValue(p) && p->sym->definition) {
                Tuple *pd = p->sym->definition;
                if (pd->opcode == 0x553 && (unsigned short)pd->field_48 == 0xde) {
                    Tuple *x = 0;
                    Tuple *u = call;
                    while ((u = Tuple::FindUse(u, &x))->kind != 0xe)
                        ;
                    if (u->dst) {
                        Tuple *d = u->dst;
                        if (IsValue(d) && d->sym->definition) {
                            x = SduTreeRoot(u);
                            SduHoistTuple(u);
                            if (x->kind == 0x11) {
                                Tuple *q = x->src->next;
                                if (q && IsValue(q) && q->sym->definition)
                                    SduMoveExpr(q->sym->definition);
                            } else {
                                SduMoveExpr(x);
                            }
                        }
                        d->sym->field_b |= 4;
                    }
                }
                tagSYM *fsym = r->field_c->sym;
                if (fsym->definition->opcode == 0x553 && (unsigned short)fsym->definition->field_48 == 0x21b)
                    r->field_c = 0;
                else if (func->field_e4 & 0x40)
                    r->field_c = 0;
                else if (TreeKilledBetween(fsym->definition, fsym->definition, call))
                    r->field_c = 0;
            } else if (p->kind == 2) {
                if ((p->field_1c & 0x100) || KilledBetween(p, def, call))
                    r->field_c = 0;
            } else if (p->kind == 6) {
                if ((func->field_e4 & 0x40) || (p->field_1c & 0x100) || KilledBetween(p, def, call))
                    r->field_c = 0;
            }
            if (r->field_c) {
                r->field_c = Tuple::Copy(r->field_c, MEMPOOL_ZERO);
                r->field_c->prev = 0;
            }
        }
        if (last)
            last->next = r;
        else
            head = r;
        last = r;
    }
    return head;
}

// @ 0x10108e80 open 70% other: the main loop is rebuilt but the switch arms, the block-tuple construction and the graph-node bookkeeping are approximate; the original reloads the thread base where this build shares it
void __fastcall FgBuildBasicBlocks(tagFUNC *func)
{
    tagGRAPH *graph = func->graph;
    tagBLOCK *cur = graph->first;
    Tuple *end = graph->last->last;
    Tuple *t = cur->first->next;
    int flag = 0;
    int count = 0;

    while (t != end) {
        unsigned char kind = t->kind;
        Tuple *next = t->next;
        int op = t->opcode;

        int special = kind == 0x16 && tls_0.field_dc44 == 0 && g_10108d8f[op] == 1;
        if (special) {
            if (t->reg) {
                Tuple *p = t->prev;
                if (((1 << p->kind) & 0xa0000) != 0)
                    Tuple::MoveBefore(p, t);
            } else {
                Tuple::Remove(t, 0);
            }
        } else if (op >= 0x56d && (unsigned)(op - 0x56d) <= 0x10 && !g_10109304[op - 0x56d]) {
            Tuple *p = t->prev;
            while (p->opcode == 0x54d)
                p = p->prev;
            if (p->kind != 0x1a)
                flag = 1;
        }
        if (!special) {
            if (flag) {
                // 0x10108fc9: a new block tuple before t.
                Tuple *b = tls_0.freeTuples;
                flag = 0;
                if (b) {
                    tls_0.freeTuples = b->next;
                    memset(b, 0, 0x34);
                } else {
                    b = (Tuple *)getmem(0, 0x34);
                }
                b->field_e |= 1;
                new ((BlockTuple *)b) BlockTuple;

                // 0x10109034: a graph node for the block.
                Tuple *marker = cur->last;
                tagBLOCK *p = cur->next;
                tagGRAPH *gr = func->graph;
                tagBLOCK *node;
                if (p) {
                    node = (tagBLOCK *)GrAllocNode(gr);
                    node->next = p;
                    node->prev = p->prev;
                    if (node->prev)
                        node->prev->next = node;
                    else
                        gr->first = node;
                } else {
                    node = gr->freeNodes;
                    if (node) {
                        gr->freeNodes = node->next;
                        memset(node, 0, gr->nodeSize);
                    } else {
                        node = (tagBLOCK *)getmem(gr->pool, gr->nodeSize);
                    }
                    node->next = 0;
                    node->prev = gr->last;
                    gr->last->next = node;
                    gr->last = node;
                }
                node->last = marker;
                node->marker = b;
                node->number = -1;
                node->field_be = 0;
                node->field_c0 = -1;
                b->reg = (tagSYM *)node;
                if (node->prev)
                    node->prev->last = b;
                node->field_be = cur->field_be;
                node->field_c0 = cur->field_c0;
                if (t->kind == 0x1a)
                    t->reg = (tagSYM *)node;
                if (tls_0.pogoMode == 2 && cur->profiled)
                    PogoFgSplitBlock(node, cur, t);
                cur->field_c0 = (short)count;
                cur = node;
            }
            if (tls_0.pogoMode == 2) {
                if (tls_0.field_10748 && kind == 0x14 && op == 0x58f && t->reg->field_14 == 0x10)
                    flag = 1;
            } else if (tls_0.pogoMode == 1) {
                if (kind == 0x14 && op == 0x58f && t->prev->kind != 0x1a && t->reg->field_14 == 5)
                    flag = 1;
            }
        }
        switch (kind) {
        case 0xf:
            if (tls_0.field_dd20 == 0) {
                flag = 1;
                Tuple *p = next;
                while (p->kind == 0x16 || p->opcode == 0x16a) {
                    if (p->kind == 0x16 && p->opcode != 0x59f)
                        p = p->next;
                    else if (p->opcode == 0x16a)
                        p = p->next;
                    else
                        break;
                }
            }
            break;
        case 0x11:
        case 0x13:
        case 0x17:
            if (tls_0.field_dc4c && op == 0x54d)
                break;
            flag = 1;
            if (op == 0x548)
                cur->field_18 |= 0x1000000;
            break;
        case 0x14:
            if (tls_0.pogoMode == 2 && tls_0.field_10748 && op == 0x58f && t->reg->field_14 == 0xf)
                flag = 1;
            if (op == 0x57e) {
                flag = 1;
                if (tls_0.field_dd28 && tls_0.field_1159c == 0) {
                    unsigned i = op - 0x56d;
                    if (i <= 0x19) {
                        unsigned c = g_1010935c[i];
                        if (c == 0) {
                            cur->field_c0 = (short)++count;
                        } else if (c == 1) {
                            --count;
                        } else if (c == 2) {
                            if (EhFirstCatch(t))
                                --count;
                        }
                    }
                }
            }
            break;
        case 0x1a:
            t->reg = (tagSYM *)cur;
            for (Tuple *d = t->dst; d; d = d->next)
                d->reg = (tagSYM *)cur;
            break;
        case 0x16:
            if (op == 0x59d)
                flag = 1;
            break;
        }
        t = next;
    }
}

// @ 0x100b58e0 open 80% layout: the guard chain and the interference walks are rebuilt; the profile block order and register choices differ
Tuple *__fastcall FgCrossJumpRemove(Tuple *t)
{
    int flag = 1;
    Tuple *label = Tuple::FindPrevLabelOrInstrBB(t);
    if (!Tuple::HasBranchLabel(t))
        return 0;
    Tuple *target = ((BranchInfo68 *)t->src)->field_24->target;
    Tuple *targetLabel = Tuple::FindPrevLabelOrInstrBB(target);
    if (!label)
        return 0;
    if (!targetLabel)
        return 0;
    if (label->kind != 0xc)
        return 0;
    if (targetLabel->kind != 0xc)
        return 0;
    Tuple *labelDst = label->dst;
    if (!labelDst)
        return 0;
    if (!label->src)
        return 0;
    Tuple *targetDst = targetLabel->dst;
    if (!targetDst)
        return 0;
    if (!targetLabel->src)
        return 0;
    if (labelDst->kind == 0xb)
        return 0;
    if (targetDst->kind == 0xb)
        return 0;
    if (label->opcode == 0x51b)
        return 0;
    if (targetLabel->opcode == 0x51b)
        return 0;
    if (!Tuple::AreSameFinalLeaf(labelDst, targetDst))
        return 0;
    unsigned bt1 = label->type.BaseType();
    if (bt1 == 5)
        return 0;
    unsigned bt2 = targetLabel->type.BaseType();
    if (bt2 == 5)
        return 0;
    if (TupleType::EquivType(label->type, g_103e7370))
        return 0;
    if (TupleType::EquivType(label->type, g_103e736c))
        return 0;
    if (TupleType::EquivType(label->type, g_103e7368))
        return 0;
    if (bt1 == 0xc && label->type.Size() <= 0x10)
        return 0;
    if (bt1 == 0xd && label->type.Size() <= 0x10)
        return 0;
    if (bt1 == 0xe && label->type.Size() <= 0x10)
        return 0;
    if (TupleType::EquivType(targetLabel->type, g_103e7370))
        return 0;
    if (TupleType::EquivType(targetLabel->type, g_103e736c))
        return 0;
    if (TupleType::EquivType(targetLabel->type, g_103e7368))
        return 0;
    if (bt2 == 0xc && targetLabel->type.Size() <= 0x10)
        return 0;
    if (bt2 == 0xd && targetLabel->type.Size() <= 0x10)
        return 0;
    if (bt2 == 0xe && targetLabel->type.Size() <= 0x10)
        return 0;

    labelDst = label->dst;
    if (labelDst->kind == 6 || label->src->kind == 6) {
        flag = 0;
        if (targetLabel->dst->kind == 6)
            return 0;
        if (targetLabel->src->kind == 6)
            return 0;
    }

    Tuple *prevLabel = Tuple::FindPrevLabelOrInstrBB(targetLabel);
    if (!prevLabel)
        return 0;
    if (prevLabel->kind != 0x1a)
        return 0;
    if (Tuple::FindPrevLabelOrInstrBB(prevLabel) != t)
        return 0;
    Tuple *branch = Tuple::FindPrevLabelOrInstrBB(label);
    if (!branch)
        return 0;
    if (branch->kind != 0x11)
        return 0;
    if (!branch->field_3c)
        return 0;
    if (!Tuple::HasBranchLabel(branch))
        return 0;
    Tuple *src = branch->src;
    if (((BranchInfo68 *)src)->field_24->target != prevLabel)
        return 0;
    if (tls_0.pogoMode == 2 && tls_0.field_dd08) {
        if (PogoBiasedBranch(branch, 0x3c))
            return 0;
        src = branch->src;
    }

    if (flag) {
        for (Tuple *a = src; a; a = a->next)
            for (Tuple *b = labelDst; b; b = b->next)
                if (ItfPartialInterf(a, b))
                    flag = 0;
    }
    if (!flag) {
        for (Tuple *a = src; a; a = a->next)
            for (Tuple *b = targetLabel->dst; b; b = b->next)
                if (ItfPartialInterf(a, b))
                    return 0;
    }
    int moveOther = 0;
    if (!flag) {
        if (label->opcode == 0x2b5 && labelDst->kind == 1 && label->src->kind == 1
            && label->src->next->kind == 1 && labelDst->reg == label->src->reg
            && label->src->reg == label->src->next->reg) {
            Tuple *q = labelDst->next;
            if (q->kind == 1 && q->reg && q->sym->kind == 3 && q->sym->definition)
                moveOther = 1;
        } else {
            moveOther = 1;
        }
    }
    if (moveOther) {
        for (Tuple *b = targetLabel->dst; b; b = b->next)
            for (Tuple *a = label->src; a; a = a->next)
                if (ItfPartialInterf(b, a))
                    return 0;
    }
    Tuple *p = prevLabel->src;
    while (p && p == branch)
        p = p->next;
    if (!p) {
        Tuple::RemoveBranch(t);
        Tuple::Unlink(targetLabel);
        Tuple::InsertBefore(branch, targetLabel);
        Tuple::Unlink(label);
        Tuple::InsertAfter(branch, label);
    } else if (moveOther) {
        Tuple::RemoveBranch(t);
        Tuple::Unlink(label);
        Tuple::InsertBefore(branch, label);
        Tuple::InvertCBranch(branch);
    } else {
        return 0;
    }
    Tuple::ReplaceBranchTarget(branch, target, 0);
    return target;
}
