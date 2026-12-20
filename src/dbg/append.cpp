#include "buffer.h"
#include <string.h>

namespace CPPCollectionClasses {

template<class Alloc>
void GrowableBuffer<Alloc>::Append(const void *src, unsigned len, void **out)
{
    while (length + len > size)
        Grow(len);
    char *start = (char *)data + length;
    memcpy(start, src, len);
    length += len;
    if (out)
        *out = start;
}

// @ 0x100fe4b0 forced 0,2,3,5,1,4
template void GrowableBuffer<PoolAlloc4>::Append(const void *, unsigned, void **);
// @ 0x10119fb0 forced 0,2,3,5,1,4; frame align on
template void GrowableBuffer<PoolAlloc0>::Append(const void *, unsigned, void **);

}
