// Rewrite a candidate after colouring. A region can keep its register, be folded
// back into memory, or lose its last definition when the value is no longer used.
struct tagBLOCK;
struct tagFUNC {
    char field_0[0x48];
    unsigned lineBase;
};
enum tagMEMPOOL { DefaultPool = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
    unsigned bytes() const { return (unsigned short)bits & 0xfff; }
};
struct tagSYM {
    TupleType type;
    char field_4[5];
    unsigned char flags;
    char field_a[2];
    tagSYM *home, *next;
    char field_14[0xc];
    unsigned index;
    unsigned long size;
    long offset;
    char field_2c[0x64 - 0x2c];
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[2];
    TupleType type;
    char field_14[0xc];
    unsigned short line, field_22;
    tagSYM *sym, *reg;
    int field_2c;
    Tuple *src, *dst;
    long memDisp;

    static Tuple *ChangeToSym(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
};

struct BitGroup {
    unsigned start;
    unsigned low, high;
    BitGroup *next;
};
struct tagBV { BitGroup *first; };
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    Tuple *insertAt, *definition;
    tagBLOCK *from, *to;
    unsigned position;
    int field_18;
    unsigned flags;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char field_4[0xc];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses;
    tagSYM *reg;
    tagNCOLLOAD *loads;
    char field_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    char field_c[0xc];
    tagNCOLTUPNUMLIST *uses;
    int field_1c;
    tagBV *stores;
    char field_24[0xc];
    Tuple *loadSrc;
};
struct RewriteState {
    char field_0[0xdcb0];
    unsigned absoluteLine;
    char field_dcb4[8];
    unsigned line;
    char field_dcc0[0xf654 - 0xdcc0];
    Tuple **tuples;
    char field_f658[0x113f4 - 0xf658];
    tagSYM *registers;
};
extern __declspec(thread) RewriteState tls_0;
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_103ea52c;

