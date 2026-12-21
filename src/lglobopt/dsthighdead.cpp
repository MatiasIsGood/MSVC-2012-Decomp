// Computing the high dead bits of a tuple's destination.
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DeadNode {
    DeadNode *next;
    Tuple *field_4;
    Tuple *field_8;
};
extern __declspec(thread) DeadNode **tls_ed10;
extern __declspec(thread) unsigned char *tls_ed14;

unsigned __fastcall LmdComputeSrcHighDead(Tuple *, Tuple *);

// @ 0x101994b0 open 84% regalloc: reg t201 ecx; reg cache eax; layout 0,1,2,3,4,6,7,9,5~,8 leaves only the cmp address reversed. swap 21 fixes it but also reverses the cached movzx.
unsigned __fastcall LgoGetDstHighDead(Tuple *t)
{
    unsigned idx = (unsigned)t->field_14 >> 2;
    unsigned char *cache = tls_ed14;
    if (cache[idx] == 0xff) {
        unsigned result = 0x40;
        DeadNode *p = tls_ed10[idx];
        while (p) {
            unsigned d = LmdComputeSrcHighDead(p->field_8, p->field_4);
            if (result >= d)
                result = d;
            if (!result)
                break;
            p = p->next;
        }
        tls_ed14[idx] = (unsigned char)result;
        return result;
    }
    _ReadWriteBarrier(); // The cached path reads the byte after the sentinel check.
    return cache[idx];
}
