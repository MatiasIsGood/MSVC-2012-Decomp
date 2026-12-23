// build: ltcg
// Enters an assertion (a compare of two operands) into the value hash table and
// records the kill information of both operands.
#include "tuple.h"

struct tagSYM;
struct tagBV;
struct tagSBV;

struct HshKill {
    HshKill *next;        // 0x00
    HshKill *field_4;     // 0x04
    tagSYM *killed;       // 0x08
    tagSYM *owner;        // 0x0c
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;   // 0x08
    char field_9[0x13];
    unsigned field_1c;    // 0x1c
    unsigned key;         // 0x20
    unsigned field_24;    // 0x24
    char field_28[0x14];
    HshKill *kills;       // 0x3c
    char field_40[0xc];
    tagBV *killAssigns;   // 0x4c
};

struct tagHASHENTRY {
    tagHASHENTRY *next;   // 0x00
    unsigned field_4;     // 0x04
    TupleType type;       // 0x08
    Tuple *srcs;          // 0x0c
    tagSYM *sym;          // 0x10
};

struct HshState {
    char field_0[0xe0f0];
    tagHASHENTRY *buckets[0x65];  // 0xe0f0
    unsigned size;               // 0xe284
    unsigned indirCount;         // 0xe288
    tagSYM *indirList;           // 0xe28c
    char field_e290[0x1c];
    Tuple *sources[2];           // 0xe2ac
    Tuple *field_e2b4;           // 0xe2b4
};
extern __declspec(thread) HshState tls_8;

extern tagBV *g_103e79d4;
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];

char *__fastcall getmem(unsigned pool, unsigned size);
void __cdecl HshMakeSrcList(unsigned count, ...);
tagHASHENTRY *__fastcall HshFindEntry(unsigned slot, unsigned key, TupleType type);
tagHASHENTRY *__fastcall HshInsertEntry(unsigned slot, unsigned key, TupleType type);
Tuple *__fastcall HshUseSrcList();
tagSYM *__fastcall SymMakeHashVar(TupleType type);
tagSYM *__fastcall HshInsertKill(tagSYM *a, tagSYM *b);
tagBV *__fastcall BvAllocPbv(int pool);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned base);

// The hash value of one source leaf (HshGetLeafVal, inlined).
static __forceinline unsigned LeafVal(Tuple *t)
{
    if (!t)
        return 0;
    unsigned char kind = t->kind;
    if (kind <= 3)
        return t->sym->key;
    if (kind == 4)
        return t->sym->field_24;
    if (kind <= 6)
        return t->sym->key;
    if (kind == 7)
        return (unsigned char)t->field_28;
    if (kind == 8)
        return (unsigned)t->sym;
    return (unsigned)t->sym;
}

// The bucket: key plus type size plus every source leaf, modulo 101.
static __forceinline unsigned Key(unsigned long key, TupleType type, HshState *state)
{
    unsigned sum = key + (type.bits & 0xfff);
    for (int i = 0; state->sources[i]; ++i)
        sum += LeafVal(state->sources[i]);
    return sum % 101;
}

// @ 0x100a2cf0 open 50% inline: the original inlines HshFindEntry/HshInsertEntry and the whole sparse-BV bit insert (784 instructions, 0x24 frame); this source calls SbvGetOrAddNode/SbvAlloc/BvAllocPbv and the leaf-sum loop is not peeled at sources[2]
tagSYM *__fastcall HshEnterAssertion(unsigned long key, TupleType type, Tuple *a, Tuple *b)
{
    HshMakeSrcList(2, a, b);
    HshState *state = &tls_8;
    unsigned slot = Key(key, type, state);
    tagHASHENTRY *entry = HshFindEntry(slot, key, type);
    if (entry)
        return entry->sym;
    entry = HshInsertEntry(slot, key, type);
    tagSYM *var = entry->sym;
    tagSYM *sa = 0;
    tagSYM *sb = 0;
    if (((1 << a->kind) & 6))
        sa = a->sym;
    if (((1 << b->kind) & 6))
        sb = b->sym;
    else if (((1 << b->kind) & 0x60))
        sb = b->sym;
    if (sa) {
        HshKill *k;
        for (k = sa->kills; k; k = k->next)
            if (k->killed == var)
                break;
        if (!k)
            HshInsertKill(var, sa);
        if (!sa->killAssigns)
            sa->killAssigns = BvAllocPbv(0xc);
        SbvGetOrAddNode(sa->killAssigns, var->key);
    }
    if (sb) {
        HshKill *k;
        for (k = sb->kills; k; k = k->next)
            if (k->killed == var)
                break;
        if (!k)
            HshInsertKill(var, sb);
        if (!sb->killAssigns)
            sb->killAssigns = BvAllocPbv(0xc);
        SbvGetOrAddNode(sb->killAssigns, var->key);
    }
    return var;
}
