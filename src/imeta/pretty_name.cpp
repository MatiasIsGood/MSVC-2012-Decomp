// build: ltcg /Zc:wchar_t-
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned long, const wchar_t *, int, char *, int, const char *, int *);

// The start of the thread's block. The link of one file puts the first variable at offset 0, so the members have the
// offsets they have in the original.
struct ThreadState {
    char field_0[0x1858];
    char prettyName[0x1020];    // 0x1858
};
__declspec(thread) ThreadState tls_0;

// @ 0x100c6390 forced 0,2,4/1,3
char *IMetaMakePrettyName(const unsigned short *type, const unsigned short *method)
{
    int capacity = sizeof(tls_0.prettyName);
    int used = WideCharToMultiByte(65001, 0, type, -1, tls_0.prettyName, capacity, 0, 0);
    if (!used) {
        strcpy_s(tls_0.prettyName, capacity, "UnknownType");
        used = sizeof("UnknownType");
    }
    tls_0.prettyName[used - 1] = '.';
    capacity -= used;
    if (!WideCharToMultiByte(65001, 0, method, -1, &tls_0.prettyName[used], capacity, 0, 0))
        strcpy_s(&tls_0.prettyName[used], capacity, "UnknownMethod");
    return tls_0.prettyName;
}
