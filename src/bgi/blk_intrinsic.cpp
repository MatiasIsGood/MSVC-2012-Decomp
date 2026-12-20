// BLK intrinsic safety test.
#include "fleet/bgi_s029.h"

// @ 0x101c4f60 exact
int __fastcall BLKIntrinsicIsSafe(tagFUNC *fn, Tuple *t)
{
    Tuple *a = (Tuple *)*(unsigned *)((char *)t + 0x30);
    Tuple *x = (Tuple *)*(unsigned *)((char *)a + 0x24);
    x = (Tuple *)*(unsigned *)((char *)x + 0x18);
    Tuple *d = (Tuple *)*(unsigned *)((char *)x + 0x30);
    Tuple *b = (Tuple *)*(unsigned *)((char *)a + 4);
    b = (Tuple *)*(unsigned *)((char *)b + 4);
    b = (Tuple *)*(unsigned *)((char *)b + 0x24);
    b = (Tuple *)*(unsigned *)((char *)b + 0x18);
    Tuple *s = (Tuple *)*(unsigned *)((char *)b + 0x30);
    return *(unsigned char *)((char *)s + 0xc) == 7 &&
           *(unsigned char *)((char *)d + 0xc) == 3 &&
           // A function of its own, expanded here: written in line, the comparison compiles to setle.
           [&]() -> int {
               int size = *(short *)((char *)t + 0x40) * *(int *)((char *)s + 0x28);
               Tuple *da = (Tuple *)*(unsigned *)((char *)d + 0x24);
               tagSYM *sym = (tagSYM *)*(unsigned *)((char *)da + 0xc);
               return size - sym->low_bound + *(int *)((char *)da + 0x28) <= *(int *)((char *)sym + 0x24);
           }();
}
