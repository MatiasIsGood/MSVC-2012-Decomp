// Batch 126: pogoinline.obj (PogoInlineEntryBlockFromBranchNum, PogoInlineFindPartialInlinee)
// and coff.obj (coff_fix2faroffsets48).
#include "fleet/pogoinline_s056.h"

// ---- coff.obj ----

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

// The fields of a symbol coff.obj reads: at +0xc the symbol of its section.
struct CoffSymbolView {
    char pad_0[0xc];
    tagSYMBOL *field_c;
};

// The thread block at offset 8, as coff.obj sees it.
struct CoffTls {
    char pad_0[0x6e4];
    int field_6e4;
};

struct DATABUF {
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
};

extern "C" int __tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)

// The thread's block, reached the way the original does: fs:[0x2c] -> slot -> +8.
#define TLS8 ((CoffTls *)(*(char **)(__readfsdword(0x2c) + __tls_index * 4) + 8))

long __fastcall coff_sectid(tagSYMBOL *);
void __fastcall coff_fixup(unsigned long, tagSYMBOL *, unsigned short);

// @ 0x101b63a0 open 93% regalloc: off and the TLS index take each other's registers (original: off esi, index/state edi); every instruction matches otherwise
void __fastcall coff_fix2faroffsets48(unsigned long off, tagSYMBOL *sym1, tagSYMBOL *sym2, DATABUF *buf)
{
    CoffSymbolView *s1 = (CoffSymbolView *)sym1;
    CoffSymbolView *s2 = (CoffSymbolView *)sym2;
    if (s1->field_c) {
        CoffTls *state = TLS8;
        if (!state || !state->field_6e4 || !SymbolEmission::DeferSymbolEmission.value)
            coff_sectid(s1->field_c);
    }
    if (s2->field_c) {
        CoffTls *state = TLS8;
        if (!state || !state->field_6e4 || !SymbolEmission::DeferSymbolEmission.value)
            coff_sectid(s2->field_c);
    }
    CoffTls *state = TLS8;
    if (state && state->field_6e4)
        buf->Fixup(off, sym1, 0xb);
    else
        coff_fixup(off, sym1, 0xb);
    if (state && state->field_6e4)
        buf->Fixup(off + 4, sym2, 0xb);
    else
        coff_fixup(off + 4, sym2, 0xb);
    if (state && state->field_6e4)
        buf->Fixup(off + 8, sym1, 0xa);
    else
        coff_fixup(off + 8, sym1, 0xa);
    if (state && state->field_6e4)
        buf->Fixup(off + 0xa, sym2, 0xa);
    else
        coff_fixup(off + 0xa, sym2, 0xa);
}

// ---- pogoinline.obj ----

// A tuple as pogoinline.obj reads it: the instruction kind, the branch probe at
// +0x28, and the extra branch field at +0x3c.
struct PogoTupleView {
    char pad_0[8];
    unsigned long opcode;      // 0x8
    unsigned char kind;         // 0xc
    char pad_d[0xb];
    PogoTupleView *prev;        // 0x18
    char pad_1c[0xc];
    tagPROBEINFO *field_28;     // 0x28
    char pad_2c[0x10];
    int field_3c;               // 0x3c
};

// The branch probe fields PogoGetBranchStatus and the bit-number expression read.
struct tagPROBEINFO {
    char pad_0[8];
    unsigned field_8;           // 0x8
    char pad_c[8];
    unsigned char field_14;     // 0x14
};

// A flow-graph arc: at +0xc the block it leads to.
struct tagARC {
    char pad_0[0xc];
    tagBLOCK *destination;      // 0xc
};

int __fastcall PogoGetBranchStatus(tagPROBEINFO *);
int __fastcall PogoBranchInverted(Tuple *);
void __fastcall FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);

