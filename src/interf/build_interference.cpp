// Build per-function interference and points-at information.
#include "tuple.h"

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    unsigned char flags;
    unsigned char flags2;
    char pad_b[0x59];
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    char pad_8[4];
    tagSYM symbols[1];
};
struct SymTable {
    char pad_0[0x10];
    SymChunk *head;
};
struct BottomUpInformation {
    void set_ipSafeGlobalNotKilled(bool value);
    void set_ipSafeGlobalNotRefd(bool value);
    void set_ipNoUnknownKills(bool value);
    void set_ipNoUnknownRefs(bool value);
    void set_ipNoGlobalStateMods(bool value);
    void set_ipNoGlobalStateRefs(bool value);
};
struct FunctionInfo {
    char pad_0[0x50];
    BottomUpInformation bottomUp;
};
struct tagSYMBOL {
    char pad_0[0x58];
    FunctionInfo *info;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    tagSYMBOL *sym;
    char pad_4[4];
    tagBLOCK **blocks;
    char pad_c[0xd8];
    unsigned flags;
};
struct tagBV {
    void *head;
    signed char pool;
};
struct RemovedTuple {
    RemovedTuple *next;
    Tuple *tuple;
};
struct PriorPas {
    char pad_0[4];
    void *field_4;
};
// The current symbol has an unaligned pointer at 0xb2.
#pragma pack(push, 1)
struct CurrentSymbol {
    char pad_0[0xb2];
    PriorPas *prior;
};
#pragma pack(pop)

struct DEFINFO;
struct tagFUNCINTERF;
struct tagBLOCKLIST;
struct tagSETJMPLIST;
enum tagMEMPOOL { PERMANENT = 0, INTERF = 8, TEMP = 9 };
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
struct InterferenceState {
    char pad_0[0xdd00];
    int field_dd00;                        // 0xdd00
    char pad_dd04[0x20];
    CurrentSymbol *current;                // 0xdd24
    char pad_dd28[0xe98];
    int built;                             // 0xebc0
    char pad_ebc4[0x8];
    int summarized;                        // 0xebcc
    char pad_ebd0[0x10];
    int field_ebe0;                        // 0xebe0
    char pad_ebe4[0x14];
    tagBV *field_ebf8;                     // 0xebf8
    tagBV *field_ebfc;                     // 0xebfc
    tagBV *field_ec00;                     // 0xec00
    tagBV *modeTwo;                        // 0xec04
    tagBV *modeOne;                        // 0xec08
    char pad_ec0c[0x1c];
    DEFINFO *definitions;                  // 0xec28
    unsigned firstIndirect;                // 0xec2c
    char pad_ec30[0xc];
    unsigned field_ec3c;                   // 0xec3c
    unsigned field_ec40;                   // 0xec40
    char pad_ec44[0x4];
    unsigned pasCount;                     // 0xec48
    unsigned lastAddressPas;               // 0xec4c
    unsigned symCount;                     // 0xec50
    char pad_ec54[0x4];
    unsigned field_ec58;                   // 0xec58
    unsigned field_ec5c;                   // 0xec5c
    unsigned reaches;                      // 0xec60
    unsigned defCount;                     // 0xec64
    unsigned field_ec68;                   // 0xec68
    unsigned field_ec6c;                   // 0xec6c
    int mergeAliases;                      // 0xec70
    int field_ec74;                        // 0xec74
    char *field_ec78;                      // 0xec78
    char pad_ec7c[0x4];
    RemovedTuple *removals;                // 0xec80
    tagBV *field_ec84;                     // 0xec84
    tagBV *field_ec88;                     // 0xec88
    tagBV *field_ec8c;                     // 0xec8c
    unsigned field_ec90;                   // 0xec90
    tagBV *field_ec94;                     // 0xec94
    tagBV *field_ec98;                     // 0xec98
    char pad_ec9c[0x8];
    unsigned field_eca4;                   // 0xeca4
    unsigned field_eca8;                   // 0xeca8
    unsigned field_ecac;                   // 0xecac
    unsigned field_ecb0;                   // 0xecb0
    char pad_ecb4[0x20];
    int field_ecd4;                        // 0xecd4
    char pad_ecd8[0x8];
    int field_ece0;                        // 0xece0
    char pad_ece4[0x8];
    int field_ecec;                        // 0xecec
    tagBV *field_ecf0;                     // 0xecf0
    char pad_ecf4[0x4];
    tagBV *field_ecf8;                     // 0xecf8
    tagBV *field_ecfc;                     // 0xecfc
    char pad_ed00[0x2834];
    SymTable *syms;                        // 0x11534
};
extern __declspec(thread) InterferenceState tls_0;

