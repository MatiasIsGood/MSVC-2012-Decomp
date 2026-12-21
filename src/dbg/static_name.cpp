// build: /Zc:wchar_t-
#include <string.h>
struct tagSYMBOL;
char *und_name_aux(tagSYMBOL *, int, int);
char *sub_101a6910(char *);
__declspec(noreturn) void assert(const unsigned short *, int);

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    static char *GetLocalStaticSymName(tagSYMBOL *);
};

// @ 0x101b31e0 forced 0,2,4,7,3/5,6,1
char *DebugSSymbols::GetLocalStaticSymName(tagSYMBOL *sym)
{
    if (!sym)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbg.cpp", 0x68a);
    char *name = und_name_aux(sym, 0, 0);
    if (!strncmp(name, "`anonymous namespace'::", 23)) {
        name += 23;
    } else {
        char *scope = strrchr(name, '`');
        if (scope) {
            char *end = sub_101a6910(scope + 1);
            if (end - name + 2 < 0x101e)
                name = end + 3;
        }
    }
    return name;
}
}
