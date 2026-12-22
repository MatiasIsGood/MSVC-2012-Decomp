// build: /O2
// A reverse pass over each block, with register candidates represented
// by a distinguished placeholder symbol until assignment.
class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &, const TupleType &);
    unsigned BaseType() const { return (bits >> 12) & 31; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};
extern const TupleType g_103e793c, g_103e7940, g_103e7944;

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};

struct tagSYM;
struct tagPAS { tagPAS *next; tagSYM *sym; };
struct tagGRINFO {
    unsigned id;
    tagBV *aliases;
};
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind, flags;
    tagSYM *root, *nextEquiv;
    char field_14[0x10];
    int size, offset;
    char field_2c[0xc];
    union { tagGRINFO *info; tagPAS *members; };
    tagSYM *parent;
    char field_40[0x24];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[0xa];
    Tuple *prev;
    unsigned operandFlags;
    int field_20;
    union { tagSYM *sym; unsigned pas; };
    union { tagSYM *reg; unsigned indirectPas; };
    int field_2c;
    Tuple *src, *dst;
    unsigned long get_opcode();
    unsigned char get_scopeEntryKill();
    unsigned char get_securitySideEffect();
    static Tuple *ChangeToReg(Tuple *, tagSYM *);
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first, *last;
    char field_24[8];
    tagBV *exposed, *gen, *kill;
    char field_38[0x74];
    void *loop;
};
struct Blocks { tagBLOCK *first; };
struct tagFUNC { char field_0[8]; Blocks *blocks; };
struct GlobalState {
    char field_0[0xdd08];
    int optimize;
    char field_dd0c[0xdf34 - 0xdd0c];
    tagSYM placeholder;
    int field_df98;
    tagSYM **byId;
};
extern __declspec(thread) GlobalState tls_0;

enum tagMEMPOOL { GlobalPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvSetAll(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void CmdFlagOpeq(Tuple *);
int ItfPasDirection(Tuple *, Tuple *);
tagPAS *ItfGetPas(unsigned);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
int MscCanReplaceMemWithReg(Tuple *, Tuple *, tagSYM *, int);

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(GlobalPool);
    set->pool = GlobalPool;
    return set;
}

static __forceinline void IncludeSet(tagBV *set, tagBV *other)
{
    if (!set->head) {
        SbvCopy(set, other);
        return;
    }
    tagSBV **link = &set->head;
    tagSBV *p = set->head;
    tagSBV *q = other->head;
    while (p && q) {
        if (p->firstBit >= q->firstBit) {
            if (p->firstBit > q->firstBit) {
                tagSBV *node = SbvAlloc(set);
                node->next = p;
                node->firstBit = q->firstBit;
                *link = p = node;
            }
            p->bits |= q->bits;
            q = q->next;
        }
        link = &p->next;
        p = *link;
    }
    while (q) {
        tagSBV *node = SbvAlloc(set);
        node->firstBit = q->firstBit;
        node->bits = q->bits;
        *link = node;
        link = &node->next;
        q = q->next;
    }
}

static __forceinline tagSBV *LowerBound(tagBV *set, unsigned first)
{
    tagSBV *node = set->head;
    while (node && node->firstBit < first)
        node = node->next;
    return node;
}

static __forceinline bool IsSet(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV *node = LowerBound(set, first);
    return node && node->firstBit == first && (node->bits & BIT_masks[bit & 63]);
}

static __forceinline void RemoveBit(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV *node = LowerBound(set, first);
    if (node && node->firstBit == first) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(set, node);
    }
}

static __forceinline void AddBit(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV **link = &set->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        node = SbvAlloc(set);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

static __forceinline void ExcludeSet(tagBV *set, tagBV *other)
{
    tagSBV *p = set->head, *q = other->head;
    while (p && q) {
        if (p->firstBit < q->firstBit) {
            p = p->next;
        } else if (p->firstBit > q->firstBit) {
            q = q->next;
        } else {
            p->bits &= ~q->bits;
            q = q->next;
            tagSBV *node = p;
            p = p->next;
            if (!node->bits)
                SbvFreeNode(set, node);
        }
    }
}

// A kind-12 entry names one subsidiary list. Resume its outer list
// once the individual symbols have contributed their alias sets.
static __forceinline void KillAliases(unsigned index, tagBV *gen, tagBV *kill)
{
    tagPAS *p = ItfGetPas(index);
    tagPAS *outer = 0;
    while (p) {
        tagSYM *sym = p->sym;
        if (sym->kind == 12) {
            outer = p;
            p = sym->members;
            if (!p) {
                p = outer->next;
                continue;
            }
            sym = p->sym;
        }
        if (sym->info && sym->info->aliases) {
            IncludeSet(kill, sym->info->aliases);
            ExcludeSet(gen, sym->info->aliases);
        }
        p = p->next;
        if (!p && outer) {
            p = outer->next;
            outer = 0;
        }
    }
}

// Writes invalidate the other members whose storage overlaps the write.
static __forceinline void KillOverlaps(tagSYM *sym, tagBV *gen, tagBV *kill)
{
    tagSYM *member = sym->root;
    if (!member->nextEquiv)
        return;
    for (; member; member = member->nextEquiv) {
        if (member != sym && sym->offset < member->offset + member->size &&
            member->offset < sym->offset + sym->size && member->info && member->info->id) {
            SbvSetBit(kill, member->info->id);
            SbvClrBit(gen, member->info->id);
        }
    }
}

static __forceinline bool WideType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e793c) ||
           TupleType::EquivType(type, g_103e7940) ||
           TupleType::EquivType(type, g_103e7944) ||
           (type.BaseType() == 12 && type.Size() <= 16) ||
           (type.BaseType() == 13 && type.Size() <= 16) ||
           (type.BaseType() == 14 && type.Size() <= 16);
}

