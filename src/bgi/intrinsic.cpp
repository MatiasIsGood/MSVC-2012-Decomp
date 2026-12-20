// Safety tests for memory intrinsics and BLK intrinsics.
#include "fleet/bgi_s029.h"

static int __fastcall SizeFits(Tuple *d, Tuple *s)
{
    Tuple *da = (Tuple *)*(unsigned *)((char *)d + 0x24);
    tagSYM *sym = (tagSYM *)*(unsigned *)((char *)da + 0xc);
    int size = *(int *)((char *)da + 0x28) - sym->low_bound;
    return size + *(int *)((char *)s + 0x28) <= *(int *)((char *)sym + 0x24);
}

// @ 0x101c88f0 exact
int __fastcall MEMIntrinsicIsSafe(tagFUNC *fn, Tuple *t)
{
    Tuple *base = t->src;
    Tuple *dst = base;
    dst = (Tuple *)*(unsigned *)((char *)dst + 0x24);
    dst = (Tuple *)*(unsigned *)((char *)dst + 0x18);
    Tuple *d = (Tuple *)*(unsigned *)((char *)dst + 0x30);
    Tuple *src = *(Tuple **)((char *)base + 4);
    src = (Tuple *)*(unsigned *)((char *)src + 4);
    src = (Tuple *)*(unsigned *)((char *)src + 0x24);
    src = (Tuple *)*(unsigned *)((char *)src + 0x18);
    Tuple *s = (Tuple *)*(unsigned *)((char *)src + 0x30);
    return *(unsigned char *)((char *)s + 0xc) == 7 &&
           *(unsigned char *)((char *)d + 0xc) == 3 &&
           SizeFits(d, s);
}
