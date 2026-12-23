// build: /GS
// Late-global value table, hash-table entry for assertions, and initial-value lookup: three
// functions of the global optimiser's symbol machinery.
#include "tuple.h"

// ---------------------------------------------------------------------------------------------------
// Types of the symbols, as the three objects use them.  One definition serves all three: the
// fields they read do not overlap, except where a union is noted.

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;                              // flags
    char field_24[0x10];
    unsigned char field_34;                         // 0x34
    char field_35[2];
    void *field_37;                                // 0x37
    char field_3b[4];
    unsigned char field_3f;                        // 0x3f
};
#pragma pack(pop)

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBV *next;                                   // 0x0c
};
#pragma pack(pop)

struct tagBV {
    union { tagSBV *head; void *words; };
    int pool : 8;
    unsigned bitCount : 24;
};

struct tagKILL {
    tagKILL *next;                                  // 0x00
    char pad_4[4];
    struct tagSYM *sym;                             // 0x08
};

struct tagHASHENTRY;

// The hash table's symbol.  Fields at the same offset read by different objects are unions.
struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08
    unsigned char field_9;                          // 0x09
    unsigned char field_a;                          // 0x0a
    unsigned char field_b;                          // 0x0b
    tagSYM *root;                                   // 0x0c
    tagSYM *nextEquiv;                              // 0x10
    char field_14[4];                               // 0x14
    Tuple *definition;                              // 0x18
    union {
        tagHASHENTRY *owner;                        // 0x1c: the hash entry that made it
        void *value;
    };
    union {
        unsigned long number;                       // 0x20: its bit in the symbol vectors
        unsigned long id;
    };
    union {
        int size;                                   // 0x24
        int field_24;
    };
    union {
        int offset;                                 // 0x28
        int regNumber;
    };
    char field_2c[8];                                // 0x2c
    int field_34;                                   // 0x34
    char field_38[4];                               // 0x38
    tagKILL *kills;                                 // 0x3c
    char field_40[4];                               // 0x40
    union {
        unsigned field_44;                          // 0x44
        void *copies;
    };
    char field_48[4];                               // 0x48
    tagBV *dependents;                              // 0x4c
};

struct tagHASHENTRY {
    tagHASHENTRY *next;                             // 0x00
    unsigned long opcode;                           // 0x04
    TupleType type;                                 // 0x08
    Tuple *operands;                                // 0x0c
    tagSYM *sym;                                    // 0x10
};

struct tagVALTABLEENTRY {
    int field_0;
    int useCount;
    Tuple *field_8;                                 // the instruction that defines the value
};

struct tagFUNCBODY {
    char pad_0[0x1c];
    Tuple *first;
};

struct tagFUNC {
    char pad_0[8];
    tagFUNCBODY **body;
};

// The thread's compiler state, only the fields the value-table pass reads.
struct tagTLS {
    char pad_0[0xebc0];
    int field_ebc0;                                // 0xebc0
    char pad_ebc4[0xed0c - 0xebc4];
    tagVALTABLEENTRY *valueTable;                    // 0xed0c
    char pad_ed10[0x114c8 - 0xed10];
    int field_114c8;                                // 0x114c8
};

extern const unsigned char RegAttrib[];             // ?RegAttrib@@3QBKB
extern int NoCodeGenPass;

void __fastcall VtInit(tagVALTABLEENTRY **table);

// The kind mask kept in a local so that the compiler keeps the `and` after the shift.
static __forceinline int kindMask(Tuple *leaf, int bits)
{
    int mask = (1 << leaf->kind) & bits;
    if (!mask)
        return 0;
    return mask;
}

// ---------------------------------------------------------------------------------------------------
// lglobopt.obj: build the value table from the instruction list.

extern __declspec(thread) tagTLS tls_0;

static __forceinline unsigned valueIndex(Tuple *leaf)
{
    return (unsigned)leaf->field_14 >> 2;
}

// A register leaf that names a register the callee has to save.
static __forceinline bool isSavedReg(Tuple *leaf, unsigned char kind)
{
    tagSYM *info = leaf->reg;
    return info && info->storage == kind && (RegAttrib[info->number * 4] & 4);
}

