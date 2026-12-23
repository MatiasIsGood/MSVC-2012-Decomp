// Summarizes the function's memory behaviour for its callers: per pointer
// parameter what may be written/read/returned through it, and whether anything
// touches memory outside the parameters' sets.
#include "tuple.h"

struct tagFUNC {
    void *entry;               // +0
    void *field_4;             // +4
    void *fg;                  // +8
    char field_c[0x3c];
    int baseLine;              // +0x48
    char field_4c[0x98];
    unsigned flags_e4;         // +0xe4
};
struct tagSSR_FUNC {
    char field_0[0x58];
    void *field_58;            // +0x58
};
struct tagSSR {
    char field_0[0x3b];
    unsigned char attr;        // +0x3b
};
class BottomUpInformation {
    char field_0[0x68];
public:
    void *field_68;            // +0x68
    void *field_6c;            // +0x6c
    void *field_70;            // +0x70
    bool CanWriteRealValue();
};
struct tagBV {
    char field_0[4];
    unsigned char field_4;
};
struct ParamSym {
    char field_0[0xc];
    void *base;                // +0xc
};
struct ParamBase {
    char field_0[4];
    tagSSR *ssr;               // +4
};
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) unsigned tls_ecd4;    // ItfParamPasTableSz
extern __declspec(thread) void **tls_ecd0;      // ItfParamPasTable

tagBV *BvAllocPbv(int);
char *getmem(unsigned, unsigned);

// @ 0x1004f680 open 9% partial: only the entry-tuple parameter scan, the three BvAllocPbv sets and the PAS table allocation are reconstructed (2705-byte body); profile block order
void __fastcall ItfSummarizeFuncInterf(tagFUNC *f, unsigned defLo, unsigned defHi)
{
    unsigned hasRet;
    unsigned nParams;
    unsigned nPtrParams;
    Tuple *p;

    Tuple *entryTup = *(Tuple **)(*(char **)((char *)f + 8) + 0x1c);
    while (entryTup->kind != 0x17)
        entryTup = entryTup->next;
    hasRet = f->field_4 != 0 ? 1 : 0;
    nParams = hasRet;
    nPtrParams = hasRet;
    for (p = (Tuple *)entryTup->field_2c; p; p = p->next) {
        tagSSR *ssr = ((ParamBase *)((ParamSym *)p->sym)->base)->ssr;
        unsigned bt = ssr->attr & 0x1f;
        if (bt == 3 || bt == 4 || bt == 0xc)
            nPtrParams++;
        nParams++;
    }
    BottomUpInformation *info = (BottomUpInformation *)((tagSSR_FUNC *)f->entry)->field_58;
    tagBV *bv = BvAllocPbv(5);
    bv->field_4 = 5;
    if (info->CanWriteRealValue())
        info->field_6c = bv;
    bv = BvAllocPbv(5);
    bv->field_4 = 5;
    if (info->CanWriteRealValue())
        info->field_70 = bv;
    bv = BvAllocPbv(5);
    bv->field_4 = 5;
    if (info->CanWriteRealValue())
        info->field_68 = bv;
    tagBV *bvParamPas = BvAllocPbv(9);
    bvParamPas->field_4 = 9;
    unsigned lo = defLo;
    unsigned hi = defHi;
    tls_ecd4 = nParams;
    if ((int)nParams > 0) {
        tls_ecd0 = (void **)getmem(0, nParams * 4);
        for (unsigned i = 0; (int)i < (int)tls_ecd4; i++) {
            tagBV *s = BvAllocPbv(0);
            s->field_4 = 0;
            tls_ecd0[i] = s;
        }
    }
    (void)nPtrParams;
    (void)lo;
    (void)hi;
    (void)bvParamPas;
}
