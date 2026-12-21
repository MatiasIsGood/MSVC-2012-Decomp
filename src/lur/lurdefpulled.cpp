// LurDefPulled (lur.obj): is the definition of this tuple already pulled out of the loop?
// Walks the per-thread table of pulled invariant definitions and returns 1 when the
// tuple's dst defines the same value as one of them.
// The table and its count live in the thread's TLS block (reached via fs:[0x2c] and the
// __tls_index slot) at fixed offsets 0xed70 / 0xef74.
#include "tuple.h"

extern int tls_index;            // __tls_index: slot index into the thread-local array
extern "C" unsigned long __readfsdword(unsigned long offset);

struct LurInvariantEntry {
    Tuple *instr;                // 0x0
    int dup;                     // 0x4
};

// @ 0x101d20a0 open 93% regalloc: prologue assigns teb/tls_index/count/def/i to different registers
// than the original and uses add instead of lea for the table base; count<=0 returns inline rather
// than jumping to the shared return block. Loop body and epilogue match the original.
int __fastcall LurDefPulled(Tuple *t)
{
    Tuple *d = t->dst;                          // mov esi, [ecx + 0x34] (ecx == t)
    void *tls = ((void **)__readfsdword(0x2c))[tls_index];  // eax=fs:[0x2c]; ecx=[tls_index]; eax=[eax+ecx*4]
    int count = *(int *)((char *)tls + 0xef74); // mov edi, [eax + 0xef74]
    if (count <= 0)
        return 0;
    unsigned def = (unsigned)d->field_14 >> 2;  // mov esi, [esi + 0x14] >> 2
    LurInvariantEntry *entry = (LurInvariantEntry *)((char *)tls + 0xed70);  // lea ecx, [eax + 0xed70]
    for (int i = 0; i < count; i++, entry++) {
        Tuple *s = entry->instr;                // mov eax, [ecx]
        if (((unsigned)s->dst->field_14 >> 2) == def)
            return 1;
    }
    return 0;
}
