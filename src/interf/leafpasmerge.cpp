// Whether an instruction needs its leaf PAS index merged.
#include "internal.h"

struct tagINTR_INFO {
    unsigned flags;                         // 0x200000: leaf-PAS merge, 2: the other table
    char pad[0x14];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const tagINTR_INFO g_102e767c[];

struct CContext {
    char field_0[0xecd8];
    int leafPasMerge;                       // the flag at TLS 0xece0
};
extern __declspec(thread) CContext tls_8;

static __forceinline int needLeafPasMergeFlag()
{
    CContext *context = &tls_8;
    __assume(context != 0);                 // keeps the original's `add eax, 8` (docs/codegen.md, Thread-local state)
    return context->leafPasMerge;
}

// @ 0x100deac0 open 82% regalloc: the original keeps the tuple kind in bl across the TLS access (push ebx; mov bl,[ecx+0xc]) and forms the TLS base with `add eax,8`; this build keeps the kind in al and reaches the same TLS word directly. The intrinsic-attribute merge matches exactly.
int __fastcall ItfInstrNeedLeafPasIndexMerging(Tuple *t)
{
    unsigned char kind = t->kind;
    int result = 0;
    if ((kind == 0xe && needLeafPasMergeFlag()) || kind == 0x12) {
        unsigned index = t->intrinNum;
        unsigned merge = (Intrin_attrs[index].flags & 0x200000) | (g_102e767c[index].flags & 2);
        if (merge)
            result = 1;
    }
    return result;
}
