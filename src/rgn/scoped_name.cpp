// build: /Oi
#include <stdio.h>
#include <string.h>
char *getmem(unsigned, unsigned);
void __cdecl warning(unsigned, int, ...);

// @ 0x10193d00 forced 0,1,2,3,4,5,7,8,9,11,6/10; frame align pad
char *RgnMakeScopedName(const char *name, const char *scope, int index)
{
    unsigned size = strlen(name) + 25 + strlen(scope);
    char *result = getmem(8, size);
    if (*name == '?')
        sprintf_s(result, size, "?%s$%d@?0?%s@4HA", scope, index, name);
    else
        sprintf_s(result, size, "%s$%s$%d", name, scope, index);
    if (strlen(result) >= 0x101e) {
        warning(1, 0x314, result, 0x101d);
        result[0x101d] = 0;
    }
    return result;
}
