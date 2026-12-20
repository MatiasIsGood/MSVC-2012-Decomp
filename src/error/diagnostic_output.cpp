// build: /GS /Oi /Zc:wchar_t-
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetEnvironmentVariableW(
    const unsigned short *, unsigned short *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall WriteFile(
    void *, const void *, unsigned long, unsigned long *, void *);
int OutputToFile(FILE *, const unsigned short *);

// @ 0x101943a0 forced 0,1,3/2
int IsRunningUnderIDE(void **handle)
{
    unsigned short value[64];
    if (!GetEnvironmentVariableW(L"VS_UNICODE_OUTPUT", 0, 0))
        return 0;
    GetEnvironmentVariableW(L"VS_UNICODE_OUTPUT", value, 64);
    *handle = (void *)_wtoi(value);
    return 1;
}

// @ 0x101942a0 forced 0,4,5,1/2,3; frame align pad
void OutputToStdErr(const unsigned short *message)
{
    void *handle;
    if (IsRunningUnderIDE(&handle)) {
        unsigned long written;
        WriteFile(handle, message, wcslen(message) * sizeof(*message), &written, 0);
    } else {
        OutputToFile(stderr, message);
    }
}

__declspec(noreturn) void assert(const unsigned short *, int);
extern const char g_10003a18[];

// @ 0x100f72d0 forced 0,5,6,8,9,10/1,4,2,7,3; prio capacity first; reg capacity ebx; reg magnitude ecx; reg end esi
int our_ltoa(long number, char *out, int capacity, int)
{
    int count = 0;
    char digits[32];
    digits[0] = 0;
    char *end = digits + 1;
    unsigned long magnitude = number;
    if (number < 0) {
        if (capacity <= 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x335);
        *out++ = '-';
        --capacity;
        magnitude = -magnitude;
        count = 1;
    }
    do {
        *end++ = g_10003a18[magnitude % 10];
        magnitude /= 10;
    } while (magnitude);
    if (capacity < end - digits)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x342);
    while ((*out = *--end) != 0) {
        ++out;
        ++count;
    }
    return count;
}
