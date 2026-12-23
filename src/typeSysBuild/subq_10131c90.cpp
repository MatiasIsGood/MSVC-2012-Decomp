// @ 0x10131c90 open 60%
// typeSysBuild.obj: TypeSystem::TransitiveClosure::AddToWorkList - sets bit `index`
// in the closure's bit set (a sorted list of 64-bit words) and queues the index when
// the bit was new.
#include "pool.h"
#include <vector>

struct _MaskNode {
    unsigned base;          // 0: index & ~0x3f
    unsigned word0;         // 4
    unsigned word1;         // 8
    _MaskNode *next;        // 0xc
};

extern unsigned BIT_masks[];       // the low halves of the 64-bit bit masks, 8-byte stride
extern unsigned g_100013b4[];       // the high halves
void *__fastcall SbvAlloc();

namespace TypeSystem {
class TransitiveClosure {
public:
    char field_0[8];
    _MaskNode *field_8;      // word list for indexes >= 0x1000
    _MaskNode *field_c;      // word list for smaller indexes
    std::vector<unsigned int, UTCPoolAllocator<38, unsigned int> > field_10;
private:
    void AddToWorkList(unsigned index);
};
}

void TypeSystem::TransitiveClosure::AddToWorkList(unsigned index)
{
    if (index == 0)
        return;

    // The two word lists share one body in the source; c2 inlined it twice.
#define ADD_WORD(head) \
    {   _MaskNode *n = *(head); \
        unsigned base = index & 0xffffffc0; \
        while (n != 0 && n->base < base) \
            n = n->next; \
        if (n == 0 || n->base != base) { \
            _MaskNode *nn = (_MaskNode *)SbvAlloc(); \
            nn->base = base; \
            nn->next = *(head); \
            *(head) = nn; \
            n = nn; \
        } \
        unsigned bit = index & 0x3f; \
        unsigned mask0 = BIT_masks[bit * 2]; \
        unsigned mask1 = g_100013b4[bit * 2]; \
        unsigned old0 = n->word0; \
        unsigned old1 = n->word1; \
        n->word0 = old0 | mask0; \
        n->word1 = old1 | mask1; \
        if (((old0 & mask0) | (old1 & mask1)) == 0) \
            field_10.push_back(index); }

    if (index < 0x1000)
        ADD_WORD(&field_c)
    else
        ADD_WORD(&field_8)
#undef ADD_WORD
}
