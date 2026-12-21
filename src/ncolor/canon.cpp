// build: /GS /O2 /Oy-
// Canonicalise register operands, then count the remaining memory references.
#include <malloc.h>
#include <string.h>
#pragma intrinsic(strlen)

struct tagSYM;
struct tagSYMBOL;
enum TyBaseType { BaseUnknown = 0 };
enum TyFEAlign { AlignDefault = 0 };
enum tagMEMPOOL { DefaultPool = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
    TupleType(TyBaseType type, unsigned short size) { Init(type, size, AlignDefault); }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    unsigned short line, field_22;
    tagSYM *sym, *reg, *indirect;
    Tuple *src, *dst;
    static Tuple *FindReg(Tuple *, tagSYM *);
    static Tuple *FindDstSym(Tuple *, tagSYM *);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x20];
    unsigned hash;
    char field_2c[8];
    unsigned char kind, field_35, field_36;
    tagSYM *origin;
};
#pragma pack(pop)
struct tagSYM {
    TupleType type;
    union { tagSYMBOL *symbol; tagSYM *source; };
    unsigned char kind, flags, flags_a, flags_b;
    tagSYM *base, *nextEquiv;
    unsigned field_14;
    Tuple *definition;
    unsigned field_1c;
    unsigned index;
    long size, offset, frameOffset;
    unsigned char alignment;
    char field_31[3];
    union { tagSYM *next; tagSYM *replacement; };
    unsigned field_38, serial;
    char field_40[0x24];
};
struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct SymbolTable {
    char field_0[0x10];
    SymbolPage *pages;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker, *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    int field_0, field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x48 - 0xc];
    unsigned lineBase;
    char field_4c[0xe4 - 0x4c];
    unsigned flags;
};

class FESYMMAP {
    struct MapEntry {
        MapEntry *next;
        tagSYMBOL *symbol;
        tagSYM *backEnd;
        void *field_c;
    };
    MapEntry *buckets[1024];
    MapEntry *GetEntry(tagSYMBOL *, bool, bool);
public:
    __forceinline void copyEntry(tagSYMBOL *from, tagSYMBOL *to)
    {
        MapEntry *p = buckets[from->hash & 0x3ff];
        while (p && p->symbol != from)
            p = p->next;
        void *value = p ? p->field_c : 0;
        GetEntry(to, true, false)->field_c = value;
    }
};

