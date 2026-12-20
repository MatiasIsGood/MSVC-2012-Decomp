#include "analysis_types.h"
struct _WPAANALYSIS { tagBV *uninitArgs; };
_WPAANALYSIS *SSGetWpaAnalysis(tagSYMBOL *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x10104ee0 forced 0,1,2,3,4,5~,10,13,14,6/7,8,9,11,12; shrinkwrap off; reg t206 eax
int WarnIsUninitArgument(Tuple *t, Tuple **out)
{
    if (t->opcode != 0x50d)
        return 0;
    Tuple *call = Tuple::FindUseSym(t, t->dst->sym, 0);
    if (!call || call->kind != 0xe)
        return 0;
    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
    if (!callee || callee->kind != 4)
        return 0;
    _WPAANALYSIS *analysis = SSGetWpaAnalysis(callee);
    if (!analysis)
        return 0;
    unsigned long index = 1;
    for (Tuple *arg = call->src->next; arg; arg = arg->next, ++index) {
        if (arg->sym->definition == t) {
            if (!SbvTestBit(analysis->uninitArgs, index))
                return 0;
            *out = call;
            return 1;
        }
    }
    return 0;
}
