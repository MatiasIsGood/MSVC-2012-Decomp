#include "fleet/ncolor_internal_s003.h"

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;

// @ 0x10222230 forced frame align pad
void NColInheritTrace(int from, int to)
{
    tagNCOLTRACE *f = tls_f648[from].trace;
    if (!f) {
        f = NColNewTrace();
        NColSetBlockTrace(f, from);
    }
    tagNCOLTRACE *t = tls_f648[to].trace;
    if (!t) {
        t = NColNewTrace();
        NColSetBlockTrace(t, to);
    }
    SbvOr(f->blocks, t->blocks);
}
