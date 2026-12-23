// Reconstructions for batch 60: PpCanPropagateForward (ssapeepscommon.obj),
// CleanSsaMdIsRedundantLoad (ssapeeps.obj) and SsaLoptRenameRval (ssa_alias.obj).

struct TupleType;
class Tuple;
struct tagSYM;
struct tagBLOCK;
struct tagBV;

// ---------------------------------------------------------------------------------------------------------------
// Types shared by the three functions.

enum TyBaseType { TYBASE_0 = 0 };
enum TyFEAlign { TYFE_0 = 0 };
enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    union {
        struct { unsigned short type; unsigned short field_2; };   // 0x00: low 12 bits: size, bits 12-16: base type
        unsigned bits;
    };
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                                 // 0x08
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    char pad_b;
    tagSYM *field_c;                                    // 0x0c
    int field_10;                                       // 0x10
    char pad_14[0x20 - 0x14];
    unsigned field_20;                                  // 0x20
    int field_24;                                       // 0x24
    int field_28;                                       // 0x28
    char pad_2c[0x44 - 0x2c];
    unsigned char field_44;                             // 0x44
};

struct BitWord { unsigned low; unsigned high; };
struct tagBV { BitWord *words; };

struct tagARC {
    void *field_0;                                      // 0x00
    tagARC *next;                                       // 0x04
    tagBLOCK *child;                                    // 0x08
};

struct tagBLOCK {
    tagBLOCK *field_0;                                  // 0x00: link walked when the visit marks are cleared
    tagBLOCK *next;                                     // 0x04
    tagARC *arcs;                                       // 0x08: outgoing arcs
    char pad_c[0x18 - 0xc];
    int flags;                                          // 0x18
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0x9c - 0x24];
    tagBV *dom;                                         // 0x9c: dominator bit vector
    char pad_a0[0xb8 - 0xa0];
    unsigned bitNumber;                                 // 0xb8
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    unsigned field_14;                                  // 0x14
    union { Tuple *prev; unsigned field_18; };           // 0x18
    int field_1c;                                       // 0x1c
    unsigned field_20;                                  // 0x20
    union { void *field_24; tagSYM *inlineOp; tagSYM *sym; };  // 0x24
    union { tagSYM *reg; int field_28; };                // 0x28
    union { tagBLOCK *block; int field_2c; };            // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    Tuple *get_dst();
    Tuple *get_src();
    void set_ssa_DefNo(unsigned value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *PrependSrc(Tuple *t, Tuple *src);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static void Free(Tuple *t);
};

struct SsaTlsBlock {
    char pad_0[0x11460];
    void **table11460;                                  // 0x11460: rename table by hash
    void **table11464;                                  // 0x11464
    void **table11468;                                  // 0x11468
    char pad_1146c[0x11490 - 0x1146c];
    void **hash11490;                                   // 0x11490: symbol hash buckets
    char pad_11494[0x114a0 - 0x11494];
    int count114a0;                                     // 0x114a0
    char pad_114a4[0x114b8 - 0x114a4];
    int flag114b8;                                      // 0x114b8
    char pad_114bc[0x11cc4 - 0x114bc];
    int field_11cc4;                                    // 0x11cc4: non-zero during the SSA peephole pass
    char pad_11cc8[0x11cd0 - 0x11cc8];
    void **tupleTable;                                  // 0x11cd0: def number -> Tuple *
    unsigned *setTable;                                 // 0x11cd4
    char pad_11cd8[0x123e8 - 0x11cd8];
    void **setMembers;                                  // 0x123e8
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;                                   // __tls_index: the module's TLS slot
#define TLS ((SsaTlsBlock *)((unsigned *)__readfsdword(0x2c))[tls_index])

extern const unsigned long long BIT_masks[];
extern const unsigned long long g_100013b4[];
extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern TupleType g_103e7368;

// ---------------------------------------------------------------------------------------------------------------
// Helpers of the SSA peepholes and of the SSA rename.

Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
Tuple *__fastcall ItfDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall MscIsTupCopy(Tuple *t, int arg);
int __fastcall CleanSsaProveDef1Eq2(unsigned a, unsigned b, unsigned width, unsigned bits);
int __fastcall CleanSsaProveDef1EqLeaf(unsigned def, unsigned width, unsigned val, Tuple *leaf);
unsigned __fastcall MapOpcode(unsigned opcode);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);

// Whether the tuple is a register operand (or directly reads/writes one).
static __forceinline bool IsRenameReg(Tuple *t)
{
    if (t->kind == 1 && t->reg && t->reg->kind == 1)
        return true;
    if (t->kind == 6) {
        if (t->src && t->src->kind == 1 && t->src->reg && t->src->reg->kind == 1)
            return true;
        if (t->dst && t->dst->kind == 1 && t->dst->reg && t->dst->reg->kind == 1)
            return true;
    }
    return false;
}

