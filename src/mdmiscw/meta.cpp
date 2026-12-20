// Metadata helpers in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"
#include <string.h>

extern char g_1003b368[14];
extern char g_1003b378[7];
extern char g_1003b380[8];
extern char g_1003b388[9];
extern char g_1003a94c[6];
extern char g_1003b394[15];

// The real third parameter is the scope pointer; the header's unsigned overload
// is a different function. Declare the pointer-taking overload we actually call.
int IMetaIsDirectAncestor(tagCILMETASCOPE *s, unsigned a, tagCILMETASCOPE *b, unsigned c);

// @ 0x101f7950 forced frame align pad
int WvmIsBaseClassInitialization(tagCILMETASCOPE *scope, unsigned a, unsigned b, tagCILMETASCOPE *c, unsigned d, unsigned e)
{
    unsigned mask = 0xffffff;
    if ((a & mask) && (d & mask)) {
        if (IMetaIsDirectAncestor(c, d, scope, a)) {
            if (IMetaIsConstructor(scope, b)) {
                if (IMetaIsConstructor(c, e))
                    return 1;
            }
        }
    }
    return 0;
}

// @ 0x101f79b0 open layout: the original jumps to a shared exit, the compiler duplicates the tail
int WvmIsKnownPublicMember(tagCILMETASCOPE *scope, unsigned a, unsigned b)
{
    char *out;
    char *name = IMetaGetName(scope, b, &out);
    if (memcmp(out, g_1003b368, 14) == 0) {
        if (memcmp(name, g_1003b378, 7) == 0)
            return 1;
    } else if (memcmp(name, g_1003b380, 8) == 0 ||
               memcmp(name, g_1003b388, 9) == 0 ||
               memcmp(name, g_1003a94c, 6) == 0)
        return 1;
    return memcmp(out, g_1003b394, 15) == 0;
}
