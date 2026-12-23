// fgopt.obj functions of 17.00.61030, reconstructed from the disassembly.
// build: /EHs-c-
#include <stddef.h>
#include <map>
#include <vector>
#include "pool.h"

struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44

    static Tuple *__fastcall FindPrevOpcode(Tuple *, unsigned long);
    static Tuple *__fastcall FindNextOpcode(Tuple *, unsigned long);
    static Tuple *__fastcall FindPrev(Tuple *, unsigned char);
    static Tuple *__fastcall FindPrevInstr(Tuple *);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                                       void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                                         void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakePragma(unsigned long);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static void __fastcall MoveBefore(Tuple *, Tuple *);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
};

tagSYMBOL *__fastcall newlabel();
extern TupleType g_103e7358;

// @ 0x10167070 open 91% regalloc: whole body present; c2 holds the inner tuple in ebx, the path anchor in a stack slot and the flag in al, while this source spills the inner tuple and keeps the flag in bl
void __fastcall MergePath(Tuple *a, Tuple *b, int n, bool flag)
{
    Tuple *startB = b;
    Tuple *startA = a;
    Tuple *p = a;
    Tuple *q = b;
    Tuple *mark;
    bool moved;

    if (n > 0) {
        do {
            p = Tuple::FindPrevOpcode(p, 0x591);
            q = Tuple::FindPrevOpcode(q, 0x591);
            if (p->prev->opcode == 0x581) {
                q = q->prev;
                p = p->prev;
            }
            Tuple *anchor = p;
            p = p->prev;
            while (p->opcode == 0x590) {
                mark = p;
                p = p->prev;
                moved = !flag;
                if (flag) {
                    if (((unsigned char *)mark->field_2c)[0x3f] == 1) {
                        Tuple *r = (Tuple *)mark->src->type.bits;
                        if (r) {
                            Tuple *s = r->prev;
                            if (s->opcode == 0x510 || s->opcode == 0x525) {
                                Tuple *u = Tuple::FindNextOpcode(mark, 0x528);
                                if (u && Tuple::CmpLeafs(r->prev->dst, u->src) == 0) {
                                    r = r->prev;
                                    Tuple *v = Tuple::FindNextOpcode(q, 0x528);
                                    Tuple::ReplaceDst(r, r->dst, v->src);
                                    moved = true;
                                }
                            }
                        }
                    }
                }
                if (moved) {
                    Tuple::MoveBefore(q, mark);
                    q = q->prev;
                }
            }
            p = anchor;
            n--;
        } while (n);
    }

    if (p->prev->opcode == 0x57b)
        p = p->prev;
    if (p->prev->opcode == 0x5a7)
        p = p->prev;
    if (q->prev->opcode == 0x57b)
        q = q->prev;
    if (q->prev->opcode == 0x5a7)
        q = q->prev;

    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(q, label);
    Tuple *branch = Tuple::MakeBranch(0x547, 0, label, 0, 0, Tuple::InsertBefore, p);
    if (!flag)
        return;

    p = startB->next;
    q = startA->next;
    Tuple *s = p->src;
    unsigned base = s->type.bits & 0x1f000;
    if (base == 0x6000 || base == 0x7000) {
        Tuple *mem = q->src;
        int size = mem->type.bits & 0xfff;
        Tuple *constant = Tuple::MakeIntConst(g_103e7358, size);
        Tuple::MakeMbUnary(0x525, p->type, p->src, q->src, constant, Tuple::InsertBefore, branch);
    } else {
        Tuple::MakeUnary(0x510, p->type, p->src, q->src, Tuple::InsertBefore, branch);
    }
    Tuple::InsertAfter(branch, Tuple::MakePragma(0x5a7));
    Tuple::InsertAfter(q, Tuple::MakePragma(0x5a8));
}

// ---- vect.obj: VECT_VectorizeMemoryAccess ----