// Whether an opcode of a branch tuple is one of the real branch opcodes.
static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// @ 0x102105f0 open 100% frame: the original saves ebx, esi and edi in the prologue; this build shrink-wraps them past the early null return. Body and block order match; shrinkwrap:off should prove it
tagBLOCK *__fastcall PogoInlineEntryBlockFromBranchNum(tagBLOCK *block, unsigned int branchNum)
{
    if (!block)
        return 0;
    do {
        if (branchNum == 0 && block->field_b8 == 1)
            return block;
        PogoTupleView *t = (PogoTupleView *)((Tuple *)block->field_20)->prev;
        if (t->kind == 0x11 && (t->field_3c || IsBranchOpcode(t->opcode))) {
            tagPROBEINFO *info = t->field_28;
            unsigned num = 2 * info->field_14 + info->field_8;
            int status = PogoGetBranchStatus(info);
            int taken = (status == 1);
            int mismatch = PogoBranchInverted((Tuple *)t) != taken;
            tagARC *takenArc, *notTakenArc;
            tagARC *arc = 0;
            if (branchNum == num + 1) {
                FgTakenNotTaken(block, &takenArc, &notTakenArc);
                arc = mismatch ? notTakenArc : takenArc;
            } else if (branchNum == num) {
                FgTakenNotTaken(block, &takenArc, &notTakenArc);
                arc = mismatch ? takenArc : notTakenArc;
            }
            if (arc)
                return arc->destination;
        }
        block = block->next0;
    } while (block);
    return 0;
}

// The object at the head of a tagFUNC: its call graph node at +0x58, a flags byte at +0xae.
struct FuncHead {
    char pad_0[0x58];
    tagCALLGRAPHNODE *node;     // 0x58
    char pad_5c[0xae - 0x5c];
    unsigned char flags_ae;     // 0xae
};

// The thread block at offset 0: the block count at +0xdc50.
struct PogoInlineTls {
    char pad_0[0xdc50];
    int field_dc50;
};
extern __declspec(thread) PogoInlineTls tls_0;

struct tagGRAPH;
void __fastcall GrInitUnvisited(tagGRAPH *);
void __fastcall GrInitUnvisited2(tagGRAPH *);
// FbvCreate's public name takes a count too (bitvect.obj); pogoinline.h knows the one-argument form only.
extern tagBV *__fastcall FbvCreate(tagMEMPOOL n, unsigned long count);
int PogoInlineMarkPtInlBlocks(tagFLOWGRAPH *, tagBLOCK *, __int64, int, tagBV *, int *);

// @ 0x10210700 open 88% frame: the original has the 8-aligned frame (and esp, -8) with a 4-byte hole; the build gives an ebp frame, and registers and block order differ after that
int __fastcall PogoInlineFindPartialInlinee(tagFUNC *f, tagPOGODATASET *ds)
{
    FuncHead *head = (FuncHead *)f->next;
    tagCALLGRAPHNODE *node = head->node;
    tagPGD *pgd = node->pgd;
    tagFLOWGRAPH *fg = (tagFLOWGRAPH *)pgd->field_58;
    tagBV *bv = BvAllocPbv((tagMEMPOOL)0x14);
    *(unsigned char *)&bv->bits = 0x14;
    ds->field_40 = (int)bv;
    if ((head->flags_ae & 0x60) == 0x20)
        return 0;
    if (*(__int64 *)&fg->first->weight_lo == 0)
        return 0;
    GrInitUnvisited((tagGRAPH *)fg);
    GrInitUnvisited2((tagGRAPH *)fg);
    int n = 0;
    if (!PogoInlineMarkPtInlBlocks(fg, fg->first, (unsigned long)node->field_d3, 0, bv, &n))
        return 0;
    if (bv->words == 0)
        return 0;
    if (n == 0)
        return 0;
    tls_0.field_dc50 = fg->field_4->field_b8 + 1;
    tagBV *bv2 = FbvCreate((tagMEMPOOL)9, fg->field_4->field_b8 + 1);
    tagBLOCKLIST *list = PogoInlineFindRmdrEntries(fg, ds, bv, bv2);
    if (!list)
        return 0;
    list = PogoInlinePruneRmdr(fg, bv, bv2, list);
    if (!list)
        return 0;
    tagFLOWGRAPH *fg2 = (tagFLOWGRAPH *)f->field_8;
    GrInitUnvisited((tagGRAPH *)fg2);
    tagBV *bv3 = FbvCreate((tagMEMPOOL)9, fg2->field_4->field_b8 + 1);
    if (PogoInlineThwartedPath(f, fg2->first, bv, bv3))
        return 0;
    PogoInlineSplitDataSet(node, ds, bv2, list);
    PogoInlineMarkDirectSubstParams(f, ds, bv3);
    tls_0.field_dc50 = fg->field_4->field_b8 + 1;
    BvFreePbv(bv3);
    return 1;
}
