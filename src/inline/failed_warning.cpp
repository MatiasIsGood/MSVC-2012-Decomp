#include "tuple.h"
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
struct ThreadState {
    char field_0[0x10734];
    int mode;
};
extern __declspec(thread) ThreadState tls_8;
struct tagSYMBOL {
    char field_0[0x5c];
    unsigned flags;
};
struct InlineInfo {
    char field_0[0x4a];
    unsigned char flags;
};
void InlCreateWarning(unsigned, int, tagSYMBOL *);

// @ 0x10196350 open 78% regalloc: with padding and sym in EDI the flag test still uses EDX instead of EAX.
void WarnForFailedInline(tagSYMBOL *sym, Tuple *t)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->mode == 2 && t->field_28 && (((InlineInfo *)t->field_28)->flags & 2)) {
        t->field_28 = 0;
        return;
    }
    // The profile test produces a mask, not a second Boolean.
    int required = ((sym->flags & 0x2040) == 0x2040) & (PogoMasterFlag.value == 1 ? 0 : -1);
    int warning;
    if (required)
        warning = 0x2ca;
    else if (sym->flags & 0x80)
        warning = 0x2c6;
    else
        return;
    InlCreateWarning(required ? 4 : 6, warning, sym);
}
