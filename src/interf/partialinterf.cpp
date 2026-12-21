// build: /O2 /Oy-
// Partial overlap of registers, symbol slices and points-at sets.
struct tagBV;
struct tagSYMBOL {
    char pad_0[0x18];
    int offset;
};
struct tagSYM {
    char pad_0[4];
    tagSYMBOL *symbol;
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[0x10];
    unsigned number;
    int size;
    int offset;
    int stackOffset;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};
struct Overlay {
    int offset, size;
    tagSYMLIST *syms;
    Overlay *next;
};
class Tuple {
public:
    char pad_0[0xc];
    unsigned char kind;
    char pad_d[0x17];
    union {
        tagSYM *sym;
        unsigned pas;
        tagBV *regs;
    };
    union {
        tagSYM *reg;
        unsigned indirPas;
    };
};
struct ThreadState {
    char pad_0[0xebdc];
    int stacked;
    char pad_ebe0[0x11500 - 0xebe0];
    Overlay *overlays;
};
extern __declspec(thread) ThreadState tls_0;
int __fastcall ItfPasInterf(unsigned, unsigned);
int __fastcall ItfIsMemberOfPas(tagSYM *, unsigned);
int __fastcall ItfStackLocIsMemberOfPas(tagSYM *, unsigned);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
unsigned char __fastcall SbvAnyCommon(tagBV *, tagBV *);

static __forceinline bool StackKind(unsigned char kind)
{
    return kind == 4 || kind == 3 || kind == 5 || kind == 6;
}

static __forceinline int StackOffset(tagSYM *base)
{
    return base->kind == 3 ? base->stackOffset : base->symbol->offset;
}

static __forceinline tagSYMLIST *OverlayedSyms(tagSYM *sym)
{
    tagSYM *base = sym->base;
    int offset = StackOffset(base);
    int size = base->size;
    for (Overlay *p = tls_0.overlays; p; p = p->next) {
        if (offset < p->offset + p->size && p->offset < offset + size) {
            for (tagSYMLIST *s = p->syms; s; s = s->next)
                if (s->sym == base)
                    return p->syms;
        }
    }
    return 0;
}

static __forceinline int StackMember(tagSYM *sym, unsigned pas)
{
    if (ItfIsMemberOfPas(sym, pas))
        return 1;
    if (StackKind(sym->kind)) {
        for (tagSYMLIST *p = OverlayedSyms(sym); p; p = p->next)
            if ((p->sym->flags & 2) && ItfIsMemberOfPas(p->sym, pas))
                return 1;
    }
    return 0;
}

static __forceinline int SameBaseOverlap(tagSYM *x, tagSYM *y)
{
    if (x == y)
        return 1;
    if (x->offset < y->size + y->offset && y->offset < x->size + x->offset)
        return 1;
    return 0;
}

static __forceinline int SymbolOverlap(tagSYM *x, tagSYM *y)
{
    tagSYM *a = x->base;
    tagSYM *b = y->base;
    if (a == b)
        return SameBaseOverlap(x, y);
    if (!tls_0.stacked || !StackKind(x->kind) || !(y->kind == 4 || y->kind == 5 || y->kind == 3 || y->kind == 6))
        return 0;
    int left = x->kind == 3 ? a->stackOffset : a->symbol->offset;
    left += x->offset - a->offset;
    int right = y->kind == 3 ? b->stackOffset : b->symbol->offset;
    right += y->offset - b->offset;
    if (left < right + y->size && right < left + x->size)
        return 1;
    return 0;
}

static __forceinline int PasOverlap(Tuple *a, Tuple *b, bool indirect)
{
    switch (b->kind) {
    case 1:
        if (b->reg && b->reg->kind != 2)
            return 0;
        // fall through
    case 2:
        if (tls_0.stacked)
            return ItfStackLocIsMemberOfPas(b->sym, indirect ? a->indirPas : a->pas);
        return ItfIsMemberOfPas(b->sym, indirect ? a->indirPas : a->pas);
    case 6:
        return ItfPasInterf(indirect ? a->indirPas : a->pas, b->indirPas);
    case 11:
        return ItfPasInterf(indirect ? a->indirPas : a->pas, b->pas);
    }
    return 0;
}

// @ 0x100ddb70 open 85% layout: nested operand dispatch and shared false returns differ in the overlay and register paths
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b)
{
    if (a == b)
        return 1;
    switch (a->kind) {
    case 1:
        if (a->reg && a->reg->kind != 2) {
            tagSYM *reg = a->reg;
            if (b->kind == 1 && b->reg) {
                if (reg->base == b->reg->base)
                    return SameBaseOverlap(reg, b->reg);
            } else if (b->kind == 10 && reg->kind == 1) {
                return SbvTestBit(b->regs, reg->base->number);
            }
            return 0;
        }
        // fall through
    case 2: {
        tagSYM *sym = a->sym;
        switch (b->kind) {
        case 1:
            if (b->reg && b->reg->kind != 2)
                return 0;
            // fall through
        case 2:
            return SymbolOverlap(sym, b->sym);
        case 6:
            if (tls_0.stacked)
                return StackMember(sym, b->indirPas);
            return ItfIsMemberOfPas(sym, b->indirPas);
        case 11:
            if (tls_0.stacked)
                return ItfStackLocIsMemberOfPas(sym, b->pas);
            return ItfIsMemberOfPas(sym, b->pas);
        }
        return 0;
    }
    case 6:
        return PasOverlap(a, b, true);
    case 10:
        if (b->kind == 1 && b->reg && b->reg->kind == 1)
            return SbvTestBit(a->regs, b->reg->base->number);
        if (b->kind == 10)
            return SbvAnyCommon(a->regs, b->regs);
        return 0;
    case 11:
        return PasOverlap(a, b, false);
    }
    return 0;
}
