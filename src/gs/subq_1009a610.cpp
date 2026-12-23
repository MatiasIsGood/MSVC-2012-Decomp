// GSOptCheckCallUseIsSafe (gs.obj): whether one use of a call argument is a safe address expression.
#include "tuple.h"

struct tagBV;
struct tagPARAMPTRGSINFO {
    unsigned short bits;    // 0x00: 5 bits of argument index, then 5 and 6 more
    unsigned short field_2; // 0x02
};
class BottomUpInformation {
public:
    tagPARAMPTRGSINFO *get_ipParamPtrGSInfo();
    unsigned char get_ipParamPtrGSInfoCount();
    tagBV *get_ipReturnedParamsBv();
};
struct FunctionInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned attributes;    // 0x3b
    char field_3f[0x19];
    FunctionInfo *info;     // 0x58
};
#pragma pack(pop)
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;      // 0x18
};

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite {};
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern __declspec(thread) char tls_8[];

// The thread's state, reached through its address so the base stays in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline int &ThreadState_dd00()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(int *)(state + 0xdcf8);
}

tagPARAMPTRGSINFO *__fastcall GSOptGetCallArgumentInfo(tagSYMBOL *sym, int index);
int __fastcall GSOptCheckUseIsSafe(Tuple *t, Tuple *use, tagSYM **pbase, unsigned __int64 *poffset,
                                   unsigned __int64 *pscale, int *pflag);
int __fastcall GSOptCheckOffsetAndScale(Tuple *t, tagSYM **pbase, unsigned __int64 *poffset,
                                        unsigned __int64 *pscale);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
extern "C" __int64 allmul(__int64, __int64);

// @ 0x1009a610 open 91% regalloc: prologue keeps call/sym/index in esi/ebx/memory instead of ebx/edi/esi (frame 0x28 vs 0x20); the attributes test folds to a bit test; both tail copies' 64-bit compare sequence differs
int __fastcall GSOptCheckCallUseIsSafe(Tuple *call, Tuple *use, tagSYM **pbase,
                                       unsigned __int64 *poffset,
                                       unsigned __int64 *pscale, int *pflag)
{
    tagSYMBOL *sym = Tuple::GetCallFeSym(call);
    tagSYM *base = 0;
    unsigned __int64 offset = 0;
    unsigned __int64 scale = 1;
    unsigned index = 1;

    if (!CGnodes.value || ThreadState_dd00())
        return 0;
    if (!sym)
        return 0;
    unsigned attributes = sym->attributes;
    if ((attributes >> 10) & 1)
        return 0;
    if (!((attributes >> 15) & 1))
        return 0;
    if (!sym->info->bottomUp.get_ipParamPtrGSInfo())
        return 0;

    Tuple *t = call->src;
    while (t && t != use) {
        if ((1 << t->kind) & 6) {
            Tuple *def = t->sym->definition;
            if (def) {
                if (def->opcode == 0x50d) {
                    ++index;
                } else if (def->opcode == 0x524) {
                    // the original takes the position out of the tuple's own bits here
                    unsigned n = ((unsigned)t >> 5) & 0x1f;
                    if (n > 0) {
                        unsigned count = 0;
                        Tuple *p = call->src->next;
                        do {
                            if (((1 << p->kind) & 6) && p->sym->definition &&
                                p->sym->definition->opcode == 0x50d) {
                                if (++count >= n)
                                    break;
                            }
                            p = p->next;
                        } while (1);
                        if (!GSOptCheckOffsetAndScale(p->sym->definition->src, pbase, poffset, pscale))
                            return 0;
                        if (*pbase != 0)
                            break;
                    }
                }
            }
        }
        t = t->next;
    }

    tagPARAMPTRGSINFO *info = GSOptGetCallArgumentInfo(sym, index);
    if (!info)
        return 0;
    if (call->dst) {
        tagBV *returned = sym->info->bottomUp.get_ipReturnedParamsBv();
        if (!returned || SbvTestBit(returned, index - 1)) {
            tagPARAMPTRGSINFO *retInfo = GSOptGetCallArgumentInfo(sym, 0);
            if (!retInfo)
                return 0;
            if (retInfo->bits & 0x3e0)
                return 0;
            if (!((1 << call->dst->kind) & 6))
                return 0;
            if (!call->dst->sym->definition)
                return 0;
            Tuple *found = 0;
            Tuple *use2 = 0;
            Tuple::FindUse(call, &use2);
            if (!GSOptCheckUseIsSafe(found, use2, &base, &offset, &scale, pflag))
                return 0;
            offset += retInfo->field_2;
        }
    }

    if (info->bits & 0x3e0) {
        unsigned n = (info->bits >> 5) & 0x1f;
        if (n > 0) {
            unsigned count = 0;
            Tuple *p = call->src->next;
            do {
                if (((1 << p->kind) & 6) && p->sym->definition &&
                    p->sym->definition->opcode == 0x50d) {
                    if (++count >= n)
                        break;
                }
                p = p->next;
            } while (1);
            if (!GSOptCheckOffsetAndScale(p->sym->definition->src, pbase, poffset, pscale))
                return 0;
            if (*pbase == 0) {
                *pscale = (unsigned __int64)allmul((__int64)((info->bits >> 10) & 0x3f), (__int64)*pscale);
                *poffset = (unsigned __int64)allmul((__int64)*pscale, (__int64)*poffset);
                *poffset += info->field_2;
                *pscale = 1;
                unsigned __int64 value = (unsigned __int64)allmul((__int64)offset, (__int64)scale);
                if (value > *poffset)
                    *poffset = value;
                return 1;
            }
        }
    }

    if (base != 0) {
        if (*pbase != 0)
            return 0;
        *pbase = base;
    }
    *poffset += info->field_2;
    *pscale = (unsigned __int64)allmul((__int64)((info->bits >> 10) & 0x3f), (__int64)*pscale);
    if (scale < *pscale)
        *poffset = offset;
    else if (scale > *pscale) {
        *pscale = scale;
        *poffset = offset;
    } else if (offset > *poffset)
        *poffset = offset;
    return 1;
}
