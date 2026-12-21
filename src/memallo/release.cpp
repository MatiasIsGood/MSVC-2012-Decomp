#include <stdlib.h>
union _SLIST_HEADER;
class NoValidation;
template<class T, class V> class AccessControlled;
class MEMALLO {
public:
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;
};
extern "C" __declspec(dllimport) void *__stdcall InterlockedPopEntrySList(void *);
__declspec(noreturn) void __cdecl fatal(int, ...);

// @ 0x100fb350 open regalloc: the loop hoists the address of FreedPools into edi rather than pushing it directly
void realfreefreedpools()
{
    while (void *pool = InterlockedPopEntrySList(&MEMALLO::FreedPools))
        free(pool);
}

// @ 0x101200c0 forced frame align on
void *p2malloc(unsigned size)
{
    void *p = malloc(size);
    if (!p)
        fatal(2);
    return p;
}
