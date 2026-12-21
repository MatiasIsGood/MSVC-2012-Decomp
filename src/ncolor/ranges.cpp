// build: ltcg
// Building new lifetime ranges from an availability window.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct RgnLink {
    RgnLink *next;                                  // 0x0
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLTUPNUMLIST;
struct tagNCOLLIFETIME {
    char pad[0x1c];
    tagNCOLTUPNUMLIST *appears;                     // 0x1c: the positions at which the value appears
};

struct tagNCOLRANGE {
    unsigned start;                                 // 0x0
    unsigned end;                                   // 0x4
    char pad[0xc];
    int field_14;                                   // 0x14
};

extern __declspec(thread) tagNCOLRANGE *tls_f668;
unsigned NColFillInRangesAppears(tagNCOLTUPNUMLIST *, tagNCOLRANGE *, int);

// @ 0x100c7120 open 85% frame: the original reserves a padding slot. With frame align pad the save of last in ebx and the split of the clamp tests still differ
void NColNewTupleRangesFromWindow(unsigned first, unsigned last,
        tagNCOLLIFETIME *life, tagNCOLREGION *rgn, int *count)
{
    tagNCOLRANGE *out = tls_f668;
    int n = 0;
    for (RgnLink *r = (RgnLink *)rgn->field_10; r; r = r->next) {
        if (r->start > last)
            break;
        if (r->end < first)
            continue;
        if (r->start > first)
            out->start = r->start;
        else
            out->start = first;
        if (r->end < last)
            out->end = r->end;
        else
            out->end = last;
        out->field_14 = 0;
        out++;
        n++;
    }
    *count = n;
    NColFillInRangesAppears(life->appears, tls_f668, n);
}
