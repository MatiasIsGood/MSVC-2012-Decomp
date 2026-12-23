// Chooses the EH model of a function from its region tree.
#include "regions.h"

struct ThreadState {
    int field_0[2];
    char field_8[0xdccc - 8];
    tagFUNC *func;                                  // 0xdccc
    char field_dcd0[0x123f4 - 0xdcd0];
    int managed;                                    // 0x123f4
};
__declspec(thread) ThreadState tls_0;

// @ 0x101147c0 open 77%
void __fastcall RgnMdDetermineEHType(tagFUNC *func, unsigned char bArg, int *pType, int *pState)
{
    int changed = 0;
    if (bArg || (func->flags & 0x80000))
        return;
    tagFUNC *saved = tls_0.func;
    tls_0.func = func;
    unsigned type = 0;
    int state = 0;
    if (tls_0.func == func) {
        int managed = tls_0.managed;
        if (tls_0.func == func) {
            for (RegionList *l = func->regions; l; l = l->next) {
                int kind = l->region->kind;
                if (kind == 5 || kind == 6 || kind == 7 || kind == 8) {
                    if (!managed && l->region->funclet) {
                        changed = 1;
                        break;
                    }
                }
            }
        }
    }
    for (tagREGION *r = func->region; r && !state && !type; ) {
        switch (r->kind) {
        case 2: {
            int h = r->handlerKind;
            if (h == 0 || h == 1)
                type = 1;
            else {
                type = 0;
                state = h == 2;
            }
            break;
        }
        case 3:
            state = 0;
            type = func->flags;
            if (type & 0xa00000) {
                state = 1;
                type = (type >> 26) & 1;
            } else {
                r = r->parent;
            }
            break;
        default:
            r = r->parent;
        }
    }
    if (changed) {
        *pState = state;
        *pType = type;
    }
    tls_0.func = saved;
}