struct MemCoefficient {
    MemCoefficient *next;                           // 0x00
    Tuple *iv;                                      // 0x04
    int field_8;                                    // 0x08
    int field_c;                                    // 0x0c
    int field_10;                                   // 0x10
    int field_14;                                   // 0x14
    unsigned char field_18;                         // 0x18
    unsigned char field_19;                         // 0x19
    unsigned char field_1a;                         // 0x1a
};

struct MemSubscript {
    MemSubscript *next;                             // 0x00
    MemCoefficient *coefficients;                    // 0x04
    Tuple *field_8;                                 // 0x08
    int field_c;                                    // 0x0c
    char pad_10[0x20];                              // 0x10
    unsigned char field_30[8];                      // 0x30
};

struct InstrHolder {
    char pad_0[0x18];
    Tuple *field_18;                                // 0x18
};

struct IvAux {
    char pad_0[0x20];
    int field_20;                                   // 0x20
};

struct ScopeA {
    char pad_0[0x20];
    struct ScopeB *field_20;                        // 0x20
};

struct ScopeB {
    char pad_0[0x24];
    struct ScopeC *field_24;                        // 0x24
};

struct ScopeC {
    char pad_0[0x20];
    int field_20;                                   // 0x20
};

static __inline bool SameInductionVariable(Tuple *loop, MemCoefficient *coef)
{
    return ((IvAux *)(unsigned)coef->iv->field_24)->field_20 ==
           ((ScopeC *)((ScopeB *)((ScopeA *)(unsigned)loop->field_3c)->field_20)->field_24)->field_20;
}

// @ 0x10175100 open 75% regalloc: whole body present; c2 keeps a, b and the subscript list in stack slots and returns through the coefficient-loop advance; this source keeps them in registers and merges the leaf cases
bool __fastcall VECT_VectorizeMemoryAccess(Tuple *a, Tuple *b, bool *contiguous)
{
    MemSubscript *sub = (MemSubscript *)(unsigned)a->field_14;
    MemSubscript *s = sub;
    *contiguous = false;

    if (sub->next) {
        do {
            for (MemCoefficient *c = s->coefficients; c; c = c->next) {
                if (SameInductionVariable(b, c))
                    return false;
            }
            s = s->next;
        } while (s->next);
    }

    if (sub->field_30[3]) {
        *contiguous = true;
        return true;
    }

    if (!sub->field_30[0]) {
        Tuple *instr = ((InstrHolder *)(unsigned)s->field_8->field_24)->field_18;
        int idx = 0;
        int scale = 0;
        if (instr->opcode == 0x510 || instr->opcode == 0x514) {
            if ((a->type.bits & 0xfff) == 1)
                idx = 1;
        } else if (instr->opcode == 0x52e) {
            Tuple *leaf = instr->src;
            if (leaf->kind == 7 && (leaf->condition & 0x1f) == 0x1f) {
                idx = leaf->field_28;
                scale = leaf->field_2c;
            } else if (leaf->next->kind == 7 && (leaf->next->condition & 0x1f) == 0x1f) {
                idx = leaf->next->field_28;
                scale = leaf->next->field_2c;
            }
            if (leaf->kind == 7) {
                if (leaf->next->kind != 7) {
                    idx = leaf->field_28;
                    scale = leaf->field_2c;
                } else if (leaf->kind != leaf->next->kind) {
                    idx = leaf->next->field_28;
                    scale = leaf->next->field_2c;
                }
            } else if (leaf->next->kind == 7) {
                idx = leaf->next->field_28;
                scale = leaf->next->field_2c;
            } else {
                idx = leaf->field_28;
                scale = leaf->field_2c;
            }
        }
        if (idx != (a->type.bits & 0xfff))
            return false;
    }

    bool moved = false;
    for (MemCoefficient *c = s->coefficients; c; c = c->next) {
        if (c->iv) {
            if (SameInductionVariable(b, c))
                return moved;
            moved = true;
            if (c->field_10)
                return false;
            if (c->field_14)
                return false;
            if (c->field_1a)
                continue;
            *contiguous = true;
        }
    }
    return moved;
}


// ---- fgopt.obj: FgCppDestructorMerge ----

