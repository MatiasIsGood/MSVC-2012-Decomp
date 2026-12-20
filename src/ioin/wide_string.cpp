// build: /GS /Zc:wchar_t-
#include <malloc.h>
struct tagILMAP {
    char *cursor;
};
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned, unsigned long, const char *, int, unsigned short *, int);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x100ff630 forced 0,1,2,3,5/4; speed off
void zswread(tagILMAP *map, unsigned short *out, int capacity)
{
    int bytes = 3 * capacity;
    char *p = (char *)_alloca(bytes);
    char *text = p;
    char *limit = p + bytes;
    char ch;
    do {
        ch = *map->cursor++;
        *p = ch;
        if (p > limit)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\ioin.c", 0x13c);
        ++p;
    } while (ch);
    MultiByteToWideChar(65001, 0, text, -1, out, capacity);
}
