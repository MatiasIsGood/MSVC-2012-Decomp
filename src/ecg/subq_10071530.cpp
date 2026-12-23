// Extended call graph: classify the call instructions of a function.
#include "tuple.h"

struct tagBLOCK;
struct tagFUNC {
    tagSYMBOL *symbol;         // +0
    tagBLOCK **blocks;         // +8
    char field_c[0x24 - 0xc];
    tagSYMBOL *field_24;       // +0x24
    char field_28[0xe6 - 0x28];
    unsigned char field_e6;    // +0xe6
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;              // +0x1c
    Tuple *last;               // +0x20
};
struct tagBV {
    void *bits;                // +0
    unsigned char pool;        // +4
};
struct tagRICHTYPE;
struct tagCALLGRAPHNODE;
enum tagMEMPOOL { PoolZero };
#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned field_0;
    const char *name;
    char field_8[0x20];
    unsigned long id;          // +0x28
    unsigned field_2c;
    tagRICHTYPE *type;         // +0x30
    unsigned char kind;        // +0x34
    char field_35[6];
    unsigned flags;            // +0x3b
    char field_3f[0x11];
    unsigned char functionKind; // +0x50
    char field_51[7];
    tagCALLGRAPHNODE *node;    // +0x58
};
#pragma pack(pop)
struct tagRICHTYPE {
    unsigned field_0;
    unsigned char kind;        // +4
    char field_5[0xb];
    void *modifiers;
    tagRICHTYPE *base;         // +0x14
};
struct tagCALLGRAPHNODE {
    char field_0[0xb3];
    unsigned char flags;       // +0xb3
    char field_b4[0x40];
    unsigned short firstSite, endSite;
    union {
        void *sites;
        tagSYMBOL *target;     // +0xf8
    };
};

struct tagBV *g_103e7290;
struct tagBV *g_103e7294;

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void ECGAllocateVirtualCalleeTypeMap(tagFUNC *);
tagRICHTYPE *ECGIsBaseClassConstructorVftableCandidate(tagSYMBOL *, tagBV *);
int IsConstructor(tagSYMBOL *);
int ECGIsVftableSettingInstruction(Tuple *);
int ECGInvasionAnalysisProcessInvadingCall(Tuple *, tagBV *, tagBV *);
tagCALLGRAPHNODE *ECGInvasionAnalysisProcessVirtualCall(Tuple *, tagCALLGRAPHNODE *);
void ECGGetInvadingTypesFromCatch(Tuple *, tagBV *);
void ECGMarkAddressTakenFunction(tagSYMBOL *);
namespace TypeSystem {
int DoTypeOptimizations();
tagRICHTYPE *EnclosingAggregateTypeOfFunction(tagRICHTYPE *);
int TypeHasVftable(tagRICHTYPE *);
}

// @ 0x10071530 open 47% partial: only the entry checks, the bit-vector setup and the head of the call loop are decoded
void __fastcall ECGAnalyzeCallInstructions(tagFUNC *f)
{
    tagBV *bits0 = 0;
    int vftable = 0;
    int ctor = 0;
    tagBV *bits1, *bits2, *bits3;
    Tuple *t;

    if (!TypeSystem::DoTypeOptimizations())
        return;
    if (f->field_e6 & 1) {
        for (t = f->blocks[0]->first; t; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            if (t->kind != 0x11)
                continue;
            if (Tuple::HasBranchLabel(t))
                break;                  // 0x1029a532: scan on for a label naming its src
            tagSYMBOL *sym = Tuple::GetCallFeSym(t);
            if (!sym)
                return;
            sym->node->flags |= 8;
            sym->node->target = sym;
            return;
        }
        return;
    }
    ECGAllocateVirtualCalleeTypeMap(f);
    if (ECGIsBaseClassConstructorVftableCandidate(f->symbol, 0)) {
        bits0 = BvAllocPbv((tagMEMPOOL)8);
        bits0->pool = 8;
    }
    if (IsConstructor(f->symbol)) {
        tagRICHTYPE *type = f->symbol->type;
        while (type->kind == 5)
            type = type->base;
        if (TypeSystem::TypeHasVftable(TypeSystem::EnclosingAggregateTypeOfFunction(type)))
            vftable = 1;
    }
    bits1 = BvAllocPbv((tagMEMPOOL)8);
    bits1->pool = 8;
    bits2 = BvAllocPbv((tagMEMPOOL)8);
    bits2->pool = 8;
    bits3 = BvAllocPbv((tagMEMPOOL)8);
    bits3->pool = 8;
    for (t = f->blocks[0]->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (vftable) {
            if (ECGIsVftableSettingInstruction(t))
                ctor = 1;
            continue;
        }
        if (t->opcode == 0x57e) {
            ECGGetInvadingTypesFromCatch(t, bits1);
            continue;
        }
        if (t->kind == 0xe) {
            tagSYMBOL *sym = Tuple::GetCallFeSym(t);
            if (sym) {
                if (sym->flags & 0x8000) {
                    if (!bits0 || ctor)
                        ;
                }
            }
            continue;
        }
    }
    if (bits3->bits) {
    }
    SbvOr(g_103e7290, bits1);
    SbvOr(g_103e7294, bits2);
    SbvFree(bits1);
    SbvFree(bits2);
    SbvFree(bits3);
    if (bits0)
        SbvFree(bits0);
}
