// Computing the high dead bits of a tuple's destination.
#include "tuple.h"

struct DeadNode {
    DeadNode *next;
    Tuple *field_4;
    Tuple *field_8;
};
extern __declspec(thread) DeadNode **tls_ed10;
extern __declspec(thread) unsigned char *tls_ed14;

unsigned __fastcall LmdComputeSrcHighDead(Tuple *, Tuple *);

// @ 0x101994b0 forced 0,1,2,3,4,6,7,9,5~,8; reg t205 ecx; reg _cache$1 eax; swap 24
unsigned __fastcall LgoGetDstHighDead(Tuple *t)
{
    unsigned idx = (unsigned)t->field_14 >> 2;
    if (tls_ed14[idx] == 0xff) {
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
    unsigned char *cache = tls_ed14;
    __assume(cache != 0); // Keeps this read apart from the one in the test.
    return cache[idx];
}
