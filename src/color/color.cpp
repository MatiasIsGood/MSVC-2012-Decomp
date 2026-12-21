// build: ltcg
// Spilling one global register across the old allocator's live blocks.
struct tagBV { void *head; unsigned char pool; };
struct tagBLOCK;
struct tagSYM;

enum tagMEMPOOL { MEMPOOL_9 = 9 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_0e[2];
    TupleType type;
    char pad_14[4];
    Tuple *prev;
    unsigned flags2;
    unsigned short line, field_22;
    tagSYM *sym;
    tagSYM *reg;
    char pad_2c[4];
    Tuple *src, *dst;

    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static Tuple *ChangeToSym(Tuple *);
    static Tuple *MakeTmpReg(TupleType);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *ReplaceDstVolatile(Tuple *, Tuple *, int, Tuple *, int);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
};

struct tagSYM {
    TupleType type;
    char pad_04[4];
    unsigned char kind, flags;
    char pad_0a[0xa];
    tagSYM *real;                             // 0x14
    Tuple *def;
    char pad_1c[4];
    unsigned long bit;
    char pad_24[4];
    int field_28;
    tagBLOCK *first, *last;
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_04[0x14];
    unsigned flags;
    Tuple *first, *last;
    char pad_24[0x24];
    tagBV *bv48, *bv4c, *bv50;
};

struct tagFUNC {
    char pad_00[0x48];
    unsigned baseLine;
};

struct SpillState {
    char pad_00[0xca1c];
    tagBV *pending;
    char pad_ca20[0x1290];
    unsigned absoluteLine;
    char pad_dcb4[8];
    unsigned line;
};
__declspec(thread) SpillState tls_0;

extern const int RegClass[];
extern const unsigned short g_1001b2f0[];
void __declspec(noreturn) assert(const unsigned short *, int);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
tagBV *BvAllocPbv(tagMEMPOOL);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
Tuple *SduRemoveNoEffect(Tuple *, int);
unsigned long LoMoveOpcode(TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void LoLegalize(Tuple *);
Tuple *MscFixUpAlignmentAndSizeMismatch(Tuple *);
void ColRemoveGlobregFromHashTable(tagSYM *, int);

// The linked version discards the second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    unsigned short line = t->line;
    tls_0.line = line;
    if (t->line)
        tls_0.absoluteLine = func->baseLine + t->line;
}

static __forceinline void DropDefinition(Tuple *t, Tuple *dst, tagBLOCK *block)
{
    for (Tuple *src = t->src; src; src = src->next) {
        if (src->kind != 1)
            continue;
        if (src->reg->kind == 3 && src->reg->def) {
            SduRemoveNoEffect(src->reg->def, 0);
        } else if (src->reg->kind == 2 && !src->reg->real &&
                   RegClass[dst->type.BaseType()] == RegClass[src->type.BaseType()]) {
            if (!tls_0.pending) {
                tagBV *set = BvAllocPbv(MEMPOOL_9);
                set->pool = 9;
                tls_0.pending = set;
            }
            SbvSetBit(tls_0.pending, src->reg->bit);
            src->reg->flags |= 2;
            block->flags |= 0x40000;
        }
    }
    Tuple::Remove(t, 0);
    block->flags |= 0x80000;
}

// @ 0x101b7860 open 93% regalloc: sym stays in edi across the split walk. The original reloads it from the frame and drops arguments 2 and 4 of ReplaceDstVolatile
void __fastcall ColSpill(tagFUNC *func, tagSYM *sym)
{
    tagBLOCK *block = sym->first;
    unsigned long bit = sym->bit;
    int needLegal = 0;
    int needFix = 0;
    for (;; block = block->next) {
        if (!SbvTestBit(block->bv50, bit))
            continue;
        SbvClrBit(block->bv50, bit);
        SbvClrBit(block->bv48, bit);
        SbvClrBit(block->bv4c, bit);
        Tuple *next;
        for (Tuple *t = block->first; t != block->last; t = next) {
            if (t->flags & 1) {
                if (t->opcode == 0x518) {
                    next = t->next;
                    if (t->dst->reg == sym)
                        Tuple::Remove(t, 0);
                    continue;
                }
                if (t->opcode == 0x519) {
                    next = t->next;
                    if (t->src->reg == sym)
                        Tuple::Remove(t, 0);
                    continue;
                }

                for (int pass = 0; pass < 2; ++pass) {
                    for (Tuple *p = !pass ? t->dst : t->src; p; p = p->next) {
                        if (p->kind != 1 || p->reg != sym)
                            continue;
                        if (p->sym->kind == 0xd) {
                            p = GrgChangeRegToImmed(t, p, p->sym);
                            continue;
                        }
                        if (!pass && p->prev && sym->field_28 == 1) {
                            DropDefinition(t, p, block);
                            ColRemoveGlobregFromHashTable(sym, 1);
                            return;
                        }
                        if (p->flags2 & 0x80)
                            needLegal = 1;
                        else if (p->flags2 & 0x20000)
                            assert(g_1001b2f0, 0x1ac);
                        else
                            needFix = 1;

                        Tuple::ChangeToSym(p);
                        if (p->type.Size() > p->sym->type.Size() && !pass) {
                            SetLine(func, t);
                            Tuple *tmp = Tuple::MakeTmpReg(p->type);
                            tmp->sym->def = t;
                            Tuple *move = Tuple::MakeUnary(LoMoveOpcode(p->type), p->sym->type,
                                                           p, tmp, Tuple::InsertAfter, t);
                            if (p->flags2 & 0x100) {
                                Tuple::Volatilize(move, 0);
                                // The old destination is volatile, the new temporary is private.
                                p = Tuple::ReplaceDstVolatile(t, p, 1, tmp, 0);
                            } else {
                                p = Tuple::ReplaceDst(t, p, tmp);
                            }
                            move->dst->type = move->type;
                            move->src->type = move->type;
                            move->src->sym = SymMakeEquiv(move->src->sym, move->type, move->type.Size(), 0);
                        }
                    }
                }
                if (needLegal) {
                    needLegal = 0;
                    SetLine(func, t);
                    LoLegalize(t);
                    block->flags |= 0x80000;
                }
                if (needFix) {
                    needFix = 0;
                    SetLine(func, t);
                    LoLegalize(t);
                    t = MscFixUpAlignmentAndSizeMismatch(t);
                    block->flags |= 0x80000;
                }
            }
            next = t->next;
        }
        if (block == sym->last)
            break;
    }
    ColRemoveGlobregFromHashTable(sym, 1);
}