// @ 0x100dcb00 open 77% regalloc: the switch cases, shared tail and type tests are reconstructed, but the build keeps 0x18 of locals against 0x10 and puts the switch tables in .rdata where the original has them inline in .text
int __fastcall PpCanPropagateForward(Tuple *t1, Tuple *t2, Tuple *t3)
{
    if ((1 << t1->kind) & 0x180)
        return 1;
    if (t3->opcode == 0x529 || t3->opcode == 0x52a)
        return 0;
    if (TLS->field_11cc4 == 0 && t1->kind == 1 && t1->reg && t1->reg->kind == 1) {
        unsigned base = (t1->type.bits >> 12) & 0x1f;
        if (base == 6 || base == 7)
            return 0;
        tagSYM *inl = t1->inlineOp;
        if (inl->field_c->field_10 != 0)
            return 0;
        if (inl->kind == 1)
            return 0;
        Tuple *def;
        if (!PpSsaFindDef(t1, &def))
            return 0;
        if (((tagSYM *)def->inlineOp)->kind == 1)
            return 0;
        if (t2->block != t3->block)
            return 0;
        return ItfDefInRange(t2, t3->prev, t1) != 0;
    }

    int check = 0;
    switch (t2->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143: case 0x15f:
    case 0x326: case 0x327: case 0x32a: case 0x32b: case 0x344: case 0x345:
        check = 1;
        break;
    case 0x152: case 0x33c: {
        const TupleType *a = &t2->src->type;
        const TupleType *b = &t2->dst->type;
        unsigned abase = (a->bits >> 12) & 0x1f, awidth = a->type & 0xfff;
        unsigned bbase = (b->bits >> 12) & 0x1f, bwidth = b->type & 0xfff;
        check = (TupleType::EquivType(*a, g_103e7370) ||
                 TupleType::EquivType(*a, g_103e736c) ||
                 TupleType::EquivType(*a, g_103e7368) ||
                 ((abase == 0xc || abase == 0xd || abase == 0xe) && awidth <= 16)) &&
                (TupleType::EquivType(*b, g_103e7370) ||
                 TupleType::EquivType(*b, g_103e736c) ||
                 TupleType::EquivType(*b, g_103e7368) ||
                 ((bbase == 0xc || bbase == 0xd || bbase == 0xe) && bwidth <= 16)) &&
                (t2->type.type & 0xfff) < 16;
        break;
    }
    case 0x155: case 0x15a: case 0x33e: case 0x342:
        check = (t2->type.type & 0xfff) < 16;
        break;
    }
    Tuple *p = t2;
    if (check && t2->src->kind == 1 && (t2->dst->kind == 6 || t2->dst->kind == 2))
        p = t2->next;

    Tuple *t3first = t3;
    tagBLOCK *block = t2->block;
    if (block == t3->block) {
        while (t3->opcode != 0x529 && t3->opcode != 0x52a) {
            if (p == t3 || t3->opcode == 0x51b)
                return PpSsaDefInRange(p, t3, t1) != 0;
            t3 = t3->prev;
        }
    }
    if (PpSsaDefInRange(p, block->last, t1))
        return 0;
    if (t3->opcode != 0x51b && !(TLS->field_11cc4 == 0 && IsRenameReg(t1)))
        t3 = t3->prev;
    if (PpSsaDefInRange(t3first->block->first, t3, t1))
        return 0;
    if (TLS->field_11cc4 != 0) {
        for (tagBLOCK *q = block->field_0; q; q = q->field_0)
            q->flags &= ~0x100000;
        for (tagBLOCK *q = block->next; q; q = q->next) {
            BitWord *w = &q->dom->words[block->bitNumber >> 6];
            if (((unsigned)BIT_masks[block->bitNumber & 63] & w->low) |
                ((unsigned)g_100013b4[block->bitNumber & 63] & w->high))
                q->flags &= ~0x100000;
        }
    } else {
        for (tagBLOCK *q = block->field_0; q; q = q->field_0)
            q->flags &= ~0x100000;
    }
    block->flags |= 0x100000;
    for (tagARC *arc = t3first->block->arcs; arc; arc = arc->next) {
        tagBLOCK *child = arc->child;
        if (child->flags & 0x100000)
            continue;
        if (!PpCanPropagateForwardStep(t1, child))
            return 0;
    }
    return 1;
}

