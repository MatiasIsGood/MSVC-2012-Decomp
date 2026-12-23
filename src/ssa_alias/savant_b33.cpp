// SSA partially-available and pop peepholes (ssa_alias.obj, 17.00.61030).
// Tuple, block and thread-state layouts are read off the code of that build.

struct tagBLOCK;
struct tagFUNC;
struct tagSYM;

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    int opcode;                                        // 0x08
    unsigned char kind;                                // 0x0c
    unsigned char flags;                               // 0x0d
    unsigned char field_e;                             // 0x0e
    unsigned char condition;                           // 0x0f
    unsigned type_bits;                                // 0x10
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    tagBLOCK *block;                                   // 0x1c
    unsigned short line;                               // 0x20
    unsigned short field_22;                           // 0x22
    union {
        int field_24;                                  // 0x24
        struct {
            unsigned char field_24_byte;
            unsigned char field_25;
            unsigned char field_26;
            unsigned char field_27;
        };
    };
    int field_28;                                      // 0x28
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34
    int field_38;                                      // 0x38
    int field_3c;
    int field_40;
    int field_44;
};

struct tagBLOCK {
    int field_0;
    tagBLOCK *next;                                    // 0x04
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    Tuple *first;                                      // 0x1c
    Tuple *last;                                       // 0x20
};

struct BlockList {
    int field_0;
    tagBLOCK *first;                                   // 0x04
};

struct tagFUNC {
    int pad[2];
    BlockList *blocks;                                 // 0x08
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                                // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    void *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;                                 // 0x20
    char pad_24[0x20];
    unsigned char field_44;                            // 0x44
};

extern const unsigned long RegAttrib[];

// Thread-local state; the compiler reaches it at +8 of the thread block.
struct SsaTls {
    char pad_114c8[0x114c8];
    int partialMode;                                   // 0x114c8
};
extern __declspec(thread) char tls_block[];
#define TLS ((SsaTls *)(tls_block + 8))

void __fastcall SsaPotentialPRE(Tuple *t1, Tuple *t2);

// @ 0x1008eb30 open 81% regalloc: the logic is all reconstructed, but the profiled build keeps block, first and next in stack slots (frame 0x10) and recomputes the kind masks, where this build keeps them in registers; the tls state is also reached at +8 there
void __fastcall SsaGoptPartial(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        Tuple *first = block->first;
        for (Tuple *t = block->last->prev; t != first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            if (t->kind == 0x15) {
                if (t->opcode == 0x555)
                    continue;
            }
            if (t->opcode != 0x577) {
                if (t->opcode == 0x547 || t->opcode == 0x54e || t->opcode == 0x54d || t->opcode == 0x54c)
                    continue;
                if (t->kind == 0x14) {
                    unsigned long op = t->opcode;
                    if (op != 0x574 && op != 0x58f && op != 0x583 && op != 0x571 && op != 0x56f && op != 0x573)
                        continue;
                }
            }
            if (TLS->partialMode && t->field_25 == 0x12)
                continue;
            for (Tuple *src = t->src; src; src = src->next) {
                unsigned char kind = src->kind;
                if ((1u << kind) & 6) {
                    if (kind == 1) {
                        tagSYM *u = (tagSYM *)src->field_28;
                        if (u && u->kind == 1 && (RegAttrib[u->field_20] & 4))
                            continue;
                    }
                } else if (!((1u << kind) & 0x60) && !(t->opcode == 0x529 && kind == 7)) {
                    continue;
                }
                Tuple *p = src->prev;
                if (p) {
                    if ((src->field_14 & 3) == 1)
                        SsaPotentialPRE(src, p->prev);
                    else if (((1u << p->kind) & 0xffe) && (p->field_14 & 3) == 1) {
                        Tuple *q = p->prev;
                        if (q && q->kind != 0x17)
                            q = q->prev;
                        SsaPotentialPRE(p, q);
                    }
                    if ((src->prev->field_14 & 3) == 0)
                        src->prev = src->prev->prev;
                }
                Tuple *d = src->prev;
                if (d && (d->field_14 & 3) == 2) {
                    Tuple *q = d->prev;
                    if (q && q->opcode == 0x529 && q->field_24_byte)
                        src->prev = 0;
                }
            }
            int def = t->field_14;
            if (def & 3)
                continue;
            if (def) {
                Tuple *p = (Tuple *)def;
                if ((p->field_14 & 3) == 2) {
                    Tuple *q = p->prev;
                    if (q && q->opcode == 0x529 && q->field_24_byte)
                        t->field_14 = 0;
                }
            }
        }
    }
}

enum SSACLASS { SSA_ALIASED = 1, SSA_UNALIASED = 2, SSA_OTHER = 3 };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T v; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct tagOPTRENAME {
    int state;                                         // 0x00
    int field_4;                                       // 0x04
    Tuple *field_8;                                    // 0x08
    int field_c;                                       // 0x0c
    int field_10;                                      // 0x10
};