// Count one more use of the value this leaf stands for: it takes the value number of the
// leaf before it, keeping its own two flags.
static __forceinline void addUse(Tuple *leaf)
{
    if (!kindMask(leaf, 6)) {
        if (!kindMask(leaf, 0x60))
            return;
    }
    if (leaf->kind == 1 && isSavedReg(leaf, 1))
        return;
    if ((leaf->field_14 & 3) != 0)
        return;
    Tuple *prev = leaf->prev;
    if (!prev)
        return;
    leaf->field_14 = (leaf->field_14 & 3) | (prev->field_14 & ~3);
    ++tls_0.valueTable[valueIndex(leaf)].useCount;
}

// Record the instruction that defines the value this leaf stands for.
static __forceinline void addDef(Tuple *leaf, Tuple *t)
{
    if (!kindMask(leaf, 6)) {
        if (!kindMask(leaf, 0x60))
            return;
    }
    if (leaf->kind == 1 && isSavedReg(leaf, leaf->kind))
        return;
    bool store = false;
    if (NoCodeGenPass) {
        store = leaf->kind == 1 ||
                (leaf->kind == 2 && (leaf->sym->field_44 & 4));
    } else if (leaf->kind == 1) {
        store = true;
    } else if (leaf->kind == 2) {
        tagSYM *sym = leaf->sym;
        unsigned char storage = sym->storage;
        if (sym->root->nextEquiv == 0 &&
            (storage == 3 || storage == 4 || storage == 5 || storage == 6) &&
            !((sym->field_9 & 2) && (sym->field_a & 0x80)))
            store = true;
    }
    if (store)
        tls_0.valueTable[valueIndex(leaf)].field_8 = t;
}

// The cse state, the second byte of the tuple's 0x24 word.
static __forceinline unsigned char cseState(Tuple *t)
{
    return *(unsigned char *)((char *)t + 0x25);
}

// @ 0x1007c220 open 77% regalloc: the thread base stays in ebx where the original keeps the value table address, and c2 merges the two kind-mask shifts into one
void __fastcall LgoInitValueTable(tagFUNC *func)
{
    VtInit(&tls_0.valueTable);
    for (Tuple *t = (*func->body)->first; t; t = t->next) {
        if (t->kind != 0x17) {
            if (!(t->flags & 1))
                continue;
            if (t->kind == 0x15) {
                if (t->opcode == 0x555)
                    continue;
            } else {
                if (t->opcode == 0x54e || t->opcode == 0x54d ||
                    t->opcode == 0x54c || t->opcode == 0x547)
                    continue;
                if (t->kind == 0x14 && t->opcode != 0x577) {
                    unsigned op = (unsigned)t->opcode;
                    if (op != 0x574 && op != 0x58f && op != 0x583 &&
                        op != 0x571 && op != 0x56f && op != 0x573)
                        continue;
                }
            }
            if (tls_0.field_114c8 && cseState(t) == 0x12)
                continue;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
                addUse(leaf);
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
                addDef(leaf, t);
        } else {
            for (Tuple *leaf = (Tuple *)t->field_2c; leaf; leaf = leaf->next)
                addDef(leaf, t);
        }
    }
}

// ---------------------------------------------------------------------------------------------------
// hash.obj: the hash entry of an assertion (a compare or a memory reference).
enum tagMEMPOOL : int;

extern __declspec(thread) Tuple *tls_e2b4[];         // the source operands of the key being made
extern __declspec(thread) tagHASHENTRY *tls_e0f0[];  // the hash buckets
extern __declspec(thread) int tls_e284;              // entries made
extern __declspec(thread) tagBV *tls_e2b0;           // all hash variables
extern __declspec(thread) tagSYM *tls_e28c;
extern __declspec(thread) int tls_e288;
extern TupleType g_103e79d4;                        // no type
extern const unsigned __int64 BIT_masks[];           // ?BIT_masks@@3QB_KB

void __cdecl HshMakeSrcList(unsigned count, ...);
tagHASHENTRY *__fastcall HshFindEntry(unsigned slot, unsigned long opcode, TupleType type);
char *__fastcall getmem(unsigned pool, unsigned size);
tagSYM *__fastcall SymMakeHashVar(TupleType type);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
Tuple *__fastcall HshUseSrcList();
void __fastcall HshInsertKill(tagSYM *a, tagSYM *b);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit);

