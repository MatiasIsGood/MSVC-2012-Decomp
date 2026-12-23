// Call interference and the propagation of escaping arguments (interf.obj).
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(info)

enum tagMEMPOOL : int;
struct tagSYM {
    char pad_0[0xb];
    unsigned char flags;
    char pad_c[0xc];
    Tuple *definition;
};

struct tagSSRTREE;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

class BottomUpInformation {
public:
    tagBV *get_ipRefDerefParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipNotGlobalParamsBv();
    tagBV *get_ipReturnedParamsBv();
    tagSSRTREE *get_ipRefdGlobs();
    tagSSRTREE *get_ipKilledGlobs();
    tagSSRTREE *get_ipRefdSafeGlobs();
    tagSSRTREE *get_ipKilledSafeGlobs();
    bool get_ipNoUnknownKills();
    bool get_ipNoUnknownRefs();
    bool get_ipSafeGlobalNotKilled();
    bool get_ipSafeGlobalNotRefd();
};

struct CallInfo {
    char pad_0[0x50];
    BottomUpInformation summary;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned char flags;
    char pad_21[0x13];
    unsigned char kind;
    char pad_35[6];
    unsigned field_3b;
    char pad_3f[0x19];
    CallInfo *info;
    unsigned char field_5c;
};
#pragma pack(pop)
struct tagFUNC {
    char pad_0[0xe4];
    unsigned flags;
};
struct tagBV {
    void *head;
    signed char pool;
};
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
extern const unsigned __int64 BIT_masks[];
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_dd00;
extern __declspec(thread) tagSYMBOL *tls_dd24;
extern __declspec(thread) unsigned tls_ec90;

typedef Tuple *(__fastcall *AppendSet)(Tuple *, unsigned);
void __fastcall ItfBuildOneSideCallInterf(int, AppendSet, Tuple *, tagSYMBOL *, Tuple *, unsigned,
                                         tagBV *, tagBV *, unsigned, tagBLOCK *, tagSSRTREE *, int, tagSSRTREE *);
