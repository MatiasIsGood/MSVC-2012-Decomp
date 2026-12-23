// @ 0x1006fe90 open 60%
// ComputePointsAtSets (interf.obj): builds PointsAtSets[] (SYM lists) and
// PointsAtSetBvs[] (bit vectors of symbol numbers) for every PAS index.
// Ported from the 2005 reference source (MSVC-2005-Decomp/c2/interf.c) to the
// 17.00 field offsets and globals read off the disassembly.

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord g_100013b4[];
enum tagMEMPOOL : int;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)

struct tagBV;
struct tagSYMBOL;
struct tagSYM2;

struct tagPAS {
    tagPAS *next;
    tagSYM2 *sym;
};

struct Access {
    Access *next;
    unsigned index;
    union { unsigned sourceIndex; tagBV *points; };
    tagSYM2 *base;
    int size;
    unsigned flags;
};
struct SymInfo {
    char field_0[8];
    Access *accesses;
    tagSYM2 *aliases;
};

struct tagSYM2;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    tagSYM2 *owner;
    char field_8[0x2c];
    unsigned char kind;
    char field_35;
    unsigned char flags;
    tagSYM2 *tag;
    char field_3b[6];
    unsigned char storage;
    unsigned char field_41;
    unsigned char flags42;
    char field_43;
};
#pragma pack(pop)

struct tagSYM2 {
    int field_0;                    // 0x00
    tagSYMBOL *fe;                  // 0x04
    unsigned char kind;             // 0x08
    unsigned char flags;            // 0x09
    char field_a[2];                // 0x0a
    tagSYM2 *owner;                 // 0x0c
    tagSYM2 *next;                  // 0x10
    unsigned field_14;              // 0x14
    unsigned field_18;              // 0x18
    union { char field_1c[0xc]; tagSYM2 *equivNext; }; // 0x1c
    long offset;                    // 0x28
    char field_2c[0xc];             // 0x2c
    union { SymInfo *info; tagPAS *uses; };   // 0x38
    union { unsigned long field_3c; tagBV *bits; }; // 0x3c
};

// A record of the PAS map: { next, list of symbols } plus more.
struct PasRecord {
    PasRecord *next;                // 0x00
    tagPAS *symbols;                // 0x04
    union { char field_8[0x30]; int number; };
    tagPAS *field_38;                // 0x38
    tagPAS *field_3c;                // 0x3c
};

struct AsmInfo {
    AsmInfo *next;                  // 0x00
    char field_4[4];                // 0x04
    unsigned field_8;               // 0x08
    unsigned field_c;               // 0x0c
    char field_10[0x28];            // 0x10
    tagPAS *defs;                   // 0x38
    tagPAS *pas;                    // 0x3c
};
struct ScopePas {
    char field_0[0x10];
    tagPAS *pasList;                // 0x10
};

extern __declspec(thread) tagBV *tls_ec14;
extern __declspec(thread) PasRecord *tls_ec24;
extern __declspec(thread) tagSYM2 *tls_ec2c; // guess: temp syms list
struct ConstDeref { ConstDeref *next; unsigned pas; unsigned newPas; };
extern __declspec(thread) ConstDeref *tls_constDeref;
extern __declspec(thread) void *tls_ec28;
extern __declspec(thread) tagSYM2 *tls_ec30;   // UnknownGlobMemSym
extern __declspec(thread) tagSYM2 *tls_ec34;   // KnownGlobMemSym
extern __declspec(thread) tagSYM2 *tls_ec38;   // GlobMemSym
extern __declspec(thread) unsigned tls_ec3c;   // KnownGlobMemSymIndex
extern __declspec(thread) unsigned tls_ec40;   // GlobMemSymIndex
extern __declspec(thread) PasRecord *tls_ec44; // SetSymList
extern __declspec(thread) unsigned tls_ec48;   // NextPasIndex
extern __declspec(thread) AsmInfo *tls_ec58;   // ItfAsmInfoList
extern __declspec(thread) unsigned tls_ec6c;   // ConstDerefIndex
extern __declspec(thread) unsigned tls_ec74;
extern __declspec(thread) tagBV *tls_ec84;     // PasAliasedSyms
extern __declspec(thread) tagBV *tls_ec8c;     // BvPtrDefs
extern __declspec(thread) unsigned tls_ecf4;
extern __declspec(thread) tagBV *tls_ecf8;
extern __declspec(thread) tagBV *tls_ecfc;
extern __declspec(thread) tagPAS **tls_ebf0;   // PointsAtSets
extern __declspec(thread) tagBV **tls_ebf4;    // PointsAtSetBvs
extern __declspec(thread) PasRecord *tls_11534;
extern __declspec(thread) char *tls_5cc;