void __fastcall WpaBottomUpLocalProcessFunc(tagFUNC *);
void __fastcall ItfRepairScopes(tagFUNC *);
void __fastcall ItfInlineAssumptions(tagFUNC *);
void __fastcall freemem(tagMEMPOOL);
char *__fastcall getmem(unsigned, unsigned);
unsigned __fastcall ComputeAddressTaken(tagFUNC *, Tuple *);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFree(tagBV *);
unsigned __fastcall EnumerateLocalSyms(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
tagBLOCKLIST *__fastcall SetjmpGenAndKill(tagBLOCK *, unsigned, tagBV *, tagSYM **, tagBV *);
void __fastcall GrgPropagateSetsForwards(tagFUNC *, int);
void __fastcall GrgPropagateSetsBackwards(tagFUNC *);
tagSETJMPLIST *__fastcall GetSetjmpLiveness(tagBLOCKLIST *, tagBV *, unsigned, tagSYM **);
tagFUNCINTERF *__fastcall GetFuncSetjmpInterf(tagBLOCK *, tagSETJMPLIST *, unsigned, tagBV *,
                                             tagBV *, tagSYM **, tagBV *);
void __fastcall InsertGlobalDummyDefs(tagFUNC *);
unsigned __fastcall AllocateSymAliasInfoStructs(int);
void __fastcall InsertRestrictUserVarEntryDefs(tagFUNC *);
void __fastcall MergeAliasedSyms(tagFUNC *);
unsigned __fastcall EnumerateDefinitions(Tuple *, unsigned);
DEFINFO *__fastcall ComputeReachingDefs(tagFUNC *, unsigned, unsigned);
unsigned __fastcall ComputeReachesAndAliases(tagFUNC *, tagBLOCK *, unsigned);
void __fastcall ComputeDefAliasesClosure(unsigned, unsigned);
void __fastcall RemoveAddressTrackableLocals();
void __fastcall ComputePointsAtSets(unsigned, unsigned, unsigned, unsigned);
void __fastcall AddSetjmpPointsAtSets(tagSETJMPLIST *, tagFUNCINTERF *, unsigned);
void __fastcall ItfFlagParamsGoingGlobal(tagFUNC *, unsigned, unsigned);
void __fastcall ItfSummarizeFuncInterf(tagFUNC *, unsigned, unsigned);
void __fastcall MapPointsAtSets(Tuple *, unsigned, unsigned);
void __fastcall BuildPasTypeTables();
void __fastcall BuildPASLists();
void __fastcall ItfOutlineAssumptions(tagFUNC *);
void __fastcall ItfRemoveScopes(tagFUNC *);
void __fastcall ItfCSERefineInfo(tagFUNC *);

static __forceinline tagBV *NewVector(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

// @ 0x10052840 forced 0,6,7,8,22,24,25,27,28,29,30,32,33,34,35,37,38,40,1,5,2,3,4,39,23,31,26,36/9,10,11,12,13,14,15,16,17,18,19,20,21; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?ComputePointsAtSets@@YIXIIII@Z dead=1; conv ?GetFuncSetjmpInterf@@YIPAUtagFUNCINTERF@@PAUtagBLOCK@@PAUtagSETJMPLIST@@IPAUtagBV@@2PAPAUtagSYM@@2@Z dead=4; reg _next$1 ecx; reg _next$2 ecx; cse L11#10 off
void __fastcall ItfBuildInterference(tagFUNC *func)
{
    WpaBottomUpLocalProcessFunc(func);
    for (SymChunk *chunk = tls_0.syms->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
            if (sym->kind != 0x10) {
                sym->flags &= ~8;
                sym->flags2 &= ~2;
            }
        }
    }
    if (tls_0.current->prior && tls_0.current->prior->field_4) {
        for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                Tuple *next;
                for (Tuple *src = t->src; src; src = next) {
                    next = src->next;
                    if (src->kind == KIND_PAS)
                        Tuple::UnlinkSrc(t, src);
                }
                for (Tuple *dst = t->dst; dst; dst = next) {
                    next = dst->next;
                    if (dst->kind == KIND_PAS)
                        Tuple::UnlinkDst(t, dst);
                }
            }
        }
    }
    ItfRepairScopes(func);
    tls_0.summarized = 0;
    ItfInlineAssumptions(func);
    freemem(INTERF);
    freemem(TEMP);
    tls_0.mergeAliases = 0;
    tls_0.field_ebe0 = 0;
    tls_0.field_ec74 = 0;
    tls_0.field_ecec = 0;
    tls_0.field_ece0 = (func->flags & 0x800) == 0;

    unsigned taken = ComputeAddressTaken(func, (*func->blocks)->first);
    tls_0.pasCount = 3 * taken + 7;
    tls_0.lastAddressPas = tls_0.pasCount - 1;
    tls_0.modeTwo = NewVector(TEMP);
    tls_0.modeOne = NewVector(TEMP);
    tls_0.field_ec8c = NewVector(TEMP);
    tls_0.field_ecf0 = NewVector(PERMANENT);

    // The later use repeats the 0x800 guard and assumes the bit stays fixed for the pass.
    tagSETJMPLIST *jumps;
    tagFUNCINTERF *interference;
    if (func->flags & 0x800) {
        tagBV *locals = NewVector(TEMP);
        tagBV *all = NewVector(TEMP);
        unsigned count = EnumerateLocalSyms(locals, all);
        tagBV *rest = SbvCreateFrom(all);
        SbvMinus(rest, locals);
        tagSYM **syms = (tagSYM **)getmem(INTERF, count * sizeof(tagSYM *));
        tagBLOCKLIST *blocks = SetjmpGenAndKill(*func->blocks, count, locals, syms, rest);
        GrgPropagateSetsForwards(func, 0);
        GrgPropagateSetsBackwards(func);
        jumps = GetSetjmpLiveness(blocks, locals, count, syms);
        // The fifth argument's stack slot is unused by the linked callee.
        interference = GetFuncSetjmpInterf(*func->blocks, jumps, count, locals, all, syms, rest);
        SbvFree(locals);
        SbvFree(all);
        SbvFree(rest);
    }

    tls_0.field_ec3c = tls_0.pasCount++;
    tls_0.field_ec40 = tls_0.pasCount++;
    tls_0.field_ec68 = tls_0.pasCount;
    InsertGlobalDummyDefs(func);
    unsigned symbols = AllocateSymAliasInfoStructs(tls_0.mergeAliases);
    InsertRestrictUserVarEntryDefs(func);
    if (tls_0.mergeAliases)
        MergeAliasedSyms(func);

    tls_0.firstIndirect = tls_0.pasCount;
    unsigned defs = EnumerateDefinitions((*func->blocks)->first, symbols);
    tls_0.definitions = ComputeReachingDefs(func, symbols, defs);
    tls_0.field_ec78 = getmem(INTERF, tls_0.firstIndirect * sizeof(unsigned));
    tls_0.field_ec58 = 0;
    tls_0.field_ec5c = 0;
    tls_0.defCount = defs;
    tls_0.field_ec6c = 0;
    if (CGnodes.value && !tls_0.field_dd00) {
        tls_0.field_ec88 = NewVector(TEMP);
        tls_0.field_ec90 = 3;
        tls_0.field_ec94 = NewVector(TEMP);
        tls_0.field_ec98 = NewVector(TEMP);
    }
    tls_0.field_ebf8 = NewVector(PERMANENT);
    tls_0.field_ebfc = NewVector(PERMANENT);
    tls_0.field_ec00 = NewVector(PERMANENT);
    tls_0.field_ecf8 = NewVector(TEMP);
    tls_0.field_ecfc = NewVector(PERMANENT);

    unsigned reaches = ComputeReachesAndAliases(func, *func->blocks, taken);
    tls_0.reaches = reaches;
    ComputeDefAliasesClosure(symbols, defs);
    RemoveAddressTrackableLocals();
    unsigned pasBase = tls_0.pasCount;
    tls_0.field_eca4 = pasBase;
    tls_0.field_ecac = pasBase;
    unsigned symBase = tls_0.symCount;
    tls_0.field_eca8 = symBase;
    tls_0.field_ecb0 = symBase;
    tls_0.pasCount += 16;
    tls_0.symCount += 16;
    tls_0.field_ec84 = NewVector(PERMANENT);
    // The linked ComputePointsAtSets reads its first and two stack arguments only.
    ComputePointsAtSets(reaches, defs, symbols, tls_0.symCount);
    if (func->flags & 0x800)
        AddSetjmpPointsAtSets(jumps, interference, tls_0.symCount);

    tls_0.field_ecd4 = 0;
    if (CGnodes.value && !tls_0.field_dd00) {
        if (!tls_0.mergeAliases) {
            ItfFlagParamsGoingGlobal(func, symbols, defs);
            ItfSummarizeFuncInterf(func, symbols, defs);
            tls_0.summarized = 1;
        } else {
            func->sym->info->bottomUp.set_ipSafeGlobalNotKilled(false);
            func->sym->info->bottomUp.set_ipSafeGlobalNotRefd(false);
            func->sym->info->bottomUp.set_ipNoUnknownKills(false);
            func->sym->info->bottomUp.set_ipNoUnknownRefs(false);
            func->sym->info->bottomUp.set_ipNoGlobalStateMods(false);
            func->sym->info->bottomUp.set_ipNoGlobalStateRefs(false);
        }
        SbvFree(tls_0.field_ec88);
        tls_0.field_ec88 = 0;
        SbvFree(tls_0.field_ec94);
        tls_0.field_ec94 = 0;
        SbvFree(tls_0.field_ec98);
        tls_0.field_ec98 = 0;
    }

    MapPointsAtSets((*func->blocks)->first, tls_0.pasCount, tls_0.firstIndirect);
    BuildPasTypeTables();
    BuildPASLists();
    while (tls_0.removals) {
        Tuple::Remove(tls_0.removals->tuple, 0);
        tls_0.removals = tls_0.removals->next;
    }
    freemem(INTERF);
    freemem(TEMP);
    ItfOutlineAssumptions(func);
    ItfRemoveScopes(func);
    tls_0.built = 1;
    ItfCSERefineInfo(func);
}