void __fastcall ItfAddRestrictUserVarDerefSideEffect(Tuple *, tagBV *, unsigned, tagBLOCK *);
void __fastcall ItfBuildNoAliasCallInterf(Tuple *, tagBV *, unsigned, tagBLOCK *);
unsigned __fastcall ItfSrcPtrInterf(Tuple *, tagBV *, unsigned, tagBLOCK *);
int __fastcall WpaTupIsNoAliasCall(Tuple *);
int __fastcall ItfArgIsStructurePassedByValue(Tuple *);
void __fastcall ProcessOprGoingGlobal(Tuple *, tagBV *);
int __fastcall SSGetIsBottomUpSafe(tagSYMBOL *);
int __fastcall MscNumFormalParameters(tagSYMBOL *);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall BvFreePbv(tagBV *);
void __fastcall SbvFreeList(tagBV *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvCopy(tagBV *, tagBV *);

static __forceinline Tuple *Definition(Tuple *arg)
{
    return arg->sym->definition;
}

static __forceinline int IsArgument(Tuple *operand)
{
    return ((1u << operand->kind) & 6) && Definition(operand) &&
           (Definition(operand)->opcode == 0x50d || Definition(operand)->opcode == 0x524);
}

static __forceinline bool IsPointerArg(Tuple *operand)
{
    return (operand->sym->flags & 0x20) != 0;
}

static __forceinline tagBV *ParamSet(int pool)
{
    tagBV *set = BvAllocPbv((tagMEMPOOL)pool);
    set->pool = (signed char)pool;
    return set;
}

// @ 0x100d0d40 open 87% frame: 0x44 vs 0x48. Padding and dropping the unused callee argument still leave a shared zero in ebx and different summary dispatch.
void __fastcall ItfBuildCallInterf(Tuple *call, tagBV *defs, unsigned pas, tagSYM *, tagBLOCK *block)
{
    int fixed = 0;
    int variadic = 0;
    tagSYMBOL *callee;
    Tuple *args;
    if (call->kind == 0x12) {
        Tuple *target = call->src->next->next;
        callee = (tagSYMBOL *)Definition(target)->src->sym;
        args = target->next;
    } else {
        callee = Tuple::GetCallFeSym(call);
        args = call->src;
    }

    int useSummary = 0;
    if (CGnodes.value && !tls_dd00 && callee && callee != tls_dd24 && callee->kind == 4) {
        int checkSafe = (callee->field_3b >> 15) & 1;
        if ((!checkSafe || (callee->field_5c & 2)) && Read_info(callee) &&
            (checkSafe || !WpaTupIsNoAliasCall(call)) &&
            (!checkSafe || SSGetIsBottomUpSafe(callee)) &&
            Read_info(callee)->summary.get_ipRefDerefParamsBv()) {
            useSummary = 1;
            if (callee->flags & 0x40) {
                variadic = 1;
                if ((callee->field_3b >> 15) & 1)
                    fixed = MscNumFormalParameters(callee) - 1;
            } else {
                variadic = 0;
            }
        }
    }

    if ((!callee && call->src->kind == 2 && IsPointerArg(call->src)) ||
        call->src->opcode == 0x4fc || call->src->opcode == 0x500) {
        Tuple::AppendSrcSymSet(call, ItfSrcPtrInterf(call->src, defs, pas, block));
    }
    if (!useSummary && WpaTupIsNoAliasCall(call)) {
        ItfBuildNoAliasCallInterf(call, defs, pas, block);
        return;
    }

    if (useSummary && Read_info(callee)->summary.get_ipNotGlobalParamsBv()) {
        int index = call->kind == 0xe && (call->field_40 & 0x800) ? 1 : 0;
        if (call->kind == 0x12) {
            ProcessOprGoingGlobal(Definition(call->src)->src, defs);
            ProcessOprGoingGlobal(Definition(call->src->next)->src, defs);
        }
        for (Tuple *arg = args; arg; arg = arg->next) {
            if (!IsArgument(arg))
                continue;
            if ((variadic && index >= fixed) ||
                !SbvTestBit(Read_info(callee)->summary.get_ipNotGlobalParamsBv(), index) ||
                (call->dst && SbvTestBit(Read_info(callee)->summary.get_ipReturnedParamsBv(), index))) {
                ProcessOprGoingGlobal(Definition(arg)->src, defs);
            }
            ++index;
        }
    } else {
        for (Tuple *arg = call->src; arg; arg = arg->next) {
            if (IsArgument(arg) && !ItfArgIsStructurePassedByValue(arg))
                ProcessOprGoingGlobal(Definition(arg)->src, defs);
        }
    }

    int knownRefs, knownKills, safeNotRefd, safeNotKilled;
    tagBV *refs, *kills;
    tagSSRTREE *refGlobals, *killGlobals, *safeRefs, *safeKills;
    if (!useSummary) {
        knownKills = knownRefs = 0;
        refs = ParamSet(9);
        unsigned char index = 0;
        for (Tuple *arg = call->src->next; arg; arg = arg->next) {
            if (!IsArgument(arg))
                continue;
            if (IsPointerArg(arg)) {
                tagSBV *node = SbvGetOrAddNode(refs, index);
                node->bits |= BIT_masks[index & 63];
            }
            ++index;
        }
        kills = refs;
        refGlobals = killGlobals = 0;
        safeNotKilled = safeNotRefd = 0;
        safeRefs = safeKills = 0;
    } else {
        knownKills = Read_info(callee)->summary.get_ipNoUnknownKills() != 0;
        knownRefs = Read_info(callee)->summary.get_ipNoUnknownRefs() != 0;
        refs = Read_info(callee)->summary.get_ipRefDerefParamsBv();
        kills = Read_info(callee)->summary.get_ipKillDerefParamsBv();
        refGlobals = Read_info(callee)->summary.get_ipRefdGlobs();
        killGlobals = Read_info(callee)->summary.get_ipKilledGlobs();
        safeNotKilled = Read_info(callee)->summary.get_ipSafeGlobalNotKilled();
        if (tls_dccc->flags & 0x800) {
            safeNotRefd = 0;
            safeRefs = 0;
        } else {
            safeNotRefd = Read_info(callee)->summary.get_ipSafeGlobalNotRefd();
            safeRefs = Read_info(callee)->summary.get_ipRefdSafeGlobs();
        }
        safeKills = Read_info(callee)->summary.get_ipKilledSafeGlobs();
        if (variadic) {
            int index = 0;
            for (Tuple *arg = args; arg; arg = arg->next) {
                if (!IsArgument(arg))
                    continue;
                // Each qualifying argument starts from the original summary.
                if (index >= fixed && IsPointerArg(arg)) {
                    if (refs) {
                        refs = ParamSet(8);
                        SbvCopy(refs, Read_info(callee)->summary.get_ipRefDerefParamsBv());
                        SbvSetBit(refs, (unsigned long)index);
                    }
                    if (kills) {
                        kills = ParamSet(8);
                        SbvCopy(kills, Read_info(callee)->summary.get_ipKillDerefParamsBv());
                        SbvSetBit(kills, (unsigned long)index);
                    }
                }
                ++index;
            }
        }
    }

    // The original keeps the stack slot for the callee on both calls, but
    // ItfBuildOneSideCallInterf never reads it. Keep the declared signature.
    tls_ec90 = 2;
    ItfBuildOneSideCallInterf(knownRefs, Tuple::AppendSrcSymSet, call, callee, args, pas,
                              refs, defs, pas, block, refGlobals, !safeNotRefd, safeRefs);
    tls_ec90 = 1;
    ItfBuildOneSideCallInterf(knownKills, Tuple::AppendDstSymSet, call, callee, args, pas,
                              kills, defs, pas, block, killGlobals, !safeNotKilled, safeKills);
    tls_ec90 = 3;
    ItfAddRestrictUserVarDerefSideEffect(call, defs, pas, block);
    if (!useSummary && refs) {
        SbvFreeList(refs);
        BvFreePbv(refs);
    }
}
