// build: /Zc:wchar_t-
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned long, const wchar_t *, int, char *, int, const char *, int *);
extern __declspec(thread) char tls_1858[0x1020];

// @ 0x100c6390 open 72% regalloc: TLS base and tail share EBX instead of reusing the stack slot at ebp-4.
char *IMetaMakePrettyName(const unsigned short *type, const unsigned short *method)
{
    char *name = tls_1858;
    int capacity = sizeof(tls_1858);
    int used = WideCharToMultiByte(65001, 0, type, -1, name, capacity, 0, 0);
    if (!used) {
        strcpy_s(name, capacity, "UnknownType");
        used = sizeof("UnknownType");
    }
    tls_1858[used - 1] = '.';
    char *tail = tls_1858 + used;
    capacity -= used;
    if (!WideCharToMultiByte(65001, 0, method, -1, tail, capacity, 0, 0))
        strcpy_s(tail, capacity, "UnknownMethod");
    return name;
}