struct DtorMapSorter {
    bool operator()(Tuple *a, Tuple *b) const;
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;

struct tagFLOWGRAPH {
    void *first;                                    // 0x00
    struct tagBLOCK *last;                         // 0x04
};

struct tagBLOCK {
    char pad_0[0x20];
    Tuple *branchTuple;                             // 0x20
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;                           // 0x08
    char pad_c[0xe4 - 0xc];
    int field_e4;                                   // 0xe4
};

#pragma pack(push, 1)
struct UnalignedTupleRef {
    char pad_0[0x37];
    Tuple *target;
};
#pragma pack(pop)

struct DtorA {
    char pad_0[0xc];
    struct DtorB *field_c;                          // 0x0c
};

struct DtorB {
    char pad_0[4];
    struct DtorC *field_4;                          // 0x04
};

struct DtorC {
    char pad_0[4];
    int field_4;                                    // 0x04
    char pad_8[0x34 - 8];
    unsigned char field_34;                         // 0x34
    char pad_35[0x3f - 0x35];
    unsigned char field_3f;                         // 0x3f
};

Tuple *__fastcall AddDestructorGroup(Tuple *t, DtorMap &map);
unsigned char __fastcall CompareDestructors(Tuple *a, Tuple *b);
void __fastcall MergePath(Tuple *a, Tuple *b, int n, bool flag);

// @ 0x10166760 open 80% frame: whole body present; the original aligns the stack with and esp,-8 for an 8-byte-aligned local and calls make_pair out of line, here the map insert and pair are inlined
void __fastcall FgCppDestructorMerge(tagFUNC *func)
{
    if (func->field_e4 & 0x4800000)
        return;
    DtorMap map;
    int index = 0;
    bool flag = Tuple::FindPrevOpcode(func->graph->last->branchTuple, 0x528) != 0;
    Tuple *t = Tuple::FindPrev(func->graph->last->branchTuple, 0x1a);
    if (t) {
        for (Tuple *operand = t->src; operand; operand = operand->next) {
            Tuple *instr = (Tuple *)(unsigned)operand->type.bits;
            if (instr->opcode != 0x547)
                continue;
            Tuple *stmt = instr->prev;
            Tuple *target = (Tuple *)(unsigned)instr->src->field_24;
            if (((UnalignedTupleRef *)target)->target != t)
                continue;
            if (flag) {
                Tuple *p = Tuple::FindPrevInstr(instr);
                if (!p || p->opcode != 0x528)
                    break;
                Tuple *src = p->src;
                if (!((1u << src->kind) & 6))
                    continue;
                DtorA *x = (DtorA *)(unsigned)src->field_24;
                DtorB *y = x->field_c;
                DtorC *z = y->field_4;
                if (!z)
                    continue;
                if (z->field_34 != 1)
                    continue;
                if ((z->field_3f & 0xe) != 2)
                    continue;
                if (z->field_4 != 0)
                    continue;
                stmt = stmt->prev;
            }
            if (stmt->opcode != 0x5a8)
                continue;
            stmt->field_24 = (unsigned short)index;
            index++;
            DtorVec vec;
            map.insert(std::make_pair(t, std::move(vec)));
            Tuple *group = AddDestructorGroup(stmt, map);
            if (group->opcode == 0x5a7)
                continue;
        }
    }
    if (map.size() > 1) {
        for (DtorMap::iterator it = map.begin(); it != map.end(); ) {
            Tuple *key = it->first;
            DtorVec &vec = it->second;
            ++it;
            int best = 0;
            Tuple *bestKey = 0;
            while (it != map.end()) {
                DtorVec &other = it->second;
                unsigned n = (unsigned)vec.size();
                if ((unsigned)other.size() < n)
                    n = (unsigned)other.size();
                int i = 0;
                while ((unsigned)i < n && CompareDestructors(other[i], vec[i]))
                    i++;
                if (i > best) {
                    best = i;
                    bestKey = it->first;
                }
                ++it;
            }
            if (best > 0)
                MergePath(bestKey, key, best, flag);
        }
    }
}
