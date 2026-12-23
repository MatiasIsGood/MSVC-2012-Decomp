// build: /O2
// @ 0x100bcd90 open 93% layout: the original was built with a profile, so its memref handler is split into a
// cold piece (25 bytes, 0x102be065) and the dst scan reuses esi; this build keeps the handler inline in the
// src loop, reuses edx for the dst scan and rotates the loop. prove_layout refuses (cold piece differs).
// tuple.obj: walk an instruction's source list, giving each memory reference
// operand's registers the same treatment as Tuple::AppendSrcMemRefRegs.

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[10];
    Tuple *prev;
    unsigned operandFlags;
    char field_20[16];
    Tuple *src, *dst;

    static Tuple *UseLeaf(Tuple *);
    static Tuple *AppendMemRefReg(Tuple *, Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
};

// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline unsigned MemRefMask(const Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned LeafKindMask(const Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// Put src at the end of instr's source list unless it is already there.
static __forceinline void AppendOnce(Tuple *instr, Tuple *src)
{
    Tuple *p = instr->src;
    if (!p) {
        instr->src = src;
        return;
    }
    Tuple *last;
    do {
        if (p == src)
            return;
        last = p;
        p = p->next;
    } while (p);
    if (last)
        last->next = src;
}

void __fastcall Tuple::AppendSrcInstrMemRefRegs(Tuple *instr)
{
    for (Tuple *p = instr->src; p; p = p->next) {
        if (!MemRefMask(p))
            continue;
        if (p->operandFlags & 0x8000)
            continue;
        Tuple *base = p->src;
        // The original reads kind again after the compare (volatile keeps the two reads apart).
        if (base && ((volatile Tuple *)base)->kind != 7) {
            base->operandFlags &= ~0x40;
            if (LeafKindMask(base))
                base = UseLeaf(base);
            AppendOnce(instr, base);
            if (MemRefMask(base) && !(base->operandFlags & 0x8000))
                AppendSrcMemRefRegs(instr, base);
        }
        Tuple *index = p->dst;
        if (index) {
            index->operandFlags &= ~0x40;
            AppendMemRefReg(instr, index);
        }
    }

    for (Tuple *p = instr->dst; p; p = p->next) {
        if (!MemRefMask(p))
            continue;
        if (!(p->operandFlags & 0x8000))
            AppendSrcMemRefRegs(instr, p);
        break;
    }
}
