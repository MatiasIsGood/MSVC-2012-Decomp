// build: ltcg
// Register uses introduced by folding a load's component operands.
struct tagSYM {
    char pad_0[0xc];
    tagSYM *root;
    char pad_10[0x28];
    unsigned candidate;
    int field_3c;
    unsigned references;
};
struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { MP_8 = 8 };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[0xb];
    unsigned position;                           // +0x18 in a copied source
    unsigned operandFlags;
    int field_20;
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    static Tuple *AppendSrc(Tuple *, Tuple *);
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
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses;
    tagSYM *physreg;
    char pad_20[8];
    unsigned lastUse;
    char pad_2c[0x14];
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    int field_c;
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses, *appears;
    tagBV *field_20, *componentUses;
    char pad_28[0x1c];
    unsigned lastAppear;
    int field_48;
    unsigned flags;
    char pad_50[0xc];
};
struct tagNCOLLOAD {
    char pad_0[0x14];
    unsigned position;
    int field_18;
    unsigned flags;
};
struct BlockData {
    tagBV *liveIn, *liveOut;
    char pad_8[0x2c];
};
struct AllocatorTls {
    char pad_0[0xf640];
    tagNCOLLIFETIME *lifetimes;
    int field_f644;
    BlockData *info;
    int field_f64c;
    unsigned *blockOf;
    Tuple **instructions;
};
__declspec(thread) AllocatorTls tls_0;

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void NColInsertInNumList(tagNCOLTUPNUMLIST **, unsigned);
void NColBreakUpTups(tagNCOLTUPRGN *);
void NColExtendLiveness(tagNCOLLIFETIME *, unsigned);
void NColUpdatePhysregAvail(tagSYM *, tagNCOLREGION *, tagNCOLLIFETIME *, int, int);
int NColMdIsFoldableDef(Tuple *);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
int NColAnySrcMemOprModifiedInLife(Tuple *, tagNCOLLIFETIME *, tagSYM *);
void NColMdFoldDef(Tuple *, Tuple *, Tuple *);

// Kept out of line as in region.cpp and walks.cpp. Their arguments survive the calls.
__declspec(noinline) int NColHasComponents(Tuple *instr)
{
    for (Tuple *t = instr->src; t; t = t->next)
        if (t->kind == 1)
            return 1;
    return 0;
}

__declspec(noinline) void NColRemoveFromTupList(tagNCOLTUPNUMLIST **head, unsigned pos)
{
    tagNCOLTUPNUMLIST *p;
    while ((p = *head) && p->position != pos)
        head = &p->next;
    *head = (*head)->next;
}

// @ 0x10186d20 open 95% layout: even with frame padding, call convention and register choice, c2 skips the second end test with an extra jump and swaps the base and index of two block loads
__declspec(noinline) void NColInsertUse(tagNCOLLIFETIME *life, unsigned pos)
{
    NColInsertInNumList(&life->uses, pos);
    NColInsertInNumList(&life->appears, pos);
    if (pos > life->lastAppear)
        life->lastAppear = pos;

    unsigned last = 0;
    tagNCOLTUPRGN *nearest = 0;
    tagNCOLTUPRGN *range;
    for (range = life->ranges; range; range = range->next) {
        if (pos <= range->end && pos >= range->start)
            break;
        if (pos > range->end && range->end > last) {
            last = range->end;
            nearest = range;
        }
    }

    // Uncolored values can extend along predecessor edges. For a colored
    // value, split the range and mark both ends of the intervening blocks.
    tagNCOLREGION *regions = life->regions;
    if (!range) {
        unsigned firstBlock = tls_0.blockOf[last];
        unsigned lastBlock = tls_0.blockOf[pos];
        if (!regions) {
            if (firstBlock == lastBlock)
                nearest->end = pos;
            else
                NColExtendLiveness(life, pos);
            return;
        }
        nearest->end = pos;
        if (firstBlock != lastBlock) {
            NColBreakUpTups(nearest);
            unsigned bit = life->sym->candidate;
            SbvSetBit(tls_0.info[firstBlock].liveOut, bit);
            SbvSetBit(tls_0.info[lastBlock].liveIn, bit);
            for (unsigned b = firstBlock + 1; b < lastBlock; ++b) {
                SbvSetBit(tls_0.info[b].liveIn, bit);
                SbvSetBit(tls_0.info[b].liveOut, bit);
            }
        }
    }
    if (!regions)
        return;

    tagNCOLREGION *owner = 0;
    last = 0;
    nearest = 0;
    for (tagNCOLREGION *r = regions; r; r = r->next) {
        for (range = r->ranges; range; range = range->next) {
            if (pos <= range->end && pos >= range->start)
                break;
            if (range->end > last && pos > range->end) {
                last = range->end;
                owner = r;
                nearest = range;
            }
        }
        if (range) {
            NColInsertInNumList(&r->uses, pos);
            if (pos > r->lastUse)
                r->lastUse = pos;
            return;
        }
    }
    if (owner) {
        // Only the added interval changes this register's availability.
        tagNCOLREGION added = {0};
        tagNCOLTUPRGN span = {0};
        nearest->end = pos;
        NColBreakUpTups(nearest);
        owner->lastUse = pos;
        NColInsertInNumList(&owner->uses, pos);
        life->flags |= 0x100;
        span.start = last;
        span.end = pos;
        added.ranges = &span;
        // The final stack argument is unused by NColUpdatePhysregAvail.
        NColUpdatePhysregAvail(owner->physreg, &added, life, 1, 0);
    }
}

// @ 0x10186b60 open 88% frame: the aligned frame and block order still leave one shared tuple-table load and different spills
void NColAddComponentUses(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned pos)
{
    unsigned target = load->position;
    Tuple *dest = tls_0.instructions[target];
    int special = (load->flags & 0xb) != 0;
    Tuple *instruction = tls_0.instructions[pos];
    Tuple *next;
    for (Tuple *src = instruction->src; src; src = next) {
        unsigned char kind = src->kind;
        next = src->next;
        if (kind == 1) {
            tagNCOLLIFETIME *component = &tls_0.lifetimes[src->sym->root->candidate];
            if (!special && !component->regions && !component->defs->next) {
                Tuple *def = tls_0.instructions[component->defs->position];
                if (NColMdIsFoldableDef(def) &&
                    NColMdNoFoldBenefit(instruction, def, component->sym, 0) != 0x7fffffff &&
                    !NColHasComponents(def) &&
                    !NColAnySrcMemOprModifiedInLife(def, life, life->sym) &&
                    !NColAnySrcMemOprModifiedInLife(def, component, component->sym)) {
                    // Folding can replace both components of this pair.
                    int restart = (src->operandFlags & 0x80) && next && (next->operandFlags & 0x80);
                    NColMdFoldDef(instruction, src, def);
                    NColRemoveFromTupList(&component->uses, pos);
                    NColRemoveFromTupList(&component->appears, pos);
                    if (restart)
                        next = instruction->src;
                    continue;
                }
            }
            NColInsertUse(component, target);
            if (special)
                component->flags |= 0x10;
            else
                Tuple::AppendSrc(dest, src)->position = pos;
            if (!component->componentUses) {
                tagBV *set = BvAllocPbv(MP_8);
                set->pool = MP_8;
                component->componentUses = set;
            }
            SbvSetBit(component->componentUses, target);
        } else if (kind == 2) {
            ++src->sym->root->references;
        }
    }
}
