#include "fleet/optdbg_s039.h"

// @ 0x101db010 exact
// A node is only claimed when it is free (field_8 == 0) and its size matches; busy nodes are skipped

char *__fastcall getmem(unsigned int n, unsigned int m);

namespace CPPCollectionClasses {

template<int N>
void *PooledMemoryAllocator<N>::AllocBytes(unsigned int n)
{
    unsigned int size = (n + 7) & ~7u;
    PooledMemoryAllocatorFreelist *head = GetFreeListInstance((tagMEMPOOL)n)->field_4;
    unsigned int index = 0;
    PooledMemoryAllocatorFreelist *p = head;
    bool found = false;
    while (p && index < 0x100) {
        if (p->field_8 == 0 && p->field_c == size) {
            p->field_8 = 1;
            found = true;
            break;
        }
        p = p->field_4;
        ++index;
    }
    if (!found) {
        p = (PooledMemoryAllocatorFreelist *)getmem(8, size + 0x10);
        *(int *)p = 0;
        p->field_c = size;
        p->field_4 = head;
        p->field_8 = 1;
        if (head)
            head->field_0 = p;
    }
    return (char *)p + 0x10;
}

} // namespace CPPCollectionClasses

void force() { CPPCollectionClasses::PooledMemoryAllocator<8>::AllocBytes(8); }
