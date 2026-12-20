#include "tuple.h"
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long index;
};
struct RTCFRAMEDESC {
    tagSYMBOL *symbol;
    Tuple *name;
    int field_8;
    RTCFRAMEDESC *next;
};
struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { framePool = 0 };
extern __declspec(thread) tagBV *tls_e0ac;
extern __declspec(thread) RTCFRAMEDESC *tls_e0c4;
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
tagSYMBOL *RtcEmitVarNameToInitIl(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// @ 0x10047f60 open 74% schedule: layout 0,8,9,10,1,7,2,3,4,5,6 with index in ebx, desc#2 in esi, shrinkwrap off and cse L4 off leaves only the TLS loads reversed
RTCFRAMEDESC *RtcFindOrCreateSymDesc(tagSYMBOL *sym)
{
    if (tls_e0ac) {
        unsigned long index = sym->index;
        if (SbvTestBit(tls_e0ac, index)) {
            RTCFRAMEDESC *desc = tls_e0c4;
            while (desc && desc->symbol->index != index)
                desc = desc->next;
            return desc;
        }
    }
    if (!tls_e0ac) {
        tagBV *bits = BvAllocPbv(framePool);
        bits->pool = framePool;
        tls_e0ac = bits;
    }
    SbvSetBit(tls_e0ac, sym->index);
    RTCFRAMEDESC *desc = (RTCFRAMEDESC *)getmem(framePool, sizeof(RTCFRAMEDESC));
    desc->symbol = sym;
    desc->next = tls_e0c4;
    desc->name = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(RtcEmitVarNameToInitIl(sym)));
    tls_e0c4 = desc;
    return desc;
}
