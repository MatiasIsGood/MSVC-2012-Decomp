// Allocate a temporary region at an aligned address inside the temp area.
__declspec(noreturn) void __cdecl fatal(int code, ...);

long __fastcall align_base(long base, long aligned, long alignment);

struct AllotTls {
    char gap_dd14[0xdd14];
    long temp_base;                                 // +0xdd14
    char gap_11698[0x11698 - 0xdd14 - 4];
    long default_align;                             // +0x11698
};
extern __declspec(thread) AllotTls tls_0;

// @ 0x10047e30 forced 0,2,3,5,1,4; reg result ecx; reg end eax; shrinkwrap off
long __fastcall allotemp(long size, long align)
{
    long a = align;
    long aligned = size;
    if (!a)
        a = tls_0.default_align;
    else
        aligned = (size - 1 + a) & ~(a - 1);
    long result = align_base(tls_0.temp_base, aligned, a);
    long end = result + aligned;
    tls_0.temp_base = end;
    if (end > 0x7a120000)
        fatal(0x7e, L"2G");
    return result;
}
