// @ 0x10158ea0 open 7% partial: only the entry prologue is reconstructed (InDPStubProcessing early return, TLS field init, LoptFindCandidates(loop,3)/LoptGetCandidate, dominance test); the remaining ~1700 bytes of the block-move-init search and generation are not.
// LoptBlockMoveInit: tries to turn a loop's compare into a block move init,
// globlopt.obj.
#pragma warning(disable: 4091)

struct tagBLOCK;
struct tagFUNC { char pad_0[8]; void *graph; char pad_c[0x3c]; int field_48; };
struct tagLOOP {
    char pad_0[0x28];
    int field_28;                                   // +0x28
};
class Tuple {
public:
    char pad_0[0x20];
    unsigned short field_20;                        // +0x20
};

extern int tls_index;
struct GloboptTls {
    char pad_0[0xdcb0];
    int field_dcb0;                                // +0xdcb0
    char pad_dcb4[8];
    int field_dcbc;                                // +0xdcbc
    char pad_dcc0[0x4b34];
    int field_123f4;                               // +0x123f4
    char pad_123f8[0xb0a8];
    int field_ddc0;                                // (placeholder, unused)
};
extern __declspec(thread) GloboptTls tls_0;

int InDPStubProcessing();
int LoptFindCandidates(tagLOOP *, int);
Tuple *LoptGetCandidate();
tagBLOCK *FindBlock(Tuple *);
int LoptBlockDominatesAllExits(tagBLOCK *, tagLOOP *);

void __fastcall LoptBlockMoveInit(tagLOOP *loop, tagFUNC *func)
{
    if (InDPStubProcessing())
        return;
    if (tls_0.field_123f4 != 0)
        return;
    if (loop->field_28 == 0)
        return;
    if (!LoptFindCandidates(loop, 3))
        return;
    Tuple *candidate = LoptGetCandidate();
    if (!candidate)
        return;
    tls_0.field_dcbc = candidate->field_20;
    if (candidate->field_20 == 0)
        return;
    tls_0.field_dcb0 = candidate->field_20 + func->field_48;
    tagBLOCK *block = FindBlock(candidate);
    if (!LoptBlockDominatesAllExits(block, loop))
        return;
}
