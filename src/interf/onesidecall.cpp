// Collect one side of the ref/kill sets of a call (interf.obj).
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
class Tuple {
public:
    char pad_0[4];
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[0x17];
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    char pad_34[0xd];
    unsigned char flags41;
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSSRTREE;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYM {
    char pad_0[4];
    tagSYMBOL *symbol;
    char pad_8[4];
    tagSYM *base;
    char pad_10[8];
    Tuple *definition;
    char pad_1c[0x1c];
    tagPAS *members;
};
struct tagSYMBOL {
    char pad_0[0x43];
    unsigned char flags;
};
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};
struct ThreadState {
    char pad_0[0xec30];
    tagSYM *globals, *safeGlobals;
    char pad_ec38[4];
    unsigned safePas;
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned __int64 BIT_masks[];
extern tagSYMBOL *g_103e7a94, *g_103e7a98;
typedef Tuple *(__fastcall *AppendSet)(Tuple *, unsigned);
int __fastcall ItfAppendPasFromSsrTree(tagSSRTREE *, tagSYM *, Tuple *, AppendSet);
unsigned __fastcall ItfIntrinArgInterf(Tuple *, tagBV *, unsigned, tagBLOCK *);
unsigned __fastcall IndirPasAux(tagSYM *, tagBV *, unsigned, tagBLOCK *, int *);
unsigned __fastcall SSGetPASIndex(tagSYMBOL *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
int __fastcall SsrTreeFindSymInTree(tagSSRTREE *, tagSYMBOL *);

static __forceinline bool IsArgument(Tuple *arg)
{
    return ((1u << arg->kind) & 6) && arg->sym->definition &&
           (arg->sym->definition->opcode == 0x50d || arg->sym->definition->opcode == 0x524);
}

static __forceinline bool IsSpecialArgument(Tuple *arg)
{
    if (!((1u << arg->kind) & 6) || !arg->sym->definition ||
        arg->sym->definition->opcode != 0x50d)
        return false;
    Tuple *src = arg->sym->definition->src;
    if (src->kind != 3 || !src->sym->base->base->symbol)
        return false;
    return (src->sym->base->symbol->flags & 1) != 0;
}

static __forceinline tagSBV *FindNode(tagBV *set, unsigned base)
{
    for (tagSBV *p = set->head; p; p = p->next)
        if (p->firstBit >= base)
            return p->firstBit == base ? p : 0;
    return 0;
}

static __forceinline bool Contains(tagBV *args, unsigned index)
{
    tagSBV *node = FindNode(args, index & ~63u);
    return node && (node->bits & BIT_masks[index & 63]) != 0;
}

static __forceinline unsigned ArgumentPas(Tuple *src, tagBV *defs, unsigned fallback, tagBLOCK *block)
{
    if (src->kind == 3)
        return SSGetPASIndex(src->sym->base->symbol);
    if (src->kind == 2 || src->kind == 1)
        return IndirPasAux(src->sym, defs, fallback, block, 0);
    return fallback;
}

// @ 0x100d1330 open 87% layout: argument loops and safe global fallback have different block order
void __fastcall ItfBuildOneSideCallInterf(int intrinsic, AppendSet append, Tuple *call,
                                         tagSYMBOL *, Tuple *arg, unsigned initialPas,
                                         tagBV *args, tagBV *defs, unsigned fallback,
                                         tagBLOCK *block, tagSSRTREE *globals, int all,
                                         tagSSRTREE *safe)
{
    unsigned index;
    if (call->kind == 0xe && (call->flags41 & 8))
        index = 1;
    else
        index = 0;
    if (!intrinsic) {
        unsigned ordinal = index;
        append(call, initialPas);
        for (; arg; arg = arg->next) {
            if (!IsArgument(arg))
                continue;
            tagSYM *sym = arg->sym;
            // The special-argument check reloads the definition independently.
            _ReadWriteBarrier();
            if (IsSpecialArgument(arg) || (args && Contains(args, ordinal)))
                append(call, ArgumentPas(sym->definition->src, defs, fallback, block));
            ++ordinal;
        }
    } else {
        if (globals && !ItfAppendPasFromSsrTree(globals, tls_0.globals, call, append))
            append(call, SSGetPASIndex(g_103e7a94));
        for (; arg; arg = arg->next) {
            if (!IsArgument(arg))
                continue;
            if (SbvTestBit(args, index))
                append(call, ItfIntrinArgInterf(arg, defs, fallback, block));
            ++index;
        }
    }
    if (all) {
        if (tls_0.safeGlobals->members)
            append(call, tls_0.safePas);
    } else if (safe) {
        tagSYM *sym = tls_0.safeGlobals;
        tagPAS *p = sym->members;
        while (p && SsrTreeFindSymInTree(safe, p->sym->symbol))
            p = p->next;
        if (!p && sym->members)
            append(call, tls_0.safePas);
        else if (!ItfAppendPasFromSsrTree(safe, sym, call, append))
            append(call, SSGetPASIndex(g_103e7a98));
    }
}
