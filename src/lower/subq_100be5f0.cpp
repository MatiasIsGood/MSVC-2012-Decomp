// @ 0x100be5f0 open 44% inline: 2012 inlines the bit-vector helpers and differs from the 2005 source
#include "sym.h"

enum tagMEMPOOL : int;
tagBV *SbvCreate(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
void *getmem(unsigned, unsigned);

extern tagSYM RegSym[];
extern tagSYM RegSymByte[];
extern unsigned long RegAttrib[];
extern int PogoMasterFlag;
extern int BottomOpt;
extern int DoCapProbes;
extern int DoFastCapProbes;
extern tagSYM *CapProfilingSsr;
extern tagSYM *CapStartProfilingSsr;
extern tagSYM *CapEndProfilingSsr;
extern int CGnodes;
extern TupleType g_103fa7e4;
extern __declspec(thread) char *tls_113ec;
extern __declspec(thread) char *tls_5cc;

void __fastcall LoInsertIntermediateDstTmp(Tuple *call);

static __forceinline unsigned Raw32(void *p, unsigned off)
{
    return *(unsigned *)((char *)p + off);
}

// Adds the registers a call clobbers (those the callee does not preserve) to a
// TK_REGSET destination tuple.
void __fastcall LoAddCallScratchRegs(Tuple *call)
{
    tagBV *sv = SbvCreate((tagMEMPOOL)1);
    tagBV *used = 0;
    Tuple *target = call->src;
    tagSYM *fs = 0;
    int known = 1;
    unsigned r, n;
    Tuple *l;

    if (target->kind == 4) {
        fs = (tagSYM *)target->sym;
    } else if (((1 << target->kind) & 0x1e) != 0 &&
               (fs = (tagSYM *)Raw32(*(void **)((char *)target->sym + 0xc), 0xc)) != 0 &&
               (Raw32(fs, 0x38) & 0x400)) {
        // check the callee's register summary below
    } else {
        fs = 0;
    }
    if (fs && *(unsigned char *)((char *)fs + 0x34) == 4 && (Raw32(fs, 0x38) & 0x4000) &&
        BottomOpt && *(void **)((char *)fs + 0x58) &&
        (*(void **)((char *)fs + 0x58) == (void *)fs ||
         (PogoMasterFlag == 1 && Raw32(fs, 0xac) == Raw32(*(void **)((char *)fs + 0x58), 4))) &&
        *(void **)(Raw32(*(void **)((char *)fs + 0x58), 0) + 0x10) != 0) {
        used = *(tagBV **)(Raw32(*(void **)((char *)fs + 0x58), 0) + 0x10);
        known = 2;
    }
    if ((DoCapProbes != 0 || DoFastCapProbes != 0) && call->src->kind == 4 &&
        ((tagSYM *)call->src->sym == CapProfilingSsr || call->src->sym == CapStartProfilingSsr ||
         call->src->sym == CapEndProfilingSsr)) {
        // a profiling call keeps no scratch registers
    } else if (known != 0) {
        if (known == 1)
            used = 0;
        for (r = 1; r < 0x10; r++)
            if ((RegAttrib[r] & 0xb) == 0)
                if ((used == 0 || SbvTestBit(used, r)) && Tuple::FindDstRegInterf(call, &RegSym[r]) == 0)
                    SbvSetBit(sv, r);
        for (r = 0x4c; r < 0x54; r++)
            if ((used == 0 || SbvTestBit(used, r)) && Tuple::FindDstRegInterf(call, &RegSym[r]) == 0)
                SbvSetBit(sv, r);
        for (r = 0x54; r < 0x5c; r++)
            if ((used == 0 || SbvTestBit(used, r)) && Tuple::FindDstRegInterf(call, &RegSym[r]) == 0)
                SbvSetBit(sv, r);
        if (Raw32(tls_5cc, 0) & 0x10000) {
            if (fs == 0 || !(Raw32(fs, 0x38) & 0x10000)) {
                n = (call->kind == 0x12) ? (Raw32(0, 0) & 7) : 8;
                for (r = 0x1f; r < n + 0x1f && r < 0x27; r++)
                    if ((used == 0 || SbvTestBit(used, r)) && Tuple::FindDstRegInterf(call, &RegSym[r]) == 0)
                        SbvSetBit(sv, r);
            }
            LoInsertIntermediateDstTmp(call);
        }
    }
    if (*(void **)sv == 0) {
        *(void **)sv = tls_5cc;
        tls_5cc = (char *)sv;
    } else {
        l = Tuple::MakeRegSet(sv);
        Tuple::AppendDst(call, l);
    }
    for (l = call->dst; l; l = l->next) {
        if (l->kind == 1 && ((tagSYM *)l->reg)->kind == 2 && (l->type.bits & 0xfff) == 1) {
            tagSYM *rs;
            if (Raw32((char *)l->reg, 0x28) == 0)
                rs = &RegSymByte[Raw32((char *)l->reg, 0x20)];
            else
                rs = &RegSym[Raw32((char *)l->reg, 0x20) - 4];
            if (Tuple::FindDstRegInterf(call, rs) == 0) {
                Tuple *n2 = Tuple::MakePhysReg(0x80, g_103fa7e4);
                n2->sym = rs;
                n2->reg = (tagSYM *)rs;
                Tuple::AppendDst(call, n2);
            }
        }
    }
}
