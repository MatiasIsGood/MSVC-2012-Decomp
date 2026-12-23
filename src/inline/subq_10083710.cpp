// @ 0x10083710 open 15% partial: only the entry is reconstructed (tls_eba4 clear, pogoFlag==1 PogoCgInlBenefit path, SSGetEEAlwaysPartialInline/MscCheckNoReturn, the entry-flag guards with IsReadDeterministic/SSGetIsExpanding); the block-compare collection, size bookkeeping and register-pressure part are not.
// InlCollectInfo: collects the per-function inlining information (block
// compare info, sizes, register pressure), inline.obj.
#pragma warning(disable: 4091)

class Tuple;
struct tagFUNC { char pad_0[8]; void *graph; };

extern int tls_index;
struct InlineTls {
    char pad_0[0xdcf4];
    int field_dcf4;                                // +0xdcf4
    char pad_dcf8[0xeba4 - 0xdcf8];
    int field_eba4;                                // +0xeba4
    char pad_eba8[0x1073c - 0xeba8];
    int pogoFlag;                                  // +0x1073c
};
extern __declspec(thread) InlineTls tls_0;

int SSGetEEAlwaysPartialInline(void *entry);
void MscCheckNoReturn(tagFUNC *);
int IsReadDeterministic(void *entry);
int SSGetIsExpanding(void *entry);
void PogoCgInlBenefit(tagFUNC *);

void __fastcall InlCollectInfo(tagFUNC *f)
{
    int hasSideEffect = 0;
    (void)hasSideEffect;

    tls_0.field_eba4 = 0;
    if (tls_0.pogoFlag == 1) {
        PogoCgInlBenefit(f);
        return;
    }
    if (!SSGetEEAlwaysPartialInline(*(void **)f))
        MscCheckNoReturn(f);
    void *e = *(void **)f;
    if (!(*(unsigned char *)((char *)e + 0x5c) & 0x40))
        return;
    if (tls_0.field_dcf4 == 0)
        return;
    if (*(int *)((char *)e + 0x58) == 0)
        return;
    if (!IsReadDeterministic(e))
        return;
    if (SSGetIsExpanding(e))
        return;
}