// @ 0x1013f110 open 84% regalloc: all three prover loops and the rename tail are reconstructed, but the build merges the four TLS lookups and keeps the 0xfff mask as an immediate where the original keeps it in a register
int __fastcall CleanSsaMdIsRedundantLoad(Tuple *t, tagBLOCK *block, unsigned *defs)
{
    unsigned defA = 0;
    int proved = 0;

    switch (t->opcode) {
    case 0x13b: {
        Tuple *dst = t->dst;
        if (dst->kind == 1 && t->src->kind == 1) {
            unsigned char *tls8 = (unsigned char *)TLS + 8;
            unsigned *sets = (unsigned *)(tls8 + 0x11ccc);
            unsigned a = sets[dst->reg->field_c->field_20];
            unsigned b = sets[t->src->reg->field_c->field_20];
            unsigned valB = defs[b];
            defA = defs[a];
            if (defA == -1 || defA == 0 || valB == -1 || valB == 0)
                return 0;
            for (int i = 0; i < 15; i++) {
                if (defs[i] == -1 || defs[i] == 0)
                    continue;
                if (CleanSsaProveDef1Eq2(0xfff, dst->type.type & 0xfff, valB, defA)) {
                    proved = 1;
                    break;
                }
            }
        } else if (t->src->kind == 7) {
            if (dst->kind == 1 && dst->reg && dst->reg->kind == 1) {
                unsigned char *tls8 = (unsigned char *)TLS + 8;
                unsigned *sets = (unsigned *)(tls8 + 0x11ccc);
                defA = defs[sets[dst->reg->field_c->field_20]];
                if (defA == -1 || defA == 0)
                    return 0;
                for (int i = 0; i < 15; i++) {
                    if (defs[i] == -1 || defs[i] == 0)
                        continue;
                    if (CleanSsaProveDef1EqLeaf(((unsigned *)(tls8 + 0x123e0))[defs[i]],
                                               dst->type.type & 0xfff, defA, t->src)) {
                        proved = 1;
                        break;
                    }
                }
            } else if (MscIsTupCopy(t, (int)dst)) {
                if (t->get_dst()->kind == 1)
                    t->get_src();
                return 0;
            } else {
                return 0;
            }
        } else if (MscIsTupCopy(t, (int)dst)) {
            if (t->get_dst()->kind == 1)
                t->get_src();
            return 0;
        } else {
            return 0;
        }
        break;
    }
    case 0x2b5: {
        Tuple *s = t->src;
        if (s->kind != 1 || !s->reg || s->reg->kind != 1)
            return 0;
        Tuple *n = s->next;
        if (n->kind != 1 || !n->reg || n->reg->kind != 1 || s->reg != n->reg)
            return 0;
        unsigned char *tls8 = (unsigned char *)TLS + 8;
        unsigned *sets = (unsigned *)(tls8 + 0x11ccc);
        defA = defs[sets[s->reg->field_c->field_20]];
        if (defA == -1 || defA == 0)
            return 0;
        TupleType type;
        type.Init((TyBaseType)n->reg->field_20, 2, (TyFEAlign)(t->dst->type.type & 0xfff));
        Tuple *c = Tuple::MakeIntConst(type, 0);
        for (int i = 0; i < 15; i++) {
            if (defs[i] == -1 || defs[i] == 0)
                continue;
            if (CleanSsaProveDef1EqLeaf(((unsigned *)(tls8 + 0x123e0))[defs[i]],
                                       t->dst->type.type & 0xfff, defA, c)) {
                proved = 1;
                break;
            }
        }
        Tuple::Free(c);
        if (!proved)
            return 0;
        break;
    }
    case 0x154: case 0x159: case 0x33e: case 0x342: {
        if (!MscIsTupCopy(t, (int)block))
            return 0;
        Tuple *dst = t->dst;
        if (dst->kind == 1 && t->src->kind == 1) {
            unsigned char *tls8 = (unsigned char *)TLS + 8;
            unsigned *sets = (unsigned *)(tls8 + 0x11ccc);
            unsigned a = sets[dst->reg->field_c->field_20];
            unsigned b = sets[t->src->reg->field_c->field_20];
            unsigned valB = defs[b];
            defA = defs[a];
            if (defA == -1 || defA == 0 || valB == -1 || valB == 0)
                return 0;
            for (int i = 16; i < 0x1f; i++) {
                if (defs[i] == -1 || defs[i] == 0)
                    continue;
                if (CleanSsaProveDef1Eq2(0xfff, dst->type.type & 0xfff, valB, defA)) {
                    proved = 1;
                    break;
                }
            }
        } else {
            if (t->get_dst()->kind == 1)
                t->get_src();
            return 0;
        }
        break;
    }
    default:
        return 0;
    }
    if (proved) {
        t->opcode = MapOpcode(0x53f);
        Tuple *copy = Tuple::Copy(((Tuple **)((char *)TLS + 8 + 0x11cc8))[defA], MEMPOOL_0);
        copy->field_14 &= ~3u;
        copy->set_ssa_DefNo(0);
        copy->field_18 = (unsigned)((Tuple **)((char *)TLS + 8 + 0x11cc8))[defA];
        SsaRemoveAllUses(t);
        Tuple::PrependSrc(t, copy);
        SsaAddAllUses(t);
        return 1;
    }
    return 0;
}