struct CanonState {
    char field_0[0x858];
    FESYMMAP symbols;
    char field_1858[0xca20 - 0x1858];
    tagSYM *buckets[1024];
    char field_da20[0xdcb0 - 0xda20];
    unsigned absoluteLine;
    char field_dcb4[8];
    unsigned line;
    char field_dcc0[0xdcf4 - 0xdcc0];
    int field_dcf4;
    char field_dcf8[0xdf98 - 0xdcf8];
    unsigned count;
    char field_df9c[0x11534 - 0xdf9c];
    SymbolTable *table;
    char field_11538[0x1196c - 0x11538];
    unsigned memoryCost;
};
extern __declspec(thread) CanonState tls_0;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, UseCands;
extern const char g_1001ad98[];
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
int SymGarbageCollection(tagFUNC *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
int iltype(TupleType);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYMBOL *newname_mustalign(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
char *getmem(unsigned, unsigned);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeTmpVar(TupleType);
void NColMdTransformEnterload(Tuple *);
void NColMdTransformExitsave(Tuple *);
tagSYM *NColGetReplacementSym(tagSYM *, tagSYM *);
void SymSetAddrTaken(tagSYM *);

static __forceinline tagSYM *copySymbol(tagSYM *source)
{
    tagSYM *base = source->base;
    tagSYMBOL *old = base->symbol;
    if (!old || old->kind != 1)
        return SymMakeTmpVar(source->type);

    unsigned serial = ++base->serial;
    long size = source->size;
    tagSYMBOL *name;
    if (source->flags_b & 0x10)
        name = newname_mustalign(iltype(source->type), size, 1, DefaultPool, 4, 0, source->alignment);
    else
        name = newname(iltype(source->type), size, 1, DefaultPool, 4, 0);
    name->field_35 = old->field_35;
    name->origin = source;
    if (old->name) {
        unsigned length = strlen(old->name) + 11;
        char *text = getmem(0, length);
        sprintf_s(text, length, g_1001ad98, old->name, serial);
        name->name = text;
    }
    tls_0.symbols.copyEntry(old, name);
    tagSYM *result = SymMakeUserVar(name);
    if (source->flags & 2) {
        if (result->base->nextEquiv)
            SymSetAddrTaken(result);
        else
            result->flags |= 2;
    }
    return result;
}

static __forceinline void replaceTemporary(Tuple *operand, tagSYM *reg)
{
    operand->sym = NColGetReplacementSym(operand->sym, reg->replacement);
    operand->reg = 0;
}

// Follow the chain of definitions and choose the widest view of this register.
static __forceinline void makeTemporary(Tuple *source, tagSYM *reg)
{
    unsigned width = source->type.size();
    Tuple *def = source->sym->definition;
    for (;;) {
        Tuple *dst = Tuple::FindReg(def->dst, reg);
        if (width < dst->type.size())
            width = dst->type.size();
        Tuple *src = Tuple::FindReg(def->src, reg);
        if (!src)
            break;
        if (width < src->type.size())
            width = src->type.size();
        def = src->sym->definition;
    }
    reg->replacement = SymMakeTmpVar(TupleType((TyBaseType)((reg->type.bits >> 12) & 31),
                                              (unsigned short)width));
}

static __forceinline tagSYM *relativeView(Tuple *leaf, tagSYM *base, tagSYM *original)
{
    return SymMakeEquiv(base, leaf->type, leaf->type.size(), leaf->sym->offset - original->offset);
}

static __forceinline void splitDefinition(Tuple *src, tagSYM *symbol)
{
    Tuple *dst = Tuple::FindDstSym(symbol->definition, symbol);
    if (!symbol->base->nextEquiv) {
        symbol->definition = 0;
        return;
    }
    tagSYM *wide = symbol;
    if (dst->type.size() > symbol->size)
        wide = dst->sym;
    tagSYM *temp = SymMakeTmpVar(wide->type);
    src->sym = relativeView(src, temp, wide);
    dst->sym = relativeView(dst, temp, wide);
}

static __forceinline void rewriteSource(Tuple *t, Tuple *src, tagSYM **replacements)
{
    tagSYM *reg = src->reg;
    if (reg->kind == 3) {
        if (reg->definition) {
            if (!Tuple::FindReg(t->dst, reg))
                makeTemporary(src, reg);
            replaceTemporary(src, reg);
        } else {
            src->reg = 0;
        }
    } else if (reg->kind == 1) {
        tagSYM *sym = src->sym;
        if (sym->kind != 1 && reg->index < 0x161 &&
            (reg->index < 0x53 || reg->index > 0x57) && sym->definition)
            splitDefinition(src, sym);
    } else {
        src->reg = 0;
        tagSYM *original = reg->source;
        tagSYM *replacement = replacements[reg->index];
        if (src->sym != original)
            src->sym = relativeView(src, replacement, original);
        else if (src->sym->kind == 0xd)
            src->sym = SymMakeEquiv(replacement, src->type, src->type.size(), 0);
        else
            src->sym = replacement;
    }
}

static __forceinline void countMemory(Tuple *leaf)
{
    if ((leaf->kind == 6 || leaf->kind == 5) && leaf->indirect) {
        unsigned char kind = leaf->indirect->kind;
        if (kind == 4 || kind == 3 || kind == 5 || kind == 6) {
            tls_0.memoryCost += 6;
            return;
        }
    }
    if (leaf->opcode == 0x4fc || leaf->opcode == 0x500)
        tls_0.memoryCost += (leaf->sym->base->flags & 2) ? 6 : 1;
}

// @ 0x1008fed0 open 87% frame: 0x28 local bytes instead of 0x2c and no split for the definition chain
void NColCanon(tagFUNC *func)
{
    tagSYM **replacements = 0;
    int safe = FWvmSafe.value;
    if (tls_0.field_dcf4 && !safe && !UseCands.value) {
        replacements = (tagSYM **)_alloca(tls_0.count * sizeof(tagSYM *));
        for (unsigned i = 0; i < 1024; ++i)
            for (tagSYM *p = tls_0.buckets[i]; p; p = p->next)
                replacements[p->index] = copySymbol(p->source);
        safe = FWvmSafe.value;
    }
    if (tls_0.field_dcf4 && !safe) {
        for (Tuple *t = func->graph->first->marker; t; ) {
            Tuple *next = t->next;
            tls_0.line = t->line;
            if (t->line)
                tls_0.absoluteLine = t->line + func->lineBase;
            if (t->opcode == 0x518)
                NColMdTransformEnterload(t);
            else if (t->opcode == 0x519)
                NColMdTransformExitsave(t);
            t = next;
        }
    }

    // Walk backwards so a use can set up the replacement consumed by its definition.
    for (Tuple *t = func->graph->last->last; t; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *src = t->src; src; src = src->next)
            if (src->kind == 1 && src->reg)
                rewriteSource(t, src, replacements);
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            tagSYM *reg = dst->reg;
            if (dst->kind != 1 || !reg)
                continue;
            if (reg->kind == 3) {
                if (reg->definition)
                    replaceTemporary(dst, reg);
                else
                    dst->reg = 0;
            } else if (reg->kind == 2) {
                dst->reg = 0;
                tagSYM *replacement = replacements[reg->index];
                if (dst->sym != reg->source)
                    replacement = relativeView(dst, replacement, reg->source);
                dst->sym = replacement;
            }
        }
    }

    if (!(func->flags & 0x20000)) {
        for (SymbolPage *p = tls_0.table->pages; p; p = p->next)
            for (tagSYM *s = p->symbols; s < p->end; ++s)
                if (s->kind != 0x10)
                    s->flags_a &= ~2;
        SymGarbageCollection(func);
    }

    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        Tuple *leaf = t->src;
        for (int list = 0; ; ) {
            if (!leaf) {
                if (list++)
                    break;
                leaf = t->dst;
                if (!leaf)
                    break;
            }
            countMemory(leaf);
            leaf = leaf->next;
        }
    }
}
