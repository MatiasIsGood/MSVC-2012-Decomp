// Pool allocator and growable buffer from dbg.obj.
#include "buffer.h"
#include <cstring>

namespace CPPCollectionClasses {

// Take a block of at least `size` bytes, rounded to eight, from the per-thread freelist.
// @ 0x101be800 exact
void *PooledMemoryAllocator<4>::AllocBytes(unsigned size)
{
    unsigned rounded = (size + 7) & ~7u;
    // The pool argument is unused (the instance is per-pool-size); the original leaves size in ecx for the call.
    PooledMemoryAllocatorFreelist *freelist = GetFreeListInstance((tagMEMPOOL)size);
    PooledMemoryAllocatorFreelist *head = freelist->next;
    unsigned count = 0;
    PooledMemoryAllocatorFreelist *p = head;
    bool found = false;
    for (; p && count < 0x100; p = p->next, ++count) {
        if (p->used == 0 && p->size == rounded) {
            found = true;
            break;
        }
    }
    if (found) {
        p->used = 1;
        return (char *)p + 0x10;
    }
    unsigned char *block = (unsigned char *)getmem(4, rounded + 0x10);
    *(unsigned *)block = 0;
    *(unsigned *)(block + 0xc) = rounded;
    *(PooledMemoryAllocatorFreelist **)(block + 4) = head;
    block[8] = 1;
    if (head)
        *(PooledMemoryAllocatorFreelist **)head = (PooledMemoryAllocatorFreelist *)block;
    return block + 0x10;
}

// @ 0x101be7a0 exact
void DbgGrowableBuffer::AllocBuffer(unsigned size, bool zero, bool copy)
{
    void *p = PoolAlloc4::AllocBytes(size);
    this->size = size;
    if (zero)
        memset(p, 0, size);
    else if (copy)
        memcpy(p, data, length);
    if (ownsBuffer && data) {
        ((char *)data)[-8] = 0;
    }
    data = p;
    ownsBuffer = 1;
}

// @ 0x101beb30 forced frame align pad
void DbgGrowableBuffer::SetSize(unsigned size, bool zero, bool copy)
{
    if (this->size < size) {
        AllocBuffer(size, zero, false);
    }
    length = size;
}

// @ 0x101be980 exact
void DbgGrowableBuffer::Grow(unsigned amount)
{
    unsigned sz = (unsigned)size;
    unsigned half = sz >> 1;
    if (amount <= half)
        amount = half;
    AllocBuffer(sz + amount, false, true);
}

}
