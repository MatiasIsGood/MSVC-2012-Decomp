// build: /Oi
// Metadata public-member name check (mdmiscw.obj).
#include "fleet/mdmiscw_s046.h"
#include <string.h>

extern char g_1003b368[14];
extern char g_1003b378[7];
extern char g_1003b380[8];
extern char g_1003b388[9];
extern char g_1003a94c[6];
extern char g_1003b394[15];

// @ 0x101f79b0 exact
int WvmIsKnownPublicMember(tagCILMETASCOPE *scope, unsigned a, unsigned b)
{
    char *out;
    char *name = IMetaGetName(scope, b, &out);
    if (memcmp(out, g_1003b368, 14) == 0) {
        int r1 = memcmp(name, g_1003b378, 7);
        if (r1 == 0)
            return 1;
        int r2 = memcmp(name, g_1003b380, 8);
        if (r2 == 0)
            return 1;
        int r3 = memcmp(name, g_1003b388, 9);
        if (r3 == 0)
            return 1;
        int r4 = memcmp(name, g_1003a94c, 6);
        if (r4 == 0)
            return 1;
    }
    int r5 = memcmp(out, g_1003b394, 15);
    return r5 == 0;
}
