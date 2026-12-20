// build: /EHs-c-
char *__fastcall getmem(unsigned pool, unsigned size);

struct CFInfoBase { char pad[0x30]; };

namespace DPCCodeEmitter {
    struct CFInfo : CFInfoBase {
        CFInfo();
        static void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
    };
}

template <int N, class T>
T *__fastcall AllocateArray(unsigned n)
{
    return new T[n];
}

// @ 0x10226980 open 90% regalloc: the build loads the count into ebx and uses edx as the element size; the original uses edi and ebx
template DPCCodeEmitter::CFInfo *__fastcall AllocateArray<8, DPCCodeEmitter::CFInfo>(unsigned);
