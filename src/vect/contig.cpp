// Contiguity check for vectorised memory accesses.
#include "vect.h"

bool __fastcall VECT_VectorizeMemoryAccess(Tuple *a, Tuple *b, bool *contiguous);

struct ContigInfo {
    char field_0[0x30];
    unsigned char field_30;
};

// @ 0x101750c0 forced 0,2,3,4,6,5,1
bool __fastcall VECT_ContiguousMemoryAccess(Tuple *a, Tuple *b)
{
    bool contiguous;
    if (!VECT_VectorizeMemoryAccess(a, b, &contiguous))
        return false;
    return contiguous && ((ContigInfo *)a->field_14)->field_30 == 0;
}