tagOPTRENAME *__fastcall SsaGoptPopDef(Tuple *a, Tuple *b, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaGoptPopAliased(Tuple *t, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaGoptPopTup(Tuple *t, int cls);
tagOPTRENAME *__fastcall SsaGoptProbeTos(Tuple *t, tagBLOCK *block);

// The candidate test every SSA peephole walk shares: not a label, not one of the
// opcodes that carry no definition, and not a memory operand to ignore.
static __forceinline int SsaIsPeepholeCandidate(Tuple *t)
{
    if (t->kind == 0x15 && t->opcode == 0x555)
        return 0;
    if (t->opcode != 0x577) {
        if (t->opcode == 0x547 || t->opcode == 0x54e || t->opcode == 0x54d || t->opcode == 0x54c)
            return 0;
        if (t->kind == 0x14) {
            unsigned long op = t->opcode;
            if (op != 0x574 && op != 0x58f && op != 0x583 && op != 0x571 && op != 0x56f && op != 0x573)
                return 0;
        }
    }
    return 1;
}

// Whether an operand of the instruction being popped may be popped itself.
static __forceinline int SsaGoptPopOperandCandidate(Tuple *p)
{
    unsigned mask = 1u << p->kind;
    if (mask & 6) {
        if (((tagSYM *)p->field_24)->field_18 && p->kind != 1)
            return 0;
    } else if (!(mask & 0x60))
        return 0;
    if (p->kind == 1) {
        tagSYM *u = (tagSYM *)p->field_28;
        if (u && u->kind == 1 && (RegAttrib[u->field_20] & 4))
            return 0;
    }
    return 1;
}

// The cold half of the pop check: the symbol an operand refers to must be
// ready to go (a phi base with nothing left, or a plain scalar operand).
static __forceinline int SsaGoptPopSymReady(Tuple *t)
{
    tagSYM *sym = (tagSYM *)t->field_24;
    if (((tagSYM *)sym->field_c)->field_10)
        return 0;
    unsigned char kind = sym->kind;
    if (!(kind == 3 || kind == 4 || kind == 5 || kind == 6))
        return 0;
    if (!(sym->field_9 & 2))
        return 0;
    if (sym->field_a & 0x80)
        return 0;
    return 1;
}

// @ 0x10169490 open 85%
void __fastcall SsaOptPop(tagBLOCK *block, SSACLASS cls)
{
    Tuple *first = block->first;
    for (Tuple *t = block->last->prev; t != first; t = t->prev) {
        tagOPTRENAME *def;
        if (!(t->flags & 1) || !SsaIsPeepholeCandidate(t)) {
            if (t->kind != 0x15 || t->opcode != 0x555)
                continue;
        } else if (TLS->partialMode && t->field_25 == 0x12) {
            continue;
        }
        if (cls == SSA_ALIASED) {
            def = SsaGoptPopAliased(t, block);
        } else if (cls == SSA_OTHER) {
            def = 0;
            for (Tuple *p = t->dst; p; p = p->next) {
                unsigned mask = 1u << p->kind;
                int m6 = mask & 6;
                if (m6) {
                    if (((tagSYM *)p->field_24)->field_18 && p->kind != 1)
                        continue;
                } else if (!(mask & 0x60)) {
                    continue;
                }
                if (p->kind == 1) {
                    tagSYM *u = (tagSYM *)p->field_28;
                    if (u && u->kind == 1 && (RegAttrib[u->field_20] & 4))
                        continue;
                }
                if (p->field_14 & 3)
                    def = SsaGoptPopDef(p, p, block);
            }
        } else {
            def = SsaGoptPopTup(t, cls);
        }
        if (!def || t->opcode != 0x529)
            continue;
        if (def->field_10)
            continue;
        int probe;
        if (cls == SSA_OTHER) {
            if (!NoCodeGenPass.v) {
                if (t->kind == 1)
                    probe = 1;
                else if (t->kind == 2)
                    probe = SsaGoptPopSymReady(t);
                else
                    continue;
            } else {
                if (t->kind == 1)
                    probe = 1;
                else if (t->kind == 2)
                    probe = ((tagSYM *)t->field_24)->field_44 & 4;
                else
                    continue;
            }
        } else if (cls == SSA_ALIASED) {
            if (!NoCodeGenPass.v) {
                if (t->kind == 1)
                    continue;
                if (t->kind == 2) {
                    tagSYM *sym = (tagSYM *)t->field_24;
                    probe = !(((tagSYM *)sym->field_c)->field_10) &&
                            (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) &&
                            (sym->field_9 & 2) && !(sym->field_a & 0x80);
                } else
                    probe = 1;
            } else {
                if (t->kind == 1)
                    continue;
                if (t->kind == 2)
                    probe = !(((tagSYM *)t->field_24)->field_44 & 4);
                else
                    probe = 1;
            }
        } else {
            probe = 1;
        }
        if (probe) {
            tagOPTRENAME *tos = SsaGoptProbeTos(t, block);
            if (tos)
                --tos->field_10;
        }
    }
}