tagSYM *RegGetSubReg(tagSYM *, int, int);
int MscIsTupCopy(Tuple *, int);
void NColMdInsertMemOprLoad(Tuple *, Tuple *, tagSYM *, tagSYM *);
void NColTupRemove(Tuple *, unsigned, int);
Tuple *NColAttemptToSinkStore(Tuple *, unsigned, tagNCOLREGION *, tagNCOLLIFETIME *, Tuple *);
void NColMdInsertCandLoad(Tuple *, tagSYM *, tagSYM *);
Tuple *NColGetArcInsertPoint(tagNCOLLOAD *, tagFUNC *, tagBLOCK **, tagSYM *);
int NColDefIsAlreadyStored(Tuple *, tagNCOLLIFETIME *, tagNCOLREGION *, unsigned);
void NColMdInsertCandStore(Tuple *, tagSYM *, tagSYM *);
void NColRewriteAppearOnList(Tuple *, Tuple *, tagSYM *, tagSYM *);
void NColRemoveDummyComponentUses(Tuple *, Tuple *, unsigned);
void NColRewriteComponentUses(Tuple *, unsigned);
int NColHasRecalc(unsigned);
unsigned char SbvTestBit(tagBV *, unsigned long);
void NColMdInsertMemOprStore(Tuple *, Tuple *, tagSYM *, tagSYM *);
Tuple *NColFindAppearOnList(Tuple *, tagSYM *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void NColCleanupLoad(tagNCOLLOAD *);

static __forceinline void setLine(Tuple *t, tagFUNC *func)
{
    tls_0.line = t->line;
    if (t->line)
        tls_0.absoluteLine = t->line + func->lineBase;
}

static __forceinline bool needsStore(tagBV *stores, unsigned position)
{
    unsigned base = position & ~63u;
    BitGroup *group = stores->first;
    while (group && group->start < base)
        group = group->next;
    if (!group || group->start != base)
        return false;
    unsigned __int64 mask = BIT_masks[position & 63];
    return ((group->low & (unsigned)mask) | (group->high & (unsigned)(mask >> 32))) != 0;
}

static __forceinline Tuple *findOperand(Tuple *list, tagSYM *sym)
{
    for (; list; list = list->next)
        if (list->kind == 1 && !list->reg && list->sym->home == sym)
            break;
    return list;
}

// The source walk has RegGetSubReg inlined. The destination walk calls it.
static __forceinline tagSYM *sourceRegister(tagSYM *reg, Tuple *operand)
{
    if (reg->type.bytes() == 1)
        return reg;
    int bits = operand->type.bytes() * 8;
    if ((reg->type.bits == g_103ea52c ||
         ((reg->type.bits & 0x1f000) == 0xd000 && reg->type.bytes() <= 16)) && bits <= 32)
        reg = &tls_0.registers[reg->index + 16];
    tagSYM *sym = operand->sym;
    for (tagSYM *part = reg->home; ; part = part->next)
        if (part->size == (unsigned)bits && part->offset == sym->offset * 8 &&
            !((part->type.bits ^ reg->type.bits) & 0x1f000))
            return part;
}

static __forceinline void foldDefinitions(tagNCOLLIFETIME *life, tagNCOLREGION *region,
                                          tagSYM *sym, tagBV *stores)
{
    for (tagNCOLTUPNUMLIST *p = region->defs; p; p = p->next) {
        unsigned pos = p->position;
        Tuple *instr = tls_0.tuples[pos];
        if (!life->uses || !SbvTestBit(stores, pos)) {
            NColTupRemove(instr, pos, 0);
            continue;
        }
        Tuple *dst = NColFindAppearOnList(instr->dst, sym);
        Tuple *memory = life->loadSrc;
        if (!memory) {
            Tuple::ChangeToSym(dst);
            continue;
        }
        tagSYM *original = dst->sym;
        Tuple *replacement = Tuple::ReplaceDstMemOpt(instr, dst, Tuple::Copy(memory, DefaultPool));
        if (original != sym) {
            replacement->type = original->type;
            if (memory->kind == 2)
                replacement->sym = SymMakeEquiv(memory->sym, original->type, original->size, original->offset);
            else
                replacement->memDisp += original->offset;
        }
    }
}

static __forceinline void rewriteDefinition(Tuple *instr, unsigned pos, tagNCOLTUPNUMLIST *def,
        tagNCOLREGION *region, tagNCOLLIFETIME *life, tagSYM *sym, tagSYM *reg, tagBV *stores, tagFUNC *func)
{
    Tuple *operand = findOperand(instr->dst, sym);
    if (operand) {
        if (reg->type.bytes() == 1)
            operand->reg = reg;
        else
            operand->reg = RegGetSubReg(reg, operand->type.bytes() * 8, operand->sym->offset * 8);
    }
    if (needsStore(stores, pos) && !NColDefIsAlreadyStored(instr, life, region, pos)) {
        setLine(instr, func);
        Tuple *where = NColAttemptToSinkStore(instr, pos, region, life, 0);
        if (life->loadSrc)
            NColMdInsertMemOprStore(where, life->loadSrc, sym, reg);
        else
            NColMdInsertCandStore(where, sym, reg);
        return;
    }

    tagNCOLTUPRGN *range = region->ranges;
    if ((!region->uses || (range->start == pos && range->end == pos &&
                           (!range->next || range->next->start > pos + 1))) &&
        (!stores->first || (def == region->defs && !def->next)) &&
        !NColHasRecalc(pos) && !instr->dst->next) {
        NColTupRemove(instr, pos, 1);
        if (!region->uses) {
            for (tagNCOLLOAD *l = region->loads; l; l = l->next)
                NColCleanupLoad(l);
            region->loads = 0;
        }
        return;
    }

    Tuple *store = instr;
    do {
        store = store->next;
    } while (store->opcode == 0x577);
    if ((store->flags & 1) && MscIsTupCopy(store, 0) &&
        store->src->kind == 1 && (store->dst->kind == 6 || store->dst->kind == 2)) {
        // The copy test accepts both memory kinds. Only a direct symbol store can sink here.
        if (store->src->sym == sym && store->dst->kind == 2)
            NColAttemptToSinkStore(instr, pos, region, life, store);
    }
}

static __forceinline void insertLoads(tagNCOLREGION *region, tagNCOLLIFETIME *life,
                                       tagSYM *sym, tagSYM *reg, tagFUNC *func)
{
    for (tagNCOLLOAD *load = region->loads; load; load = load->next) {
        Tuple *where;
        if (load->flags & 1) {
            tagBLOCK *block;
            where = NColGetArcInsertPoint(load, func, &block, reg);
        } else if (load->flags & 8) {
            where = tls_0.tuples[load->position]->next;
            while (!(where->flags & 1) && where->kind != 0x19)
                where = where->next;
        } else if (load->flags & 2) {
            where = tls_0.tuples[load->position - 1]->next;
            // The original tests the two branch kinds with a 32-bit shift.
            while ((where->flags & 1) && !(0xa0000u & (1u << (where->kind & 31))))
                where = where->next;
        } else {
            where = tls_0.tuples[load->position];
        }
        if (load->insertAt)
            where = load->insertAt;
        if (load->flags & 4) {
            Tuple *def = load->definition;
            NColRewriteAppearOnList(def, def->dst, sym, reg);
            def->line = where->line;
            Tuple::InsertBefore(where, def);
            if (!(load->flags & 0xb))
                NColRemoveDummyComponentUses(tls_0.tuples[load->position], def, 0);
            NColRewriteComponentUses(def, load->position);
        } else {
            setLine(where, func);
            if (life->loadSrc)
                NColMdInsertMemOprLoad(where, life->loadSrc, sym, reg);
            else
                NColMdInsertCandLoad(where, sym, reg);
        }
    }
}

// @ 0x10066600 open 91% layout: the memory and subregister paths remain in the main body instead of a cold range
void NColRewriteCandidate(tagNCOLLIFETIME *life, tagFUNC *func)
{
    tagSYM *sym = life->sym;
    tagBV *stores = life->stores;
    for (tagNCOLREGION *region = life->regions; region; region = region->next) {
        if (region->flags & 8) {
            if (!region->uses && !region->defs->next) {
                unsigned pos = region->defs->position;
                if (!SbvTestBit(stores, pos) && !NColHasRecalc(pos))
                    NColTupRemove(tls_0.tuples[pos], pos, 1);
            }
            continue;
        }
        if (region->flags & 1) {
            foldDefinitions(life, region, sym, stores);
            continue;
        }
        if (!region->uses && !region->defs)
            continue;

        tagSYM *reg = region->reg;
        tls_0.registers[reg->home->index].flags |= 0x10;
        tls_0.registers[reg->index].flags |= 0x10;
        for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next)
            rewriteDefinition(tls_0.tuples[d->position], d->position, d,
                              region, life, sym, reg, stores, func);
        for (tagNCOLTUPNUMLIST *u = region->uses; u; u = u->next) {
            Tuple *instr = tls_0.tuples[u->position];
            if (instr->flags & 1) {
                Tuple *operand = findOperand(instr->src, sym);
                if (operand)
                    operand->reg = sourceRegister(reg, operand);
            }
        }
        insertLoads(region, life, sym, reg, func);
        region->flags |= 4;
    }
}
