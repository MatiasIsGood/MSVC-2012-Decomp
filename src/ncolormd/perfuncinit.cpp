// Machine-dependent register availability for both allocation paths.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct tagBV;
struct Register {
    char field_0[9];
    unsigned char flags;
    char field_a[0x16];
    unsigned long number;
    char field_24[0x40];
};

#pragma pack(push, 1)
struct FunctionSymbol {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x8a];
    unsigned field_ae;
};
#pragma pack(pop)

struct Block {
    char field_0[0x1c];
    Tuple *marker;
};
struct Graph { Block *first; };
struct tagFUNC {
    FunctionSymbol *symbol;
    unsigned field_4;
    Graph *graph;
    char field_c[0x40];
    unsigned field_4c;
    char field_50[8];
    unsigned long reserved;
    unsigned char frameFlags;
    char field_5d[0x17];
    Register *reg74, *reg78, *reg7c;
    unsigned field_80, field_84;
    char field_88[0x5c];
    unsigned flags, flags2;
};

struct RegisterSets {
    tagBV *qword, *dword, *word, *byte;
};

struct RegState {
    char field_0[0xdcf4];
    unsigned field_dcf4;
    char field_dcf8[0x10];
    unsigned field_dd08;
    char field_dd0c[0x1073c - 0xdd0c];
    int profile;
    char field_10740[0x113f4 - 0x10740];
    Register *regs;
    char field_113f8[0x116c8 - 0x113f8];
    unsigned frame;
    char field_116cc[0x1196c - 0x116cc];
    unsigned field_1196c;
    RegisterSets available;
    char field_11980[0x34];
    RegisterSets extended;
    unsigned long *order;
};
extern __declspec(thread) RegState tls_0;
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa33c, g_103fa324;

void LocalizeBVs();
void StkSetStackAlignment(tagFUNC *);
void MdmSetFramePointerRegs(tagFUNC *);
void NColMdSetAvailReg(unsigned long);
void NColMdClrAvailReg(unsigned long);
void SbvMinus(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void RgnPropagateRegionsThruFlowGraph(tagFUNC *);

char *getmem(unsigned pool, unsigned size);
enum tagMEMPOOL { RegisterPool = 0 };
inline void *__cdecl operator new[](unsigned size, tagMEMPOOL pool)
{
    return getmem(pool, size);
}

static __forceinline unsigned long *makeOrder(unsigned count)
{
    return new (RegisterPool) unsigned long[count];
}

// The original reloads the thread's register table separately for each check.
static __forceinline bool isDefault(Register *const &reg)
{
    _ReadWriteBarrier();
    return reg == &tls_0.regs[5];
}

// @ 0x100925b0 open 94% schedule: the final line copy uses a 16-bit load instead of movzx, and the cold blocks differ
void NColMdPerFuncInit(tagFUNC *func)
{
    LocalizeBVs();
    unsigned long *order = makeOrder(16);
    // The TLS lookup comes after the checked array allocation.
    _ReadWriteBarrier();
    tls_0.order = order;
    StkSetStackAlignment(func);
    if (!(func->frameFlags & 1) || (func->symbol->flags & 0x400)) {
        func->frameFlags &= ~1;
        func->field_4c = 16;
    }
    MdmSetFramePointerRegs(func);
    tls_0.frame = func->frameFlags & 1;
    NColMdSetAvailReg(6);
    if ((func->flags & 0x4801000) || (func->flags2 & 0x100))
        NColMdClrAvailReg(6);

    if (tls_0.profile == 1 && !(func->symbol->field_ae & 0x800)) {
        NColMdClrAvailReg(12);
        NColMdClrAvailReg(11);
        NColMdClrAvailReg(13);
    } else {
        NColMdSetAvailReg(12);
        NColMdSetAvailReg(11);
        NColMdSetAvailReg(13);
        if (func->flags2 & 0x1000) {
            SbvMinus(tls_0.available.qword, tls_0.extended.qword);
            SbvMinus(tls_0.available.dword, tls_0.extended.dword);
            SbvMinus(tls_0.available.word, tls_0.extended.word);
            SbvMinus(tls_0.available.byte, tls_0.extended.byte);
        } else {
            SbvOr(tls_0.available.qword, tls_0.extended.qword);
            SbvOr(tls_0.available.dword, tls_0.extended.dword);
            SbvOr(tls_0.available.word, tls_0.extended.word);
            SbvOr(tls_0.available.byte, tls_0.extended.byte);
        }
    }

    if (func->reg7c != &tls_0.regs[5])
        NColMdClrAvailReg(func->reg7c->number);
    if (func->reg74 != &tls_0.regs[5])
        NColMdClrAvailReg(func->reg74->number);
    if (func->reg78 != &tls_0.regs[5])
        NColMdClrAvailReg(func->reg78->number);
    if (func->flags2 & 0x4000000)
        NColMdClrAvailReg(6);
    if (func->field_84 != func->field_80 && !(func->flags & 0x80000))
        RgnPropagateRegionsThruFlowGraph(func);

    if (!tls_0.field_dcf4 || FWvmSafe.value)
        return;
    unsigned flags = func->flags2;
    if (!(flags & 0x4000000)
        && tls_0.profile != 1 && !(func->flags & 0x80000) && !(func->symbol->flags & 0x400)
        && isDefault(func->reg7c) && isDefault(func->reg74)
        && isDefault(func->reg78) && tls_0.field_1196c >= 6u * (tls_0.field_dd08 ? 24 : 12)
        && !(flags & 0x80) && SbvTestBit(tls_0.available.qword, 6)
        && !(tls_0.regs[6].flags & 0x10)) {
        func->reserved = 6;
        tls_0.regs[6].flags |= 0x10;
        NColMdClrAvailReg(6);
        Tuple *anchor = Tuple::FindNext(func->graph->first->marker, 0x16);
        Tuple *save = Tuple::MakeExcept(0x577, g_103fa33c);
        save->line = anchor->line;
        Tuple::AppendSrc(save, Tuple::MakePhysReg(func->reserved, g_103fa324));
        Tuple::InsertAfter(anchor, save);
    }
}
