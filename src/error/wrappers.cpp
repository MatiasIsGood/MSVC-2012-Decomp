// build: ltcg /Oi /Zc:wchar_t-
#include <stdarg.h>

void __cdecl do_format(unsigned short *, int, const unsigned short *, int, va_list);
extern const int UTC_KNOWN_WARNINGS[631];

// @ 0x10193ff0 open other: without the body of do_format the compiler pushes buffer and capacity instead of using ecx and edx
void __cdecl format(unsigned short *buffer, int capacity, const unsigned short *pattern, ...)
{
    va_list args;
    va_start(args, pattern);
    do_format(buffer, capacity, pattern, 0, args);
    va_end(args);
}

// @ 0x1012f7c0 forced 0,1,3,4,5,6,2,7,8
int __cdecl is_known_warning(int code)
{
    int low = 0;
    int high = sizeof(UTC_KNOWN_WARNINGS) / sizeof(int) - 1;
    while (high >= low) {
        int mid = (low + high) / 2;
        if (code < UTC_KNOWN_WARNINGS[mid])
            high = mid - 1;
        else if (code > UTC_KNOWN_WARNINGS[mid])
            low = mid + 1;
        else
            return 1;
    }
    return 0;
}