// ---------------------------------------------------------------------------------------------------------------
// SsaLoptRenameRval: the SSA rename of one rval.

enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };

struct tagOPTRENAME {
    int state;                                          // 0x00
    int field_4;                                        // 0x04: block
    Tuple *field_8;                                     // 0x08: the renamed tuple
    int field_c;                                        // 0x0c
    int field_10;                                       // 0x10
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

char *__fastcall getmem(unsigned fixed, unsigned size);
tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaOptCheckAssociateDef(tagOPTRENAME *def, Tuple *t, Tuple *t2, tagBLOCK *block, int kind);
int __fastcall SsaOptHshLeaf(Tuple *t);
int __fastcall SsaOptIsAliasedRenameCandidate(Tuple *t);
int __fastcall GrgIsDummyGlobreg(tagSYM *sym);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SsaOptWireRvalUse(Tuple *a, Tuple *b, int n, tagBLOCK *block, tagOPTRENAME *ren);

// @ 0x1005d060 open 74% regalloc: the rename walk, the hash bucket hunt and the recursive descent are reconstructed, but the build needs 0x20 of locals against 0x14 and assigns the parameters to different registers
void __fastcall SsaLoptRenameRval(Tuple *t1, Tuple *t2, tagBLOCK *block, SSACLASS cls)
{
    unsigned char *tls = (unsigned char *)((unsigned *)__readfsdword(0x2c))[tls_index];
    tagOPTRENAME *ren;
    int hash;
    int push = 0;

    if (cls == SSACLASS_ONE || cls == SSACLASS_TWO)
        push = 1;
    if (t1->field_18 != 0 || (t1->field_14 & 3) != 0)
        return;

    switch (t2->opcode) {
    case 0x16d: {
        Tuple *src = t2->src;
        Tuple *n = src->next;
        if (n->kind != 7 || t1 != src)
            break;
        if (n->field_28 == -1 && n->field_2c == -1)
            return;
        unsigned w = t2->type.type & 0xfff;
        if (w == 4 && n->field_28 == -1 && n->field_2c == 0)
            return;
        if (w == 2 && n->field_28 == 0xffff && n->field_2c == 0)
            return;
        break;
    }
    case 0x1ff: case 0x21b: case 0x2b5: case 0x2b6: case 0x2b7:
    case 0x3cc: case 0x3e8: case 0x3e9: {
        Tuple *src = t2->src;
        if (src->kind != 1 || !src->reg || src->reg->kind != 1)
            break;
        Tuple *n = src->next;
        if (n->kind != 1 || !n->reg || n->reg->kind != 1)
            break;
        if (src->reg->field_20 != n->reg->field_20)
            break;
        if (t1 == src || t1 == src->next)
            return;
        break;
    }
    }

    if ((1 << t1->kind) & 0x60) {
        if (cls == SSACLASS_TWO) {
            if (t1->src)
                SsaLoptRenameRval(t1->src, t2, block, SSACLASS_TWO);
            if (t1->dst)
                SsaLoptRenameRval(t1->dst, t2, block, SSACLASS_TWO);
        } else {
            if (t1->src && SsaOptIsAliasedRenameCandidate(t1->src))
                SsaLoptRenameRval(t1->src, t2, block, cls);
            if (t1->dst && SsaOptIsAliasedRenameCandidate(t1->dst))
                SsaLoptRenameRval(t1->dst, t2, block, cls);
        }
    }

    hash = SsaOptHshLeaf(t1);
    unsigned char kind = t1->kind;

    void **table = (void **)*(void **)(tls + 0x11464);
    if (kind == 2) {
        tagSYM *s = t1->sym;
        int slow;
        if (NoCodeGenPass)
            slow = (s->field_44 & 4) == 0;
        else
            slow = s->field_c->field_10 == 0 &&
                   (s->kind == 3 || s->kind == 4 || s->kind == 5 || s->kind == 6) &&
                   !((s->field_9 & 2) && (s->field_a & 0x80));
        if (slow) {
            if (t1->flags & 1 || kind == 5)
                table = (void **)*(void **)(tls + 0x11468);
            else
                table = (void **)*(void **)(tls + 0x11460);
        }
    } else if (kind != 1) {
        table = (void **)*(void **)(tls + 0x11460);
    }

    ren = (tagOPTRENAME *)table[hash];
    if (ren && ren->state != 3) {
        Tuple *def = ren->field_8;
        if ((def->field_14 & 3) == 2 && def->field_18 && ((Tuple *)def->field_18)->opcode == 0x529) {
            if (push)
                SsaOptPushDefRename(t2, SSA_CONTEXT_ONE, t1, hash, block);
        }
        unsigned bit = ((tagBLOCK *)ren->field_4)->bitNumber;
        BitWord *w = &block->dom->words[bit >> 6];
        if (((unsigned)BIT_masks[bit & 63] & w->low) | ((unsigned)g_100013b4[bit & 63] & w->high)) {
            if (*(int *)(tls + 0x114b8))
                ren = SsaOptCheckAssociateDef(ren, t1, t2, block, hash);
            if (ren) {
                bit = ((tagBLOCK *)ren->field_4)->bitNumber;
                w = &block->dom->words[bit >> 6];
                if (((unsigned)BIT_masks[bit & 63] & w->low) | ((unsigned)g_100013b4[bit & 63] & w->high)) {
                    if ((Tuple *)t1->field_18 != ren->field_8) {
                        t1->field_18 = (unsigned)ren->field_8;
                        ren->field_10++;
                    }
                }
            }
            return;
        }
        if ((t1->field_14 & 3) == 1)
            return;
        SsaOptPushDefRename(t2, SSA_CONTEXT_ONE, t1, hash, block);
        return;
    }

    if (kind == 2) {
        tagSYM *s = t1->sym;
        tagSYM *base = 0;
        if (!(s->field_c->field_10 != 0 ||
              ((s->kind == 3 || s->kind == 4 || s->kind == 5 || s->kind == 6) &&
               (s->field_9 & 2) && (s->field_a & 0x80))))
            base = s->field_c;
        if (base) {
            for (tagSYM *p = base; p; p = (tagSYM *)p->field_10) {
                if (p->field_28 > s->field_28)
                    continue;
                if (p->field_24 + p->field_28 < s->field_24 + s->field_28)
                    continue;
                unsigned off = (p->field_c->field_20 % 0xd3) * 4;
                unsigned entry = *(unsigned *)(*(char **)(tls + 0x11490) + off);
                while (entry) {
                    tagOPTRENAME *r2 = 0;
                    if (*(int *)(tls + 0x114b8) == 0) {
                        if (((tagSYM *)*(unsigned *)(entry + 8))->field_20 != p->field_20) {
                            entry = *(unsigned *)entry;
                            continue;
                        }
                        if (((tagSYM *)*(unsigned *)(entry + 8))->kind != p->kind) {
                            entry = *(unsigned *)entry;
                            continue;
                        }
                    }
                    r2 = ((tagOPTRENAME **)*(void **)(tls + 0x11464))[*(unsigned *)(entry + 4)];
                    if (!r2) {
                        entry = *(unsigned *)entry;
                        continue;
                    }
                    if (r2->state == 3) {
                        entry = *(unsigned *)entry;
                        continue;
                    }
                    if (FbvTestBit(block->dom, ((tagBLOCK *)r2->field_4)->bitNumber)) {
                        SsaOptWireRvalUse(t1, t2, *(unsigned *)(entry + 4), block, r2);
                        return;
                    }
                    entry = *(unsigned *)entry;
                }
                {
                    char *mem = getmem(0x17, 0xc);
                    int id = ++*(int *)(tls + 0x114a0);
                    *(int *)(mem + 4) = id;
                    *(void **)(mem + 8) = *(int *)(tls + 0x114b8) ? s->field_c : s;
                    *(unsigned *)mem = *(unsigned *)(*(char **)(tls + 0x11490) + off);
                    *(unsigned *)(*(char **)(tls + 0x11490) + off) = (unsigned)mem;
                    tagOPTRENAME *r2 = ((tagOPTRENAME **)*(void **)(tls + 0x11464))[id];
                    if (r2 && r2->state != 3 &&
                        FbvTestBit(block->dom, ((tagBLOCK *)r2->field_4)->bitNumber)) {
                        SsaOptWireRvalUse(t1, t2, id, block, r2);
                        return;
                    }
                }
            }
        }
    }
    if (push)
        SsaOptPushDefRename(t2, SSA_CONTEXT_ONE, t1, hash, block);
}