static __forceinline unsigned leafValue(Tuple *t)
{
    unsigned char k = t->kind;
    if (k <= 3)
        return t->sym->number;
    if (k == 4)
        return t->sym->regNumber;
    if (k <= 6)
        return t->sym->number;
    if (k == 7)
        return (unsigned char)*(__int64 *)&t->sym->regNumber;
    return t->field_24;
}

// Find the word of `base` in the vector, or make it with the allocator inlined.
static __forceinline tagSBV *getOrAddNode(tagBV *bv, unsigned long base)
{
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    tagSBV *fresh = SbvAlloc(bv);
    fresh->firstBit = base;
    fresh->next = *link;
    *link = fresh;
    return fresh;
}

// Set one bit of a vector, with the allocator inlined.
static __forceinline void setBitInlined(tagBV *bv, unsigned long bit)
{
    getOrAddNode(bv, bit & ~63UL)->bits |= BIT_masks[bit & 63];
}

// Record that writing `sym` kills the hash entry `entry`, and that the entry depends on it.
// The two places this is inlined differ in whether the bit setter is inlined.
template <bool Inline>
static __forceinline void addKillAndDependent(tagSYM *sym, tagSYM *entry)
{
    tagKILL *k = sym->kills;
    while (k && k->sym != entry)
        k = k->next;
    if (!k)
        HshInsertKill(sym, entry);
    if (!sym->dependents) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0xc);
        bv->pool = 0xc;
        sym->dependents = bv;
    }
    unsigned long bit = entry->number;
    if (Inline)
        setBitInlined(sym->dependents, bit);
    else
        SbvGetOrAddNode(sym->dependents, bit)->bits |= BIT_masks[bit & 63];
}

// @ 0x100a2cf0 open 80% regalloc: the frame is 0x18 where the original has 0x24, and the key loop keeps an index where the original walks a byte offset
tagSYM *__fastcall HshEnterAssertion(unsigned long key, TupleType type, Tuple *a, Tuple *b)
{
    HshMakeSrcList(2, a, b);

    unsigned sum = key + (type.bits & 0xfff);
    for (int i = 0; tls_e2b4[i]; ++i)
        sum += leafValue(tls_e2b4[i]);
    unsigned slot = sum % 101;

    tagHASHENTRY *entry = HshFindEntry(slot, key, type);
    if (entry)
        return entry->sym;

    entry = (tagHASHENTRY *)getmem(0xd, 0x14);
    TupleType usedType = type;
    if (key == 0x53d)
        usedType = g_103e79d4;
    tagSYM *sym = SymMakeHashVar(usedType);

    tagBV *bucket = tls_e2b0;
    unsigned long id = sym->number;
    getOrAddNode(bucket, id & ~63UL)->bits |= BIT_masks[id & 63];

    entry->sym = sym;
    sym->owner = entry;
    entry->opcode = key;
    entry->type = type;
    entry->operands = HshUseSrcList();
    entry->next = tls_e0f0[slot];
    tls_e0f0[slot] = entry;
    ++tls_e284;
    if (key == 0x4fe) {
        sym->field_34 = (int)tls_e28c;
        tls_e28c = sym;
        ++tls_e288;
    }

    tagSYM *entrySym = entry->sym;
    tagSYM *symA = 0;
    if (((1 << a->kind) & 6) != 0 || ((1 << a->kind) & 0x60) != 0)
        symA = a->sym;
    tagSYM *symB = 0;
    if (((1 << b->kind) & 6) != 0 || ((1 << b->kind) & 0x60) != 0)
        symB = b->sym;
    if (symA)
        addKillAndDependent<true>(symA, entrySym);
    if (symB)
        addKillAndDependent<false>(symB, entrySym);
    return entrySym;
}

// ---------------------------------------------------------------------------------------------------
// globopt.obj: the initial value of a copy, looked up in the assignment entries of a symbol.
#include "real_constant.h"

#pragma pack(push, 1)
struct tagSSRENTRY {
    int kind;                                       // 0x00
    tagSSRENTRY *next;                              // 0x04
    int field_8;                                    // 0x08
    unsigned short field_c;                         // 0x0c
    unsigned short field_e;                         // 0x0e
    signed char field_10;                           // 0x10
    char pad_11[0x1a - 0x11];
    int field_1a;                                   // 0x1a
};
#pragma pack(pop)