char *__fastcall getmem(unsigned, unsigned);
tagBV *__fastcall FbvCreate(tagMEMPOOL, unsigned long);
tagBV *__fastcall FbvCreateFrom(tagBV *);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall FbvOr(tagBV *, tagBV *);
void __fastcall FbvSetBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
void __fastcall SbvMinus(tagBV *, tagBV *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagPAS *__fastcall AddToPas(tagPAS *, tagSYM2 *, int);
tagPAS *__fastcall AddPasToPas(tagPAS *, tagPAS *, int);
tagPAS *__fastcall ItfGetPas(unsigned);
void __fastcall ComputeSymPointsAtSets(tagSYM2 *, unsigned, unsigned, int);
void __fastcall ComputeAliasedSymPointsAtSets(tagSYM2 *, unsigned, tagSYM2 *);
void __fastcall ItfConstructAggregatePasSets(unsigned);
tagSYMBOL *newnametabwithname(const char *, int, unsigned, unsigned, unsigned, int, int, int);
void SSSetPASIndex(tagSYMBOL *, unsigned);
tagSYM2 *SymMakeUserVar(tagSYMBOL *);
void SymSetAddrTaken(tagSYM2 *);
extern "C" int __cdecl sprintf_s(char *, unsigned, const char *, ...);
extern const char g_10016800[];
extern const char g_1001696c[];

// The PAS list of every symbol in list gets its bit set in bv.
static __forceinline void PasSetSymBitsInl(tagPAS *list, tagBV *bv)
{
    for (; list; list = list->next)
        FbvSetBit(bv, list->sym->field_3c);
}

// The points-at set of an __asm block / funclet side (defs or pas) at index idx.
static __forceinline tagPAS *AsmInfoPasInl(tagPAS *list, unsigned idx, tagSYM2 *scope,
                                           unsigned nsyms, int markAddr)
{
    tagBV *bv;
    tagPAS *p;
    tagSYM2 *m;
    SbvSetBit(tls_ec84, idx);
    bv = FbvCreate((tagMEMPOOL)1, nsyms);
    tls_ebf4[idx] = bv;
    for (p = list; p; p = p->next) {
        if (markAddr && !(p->sym->fe->flags42 & 2)) {
            SymSetAddrTaken(p->sym);
            SbvSetBit(tls_ec84, p->sym->owner->field_18);
        }
        FbvSetBit(bv, p->sym->field_3c);
        if (p->sym->uses)
            for (m = ((SymInfo *)p->sym->info)->aliases; m; m = m->equivNext)
                FbvSetBit(bv, m->field_3c);
    }
    if (scope->uses) {
        list = AddToPas(list, scope, 0);
        if (scope->bits)
            FbvOr(scope->bits, bv);
    }
    list = AddToPas(list, tls_ec30, 0);
    list = AddToPas(list, tls_ec34, 0);
    if (tls_ec34->bits)
        FbvOr(tls_ec34->bits, bv);
    if (tls_ec30->bits)
        FbvOr(tls_ec30->bits, bv);
    else
        FbvOr(tls_ebf4[6], bv);
    tls_ebf0[idx] = list;
    return list;
}

void __fastcall ComputePointsAtSets(unsigned dummyBase, unsigned, unsigned firstDef, unsigned nsyms)
{
    tagBV *bv;
    tagBV *ubv = 0;
    tagPAS *p;
    tagSYM2 *s;
    unsigned pas;
    int setNum;
    PasRecord *pool;
    AsmInfo *a;

    tls_ebf0 = (tagPAS **)getmem(0, tls_ec48 * 4);
    tls_ebf4 = (tagBV **)getmem(0, tls_ec48 * 4);
    tls_ebf4[6] = FbvCreate((tagMEMPOOL)1, nsyms);
    tls_ebf4[1] = FbvCreate((tagMEMPOOL)1, nsyms);
    tls_ebf0[4] = 0;
    tls_ebf4[4] = FbvCreate((tagMEMPOOL)1, nsyms);
    tls_ebf0[5] = 0;
    tls_ebf4[5] = FbvCreate((tagMEMPOOL)1, nsyms);
    if (tls_ec6c)
        tls_ebf4[tls_ec6c] = FbvCreate((tagMEMPOOL)1, nsyms);
    bv = FbvCreate((tagMEMPOOL)1, nsyms);
    PasSetSymBitsInl(tls_ec30->uses, bv);
    FbvSetBit(bv, 0);
    tls_ec30->bits = bv;
    if (tls_ec34->uses) {
        bv = FbvCreate((tagMEMPOOL)1, nsyms);
        PasSetSymBitsInl(tls_ec34->uses, bv);
        tls_ebf4[tls_ec3c] = bv;
        tls_ebf0[tls_ec3c] = tls_ec34->uses;
        tls_ec34->bits = bv;
    }
    if (tls_ec30->uses) {
        ubv = FbvCreate((tagMEMPOOL)1, nsyms);
        PasSetSymBitsInl(tls_ec30->uses, ubv);
        tls_ec30->bits = ubv;
    }
    if (tls_ec38->uses) {
        tagBV *g = FbvCreateFrom(bv);
        FbvOr(bv, g);
        if (ubv)
            FbvOr(ubv, g);
        tls_ebf4[tls_ec40] = g;
        tls_ebf0[tls_ec40] = tls_ec38->uses;
        tls_ec38->bits = g;
        bv = g;
    }

    // Each set symbol: its own number and three PAS indexes counting down
    // from dummyBase - 1.
    dummyBase--;
    setNum = 1;
    for (pool = tls_ec44; pool; pool = pool->next) {
        if (pool->field_38) {
            bv = FbvCreate((tagMEMPOOL)1, nsyms);
            PasSetSymBitsInl(pool->field_38, bv);
            pool->number = setNum++;
            pool->symbols = (tagPAS *)bv;
        }
        pas = dummyBase;
        do {
            SbvSetBit(tls_ec84, pas);
            tls_ebf4[pas] = FbvCreate((tagMEMPOOL)1, nsyms);
            if (pool->field_38) {
                tls_ebf0[pas] = AddToPas(0, (tagSYM2 *)pool, 0);
                FbvOr(bv, tls_ebf4[pas]);
            }
            tls_ebf0[pas] = AddToPas(tls_ebf0[pas], tls_ec30, 0);
            FbvOr(tls_ec30->bits, tls_ebf4[pas]);
            if (tls_ec34->uses && tls_ecf4) {
                tls_ebf0[pas] = AddToPas(tls_ebf0[pas], tls_ec34, 0);
                FbvOr(tls_ec34->bits, tls_ebf4[pas]);
            }
            pas--;
        } while (dummyBase - pas < 3);
        dummyBase -= 3;
    }
    SbvSetBit(tls_ec84, 6);
    SbvSetBit(tls_ec84, 1);

    // User variables: their own index; tracked pointers: their deref indexes.
    for (pool = tls_11534; pool; pool = pool->next) {
        for (s = (tagSYM2 *)pool; s < (tagSYM2 *)pool->next; s++) {
            if (s->kind == 0)
                continue;
            if (s->owner == s && (s->kind == 1 || s->kind == 2 || s->kind == 3 || s->kind == 4)) {
                unsigned idx = s->field_18;
                tls_ebf0[idx] = AddToPas(0, s, 0);
                if (!tls_ebf4[idx])
                    tls_ebf4[idx] = FbvCreate((tagMEMPOOL)1, nsyms);
                FbvSetBit(tls_ebf4[idx], s->field_3c);
            }
            if (!(s->flags & 8)) {
                if (s->owner == s && tls_ec74 && s->field_3c)
                    tls_ebf0[1] = AddToPas(tls_ebf0[1], s, 0);
            } else {
                tagSYM2 *m;
                ComputeSymPointsAtSets(s, firstDef, nsyms, 0);
                for (m = ((SymInfo *)s->info)->aliases; m; m = m->equivNext)
                    if (m->uses)
                        ComputeAliasedSymPointsAtSets(m, nsyms, s);
            }
        }
    }
    for (s = tls_ec2c; s; s = s->next) {
        ComputeSymPointsAtSets(s, firstDef, nsyms, 1);
        if (s->field_3c) {
            unsigned to = ((tagSYM2 *)((SymInfo *)s->info)->aliases)->field_18;
            for (p = tls_ebf0[s->field_3c]; p; p = p->next)
                tls_ebf0[to] = AddToPas(tls_ebf0[to], p->sym, 0);
            FbvOr(tls_ebf4[s->field_3c], tls_ebf4[to]);
        }
    }

    // __asm blocks and funclets: what they write (defs) and what they touch.
    for (a = tls_ec58; a; a = a->next) {
        if (a->field_c) {
            if (a->field_8 & 1)
                a->defs = AddPasToPas(a->defs, tls_ebf0[tls_ec3c], 0);
            a->defs = AsmInfoPasInl(a->defs, a->field_c, (tagSYM2 *)a->field_4, nsyms, 0);
        }
        if (a->field_10[0x18]) {
            a->pas = AsmInfoPasInl(a->pas, *(unsigned *)(a->field_10 + 0x18),
                                   (tagSYM2 *)a->field_4, nsyms, 1);
        }
    }
    tls_ec58 = 0;

    // Constant-address derefs: the concrete SYMs of the value-numbered index.
    for (; tls_constDeref; tls_constDeref = tls_constDeref->next) {
        unsigned np = tls_constDeref->newPas;
        tls_ebf4[np] = FbvCreate((tagMEMPOOL)1, nsyms);
        for (p = tls_ebf0[tls_constDeref->pas]; p; p = p->next) {
            s = p->sym;
            if (s->kind != 0xc && s->kind != 0x12) {
                tls_ebf0[np] = AddToPas(tls_ebf0[np], s, 0);
                FbvSetBit(tls_ebf4[np], p->sym->field_3c);
            }
        }
    }
    ItfConstructAggregatePasSets(nsyms);
}


