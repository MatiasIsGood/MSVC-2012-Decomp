// SduReplicateDeftree from sdsu.obj: copies the defining tree of a leaf, or materializes its value
// in a new temp when the tree has a side effect or cannot be replicated
// (2005: c2/sdsu.c line 52).
#include "pool.h"

struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };              // 0x24
    union { int field_28; tagSYM *reg; };                    // 0x28
    union { int field_2c; tagSYM *indirect; };               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    unsigned char field_3c;         // 0x3c
    void set_isGcPtrRef(unsigned char v);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
};

unsigned char __fastcall QuerySideEffectHelper(Tuple *, unsigned char);
int __fastcall cant_replicate(Tuple *);
Tuple *__fastcall SduReplicatePureTree(tagSYM *, Tuple **, Tuple **);
Tuple *__fastcall MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, int, Tuple *);
Tuple *__fastcall MakeTmpVar(TupleType);
Tuple *__fastcall Copy(Tuple *, int);
int __fastcall QueryDefsLeaf(Tuple *, Tuple *);
void __fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
void __fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);

// @ 0x1008cba0 open 89%
Tuple *__fastcall SduReplicateDeftree(Tuple *leaf, Tuple *user, Tuple **first, Tuple **last)
{
    Tuple *sl = leaf;
    Tuple *r;

    if (leaf->kind == 6)             // TK_INDIR: the tree hangs off its base
        sl = leaf->src;
    if (!QuerySideEffectHelper(leaf, 1) && !cant_replicate(leaf)) {
        r = SduReplicatePureTree(sl->sym, first, last);
        if (leaf->kind == 6) {
            r = MakeIndir(leaf->opcode, leaf->type, 0, 0, r, 0, leaf->field_28, leaf->field_3c);
            if (leaf->flags & 0x80)
                r->set_isGcPtrRef(1);
            return r;
        }
    } else {
        Tuple *defdst = sl->sym->def->dst;
        TupleType ty = defdst->type;
        Tuple *tl = MakeTmpVar(ty);
        Tuple *ins = MakeUnary(0x510, ty, tl, defdst, 0, 0);
        *last = ins;
        *first = ins;
        if (leaf->kind == 6) {
            Tuple *m = MakeIndir(leaf->opcode, leaf->type, 0, 0, tl, 0, leaf->field_28, leaf->field_3c);
            if (user != 0) {
                if (QueryDefsLeaf(user, leaf)) {
                    ReplaceDst(user, leaf, m);
                    return Copy(m, 0);
                }
                ReplaceSrc(user, leaf, m);
                m = Copy(m, 0);
            }
            return m;
        }
        r = Copy(tl, 0);
        r->type = leaf->type;
    }
    return r;
}