extern s_realt Flzero;
extern const unsigned long SymAddressOpcode[];      // ?SymAddressOpcode@@3QBKB
extern const unsigned short g_10027cc0[];
extern "C" unsigned long __security_cookie;
extern "C" void __cdecl __security_check_cookie(unsigned long);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
__declspec(noreturn) void __fastcall assert(const unsigned short *msg, int line);

tagSYMBOL *__fastcall SsrInitSymLookup(tagFUNC *func, tagSYMBOL *symbol, int a);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *symbol);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *symbol);
tagSYM *__fastcall SymMakeEquiv(tagSYM *a, unsigned long b, TupleType type, long c);
tagSYM *__fastcall MscFloatConst(Tuple *t, bool b);

// A constant tuple of the given type, read from n bytes at data.
static __forceinline Tuple *makeConstant(TupleType type, const void *data, unsigned n, tagSYM *sym)
{
    unsigned base = (type.bits >> 12) & 0x1f;
    if (((1 << base) & 0x1e) != 0)
        return Tuple::MakeIntConst(type, *(__int64 *)data);
    s_realt r;
    if ((type.bits & 0xfff) == 4)
        r.value = *(const float *)data;
    else
        r.value = *(const double *)data;
    r.precision = (short)n;
    Tuple *t = Tuple::MakeFloatConst(type, &r);
    if (sym->field_b & 0x80)
        MscFloatConst(t, false);
    return t;
}

// @ 0x1012d020 open 83% regalloc: eight bytes more frame than the original, and accumulated is spilled where the original keeps it in ebx
Tuple *__fastcall GoptFindCopyInitValue(tagFUNC *func, tagSYM *sym, TupleType type, int flag)
{
    tagSYMBOL *symbol = sym->root->symbol;
    if (!symbol)
        return 0;
    if (symbol->field_34 == 1 && ((symbol->field_3f >> 1) & 7) == 6) {
        unsigned base = (type.bits >> 12) & 0x1f;
        if (base == 5)
            return Tuple::MakeFloatConst(type, &Flzero);
        if (((1 << base) & 0x1e) == 0)
            return 0;
        return Tuple::MakeIntConst(type, 0);
    }
    if ((symbol->field_20 & 0x480) == 0)
        return 0;
    unsigned base = (type.bits >> 12) & 0x1f;
    if (((1 << base) & 0x1e) == 0 && base != 5)
        return 0;
    if (flag != 0 && !(sym->field_b & 0x80))
        return 0;
    tagSSRENTRY *entry = (tagSSRENTRY *)symbol->field_37;
    if (!entry)
        return 0;
    if (entry->kind != 0)
        return 0;
    int delta = sym->offset - sym->root->offset;
    unsigned size = sym->size;
    int accumulated = 0;
    for (entry = entry->next; entry; entry = entry->next) {
        switch (entry->kind) {
        case 1: {
            int count = entry->field_1a;
            while (count > 0) {
                if (accumulated <= delta &&
                    entry->field_c + accumulated >= size + delta) {
                    int within = delta - accumulated;
                    if (entry->field_8 == 6) {
                        unsigned width = entry->field_c;
                        if (width <= within)
                            assert(g_10027cc0, 0x28de);
                        unsigned n = width - within;
                        if (n > 8)
                            n = 8;
                        char buf[8];
                        memcpy(buf, (const char *)entry->field_e + within, n);
                        return makeConstant(type, buf, n, sym);
                    }
                    return makeConstant(type, (char *)entry + 0xe + within, 8, sym);
                }
                accumulated += entry->field_c;
                --count;
            }
            continue;
        }
        case 2:
            if (accumulated == delta && sym->size == entry->field_10) {
                tagSYMBOL *found = SsrInitSymLookup(func, symbol, entry->field_8);
                if (!SSGetBESym(found) && tls_0.field_ebc0 != 0)
                    break;
                if (found->field_34 == 4)
                    return 0;
                tagSYM *userVar = SymMakeUserVar(found);
                int id = entry->field_c;
                if (id < 0)
                    return 0;
                if (id != 0)
                    userVar = SymMakeEquiv(userVar, sym->size, sym->type, id);
                return Tuple::MakeDataAddr(SymAddressOpcode[userVar->storage], userVar);
            }
            break;
        case 8:
        case 14:
            accumulated += entry->field_8;
            continue;
        default:
            break;
        }
        accumulated += entry->field_10;
    }
    return 0;
}