static __forceinline bool KillsAll(Tuple *t)
{
    if (t->kind != 0x14 && t->opcode != 0x548 && t->opcode != 0x54a)
        return false;
    if (t->opcode < 0x57e && t->opcode >= 0x577)
        return false;
    switch (t->opcode) {
    case 0x548: case 0x56f: case 0x571: case 0x573: case 0x575:
    case 0x576: case 0x57e: case 0x586: case 0x587: case 0x589:
        return true;
    }
    return false;
}

// @ 0x100d1e80 open 91% layout: destinations 6 and 11 duplicate the alias walk, and the frame is four bytes smaller
void ReachingOccurGenKill(tagFUNC *func, int lastId)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        tagBV *exposed = NewSet();
        tagBV *gen = NewSet();
        tagBV *kill = NewSet();
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            if (KillsAll(t)) {
                SbvSetAll(kill, lastId + 1);
                SbvFreeList(gen);
            }

            // Process writes before reads when walking backwards. A first
            // register occurrence in this block also goes into exposed.
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                switch (dst->kind) {
                case 1: {
                    dst->operandFlags &= ~15u;
                    if (!dst->reg || dst->reg != &tls_0.placeholder)
                        break;
                    tagSYM *sym = dst->sym;
                    if (sym->parent)
                        sym = sym->parent;
                    unsigned id = sym->info->id;
                    tls_0.byId[id] = sym;
                    if (!SbvTestBit(kill, id)) {
                        AddBit(exposed, id);
                        AddBit(kill, id);
                    }
                    RemoveBit(gen, id);
                    KillOverlaps(sym, gen, kill);
                    break;
                }
                case 2: {
                    tagSYM *sym = dst->sym;
                    if (sym->info && sym->info->id) {
                        unsigned opcode = t->opcode;
                        if ((dst->operandFlags & 0x100) || opcode == 0xae || opcode == 0xad) {
                            SbvSetBit(kill, sym->info->id);
                            SbvClrBit(gen, sym->info->id);
                        } else {
                            if (!(t->get_opcode() == 0x577 && t->get_scopeEntryKill()) &&
                                !(t->get_opcode() == 0x577 && t->get_securitySideEffect()) &&
                                MscCanReplaceMemWithReg(t, dst, sym, 0) && opcode != 0x577) {
                                Tuple::ChangeToReg(dst, &tls_0.placeholder);
                                dst->operandFlags &= ~15u;
                            }
                            unsigned id = sym->info->id;
                            tls_0.byId[id] = sym;
                            if (!SbvTestBit(kill, id)) {
                                if (dst->kind == 1)
                                    SbvSetBit(exposed, id);
                                SbvSetBit(kill, id);
                            }
                            SbvClrBit(gen, id);
                        }
                    }
                    KillOverlaps(sym, gen, kill);
                    break;
                }
                case 6:
                    KillAliases(dst->indirectPas, gen, kill);
                    break;
                case 11: {
                    unsigned index = dst->pas;
                    if (ItfPasDirection(t, dst) != -1)
                        KillAliases(index, gen, kill);
                    break;
                }
                }
            }
            if (t->opcode == 0x518)
                continue;
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind == 1) {
                    if (!src->reg)
                        continue;
                    src->operandFlags &= ~15u;
                    if (src->reg != &tls_0.placeholder)
                        continue;
                    tagSYM *sym = src->sym;
                    if (sym->parent)
                        sym = sym->parent;
                    unsigned id = sym->info->id;
                    tls_0.byId[id] = sym;
                    if (sym->kind == 13 && !(sym->flags & 0x10) && (!block->loop || !tls_0.optimize)) {
                        src = GrgChangeRegToImmed(t, src, sym);
                        continue;
                    }
                    if (!IsSet(kill, id))
                        AddBit(exposed, id);
                    AddBit(gen, id);
                } else if (src->kind == 2) {
                    tagSYM *sym = src->sym;
                    if (!MscCanReplaceMemWithReg(t, src, sym, 0))
                        continue;
                    tagSYM *parent = sym->parent;
                    if (parent && parent->size >= 16 && WideType(parent->type) &&
                        parent->offset <= sym->offset && parent->offset + parent->size >= sym->offset + sym->size &&
                        sym->offset == parent->offset)
                        sym = parent;
                    if (!sym->info || !sym->info->id || (src->operandFlags & 0x100))
                        continue;
                    Tuple::ChangeToReg(src, &tls_0.placeholder);
                    src->operandFlags &= ~15u;
                    unsigned id = sym->info->id;
                    tls_0.byId[id] = sym;
                    if (!SbvTestBit(kill, id))
                        SbvSetBit(exposed, id);
                    SbvSetBit(gen, id);
                }
            }
            CmdFlagOpeq(t);
        }
        block->exposed = exposed;
        block->gen = gen;
        block->kill = kill;
    }
}
