// build: ltcg /GS
// Printing a formatted message to the standard error (error.obj).
#include <stdarg.h>

extern "C" {
extern int ___security_cookie;
void __cdecl __security_check_cookie(void *);
void *__cdecl memset(void *, int, unsigned int);
}

// The real one writes the pattern and the arguments into the buffer. Defining it here under whole-program
// optimisation gives the call the convention the original build used (buffer and capacity in ecx and edx, the
// rest on the stack, cdecl, for the caller to release), while keeping the public name.
static volatile int g_formatSink;
__declspec(noinline) void __cdecl do_format(unsigned short *buf, int capacity, const unsigned short *pattern, int flag, char *args)
{
    g_formatSink = flag + *(int *)args;
    memset(buf, 0, capacity);              // the real one uses the caller-saved registers: it keeps none
    buf[0] = *pattern;
}

// A second caller with other constants, so that the link keeps capacity and flag as arguments of do_format.
void __cdecl print_elsewhere(const unsigned short *pattern, ...)
{
    unsigned short buf[64];
    va_list args;
    va_start(args, pattern);
    do_format(buf, 64, pattern, 1, (char *)args);
}

void __fastcall OutputToStdErr(const unsigned short *message);

// @ 0x101edab0 forced frame align pad
void __cdecl print(const unsigned short *fmt, ...)
{
    unsigned short buf[256];
    va_list args;
    va_start(args, fmt);
    do_format(buf, 256, fmt, 0, (char *)args);
    OutputToStdErr(buf);
}

// @ 0x10193ff0 exact
void __cdecl format(unsigned short *buffer, int capacity, const unsigned short *pattern, ...)
{
    va_list args;
    va_start(args, pattern);
    do_format(buffer, capacity, pattern, 0, args);
    va_end(args);
}
