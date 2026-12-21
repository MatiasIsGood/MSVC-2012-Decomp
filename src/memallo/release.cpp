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

// @ 0x100fb350 forced 0,2,1; counts entry=1000 bi@5.0=0:0:0 fill; speed off; spill t130
void realfreefreedpools()
{
    for (;;) {
        void *pool = InterlockedPopEntrySList(&MEMALLO::FreedPools);
        if (!pool)
            break;
        free(pool);
    }
}

// @ 0x101200c0 forced frame align on
void *p2malloc(unsigned size)
{
    void *p = malloc(size);
    if (!p)
        fatal(2);
    return p;
}
