// Merging traces.
#include "fleet/ncolor_internal_s003.h"

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;

// @ 0x102223e0 forced frame align pad
void NColMergeTraces(int a, int b)
{
    int sa = a, sb = b;
    tagNCOLBLOCKDATA *blocks = tls_f648;
    tagNCOLBLOCKDATA *ba = blocks + a;
    tagNCOLBLOCKDATA *bb = blocks + b;
    tagNCOLTRACE *t = ba->trace;
    if (!t) {
        t = bb->trace;
        if (!t)
            t = NColNewTrace();
    }
    if (ba->trace != t)
        NColSetBlockTrace(t, sa);
    if (bb->trace != t)
        NColSetBlockTrace(t, sb);
}
