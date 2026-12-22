// build: /Zc:wchar_t-
#include "tuple.h"

struct tagSYM {
    TupleType type;
    unsigned field_4;
    unsigned char kind;
    tagSYM *base;
    unsigned field_10, field_14;
    Tuple *def;
    char field_1c[8];
    unsigned field_24;
    char field_28[0x28];
    unsigned char flags;
};
extern const unsigned long SymExtractOpcode[];
void SymSetSyDef(tagSYM *, Tuple *);
tagSYM *SymKeyToSym(unsigned long);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
__declspec(noreturn) void assert(const unsigned short *, int);
void sub_10236600(Tuple *);
unsigned sub_10234380(Tuple *, Tuple *, Tuple **);
typedef void (__fastcall *Insert)(Tuple *, Tuple *);
extern "C" Tuple *sub_10235210(Tuple *, Tuple *, Tuple *, Insert, Tuple *);

static __forceinline bool HasSymbol(Tuple *t)
{
    return ((1u << t->kind) & 6) != 0;
}

static __forceinline unsigned SymbolMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    __assume(mask <= 6);
    return mask;
}

static __forceinline void UpdateDef(Tuple *dst, Tuple *def)
{
    if (SymbolMask(dst) && dst->sym->def) {
        if (!dst->sym->base->field_10)
            dst->sym->def = def;
        else
            SymSetSyDef(dst->sym, def);
    }
}

class PointsToAnalysis {
public:
    union AddrOf {
        struct { unsigned key; long offset; };
        AddrOf();
    };
private:
    static AddrOf GetAddrOf(tagSYM *, const AddrOf *);
    static void ReplaceLGOpmbarg(Tuple *);
    void ReplaceDerefInInstr(Tuple *, AddrOf *);
};

// @ 0x102367c0 open 95% schedule: the destination mask becomes test al,6 instead of and eax,6; materializing the mask with __assume recovers the and but adds a stack slot.
void PointsToAnalysis::ReplaceLGOpmbarg(Tuple *t)
{
    Tuple *operand;
    Tuple *def = Tuple::FindDefSym(t, t->src->sym, &operand);
    if (def->opcode != 0x50d)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x739);
    if (def->src->kind != 3)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x73a);
    tagSYM *sym = def->src->sym;
    Tuple::Remove(def, 0);
    operand = 0;
    unsigned value = sub_10234380(t, t->src->next, &operand);
    if (operand)
        Tuple::Remove(operand, 0);
    if (!sym->field_24)
        sym->field_24 = value;
    Tuple *dst = t->dst;
    Tuple *replacement = Tuple::MakeUnary(0x510, dst->type, dst, Tuple::MakeDataAddr(0x4fc, sym),
                                          Tuple::InsertBefore, t);
    Tuple *out = replacement->dst;
    if (((1u << out->kind) & 6) && out->sym->def) {
        // Both update paths read the destination symbol again after the base test.
        tagSYM *volatile &dest = out->sym;
        if (!out->sym->base->field_10) {
            dest->def = replacement;
        } else {
            SymSetSyDef(dest, replacement);
        }
    }
    Tuple::Remove(t, 0);
}

// @ 0x102366b0 forced reg t edi; reg src ecx; prio t first; cwidth a 8; frame align pad
void PointsToAnalysis::ReplaceDerefInInstr(Tuple *t, AddrOf *list)
{
    if (t->opcode != 0x510 && t->opcode != 0x525)
        return;
    Tuple *src = t->src;
    Tuple *deref = t->dst;
    if (deref->kind != 6) {
        if (src->kind != 6)
            return;
        deref = src;
    }
    if (!deref)
        return;
    Tuple *address = deref->src;
    AddrOf a = GetAddrOf(address->sym, list);
    if (!(a.offset | a.key) || (a.key == ~0u && !a.offset))
        return;
    tagSYM *sym = SymKeyToSym(a.key);
    if (sym->flags & 2)
        return;
    unsigned short size = (unsigned short)t->type.bits & 0xfff;
    __assume(size <= 0xfff);
    tagSYM *equiv = SymMakeEquiv(sym, t->type, size, a.offset);
    Tuple *value = Tuple::MakeSym(SymExtractOpcode[sym->kind], t->type, equiv);
    if ((sym->flags & 8) && sym != sym->base)
        sym->base->flags |= 8;
    if (deref == src)
        Tuple::ReplaceAndUnlinkSrc(t, deref, value);
    else
        Tuple::ReplaceAndUnlinkDst(t, deref, value);
    if (HasSymbol(address) && address->sym->def)
        sub_10236600(address->sym->def);
}

struct tagBLOCK { char pad[0x1c]; Tuple *first, *last; };
struct BlockRange { tagBLOCK *first, *last; };
struct tagFUNC {
    char pad[8];
    BlockRange *blocks;
    char field_c[0x3c];
    unsigned lineBase;
    char field_4c[0x98];
    unsigned flags;
};
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0;

static __forceinline void UnlinkDef(Tuple *src)
{
    if (SymbolMask(src) && src->sym->def) {
        Tuple *def = src->sym->def;
        Tuple::RemoveDst(def, def->dst);
    }
}

// @ 0x1022c260 open 90% regalloc: Remove dead=1 and sub_10235210 dead=0 recover the call arguments. The original repeats the source kind mask before removing the destination and reloads next into esi.
void CleanupEHStates(tagFUNC *func)
{
    Tuple *end = func->blocks->last->last;
    for (Tuple *t = func->blocks->first->first->next; t != end; ) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            tls_dcbc = t->line;
            if (t->line)
                tls_dcb0 = func->lineBase + t->line;
            switch ((unsigned)t->opcode) {
            case 0x57a:
                if (t->dst) {
                    Tuple *operand;
                    Tuple *use = Tuple::FindUse(t, &operand);
                    Tuple::RemoveSrc(use, operand);
                }
                // Fall through to remove the state instruction.
            case 0x57b: case 0x57c: case 0x581:
                Tuple::Remove(t, 0);
                break;
            case 0x579: {
                Tuple *dst = t->dst, *src = t->src;
                if (dst) {
                    Tuple *def = sub_10235210(t, dst, src, Tuple::InsertBefore, t);
                    UpdateDef(dst, def);
                } else
                    UnlinkDef(src);
                Tuple::Remove(t, 0);
                break;
            }
            }
        }
        t = next;
    }
    func->flags &= ~0x200000;
}
