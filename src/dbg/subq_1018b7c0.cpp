// build: ltcg
// @ 0x1018b7c0 forced frame align pad
// std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > copy ctor from dbg.obj.
// The _Ucopy call goes to the _Vector_iterator / pool-8 instantiations of _Uninit_copy
// (identical bodies, one COMDAT kept by the original link), so the iterators come from a
// mutable reference to _Right and the allocator from the pool-8 vector.
#include "pool.h"
#include <vector>

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > ULongVec;
typedef std::vector<unsigned long, UTCPoolAllocator<8, unsigned long> > ULongVec8;

struct ULongVec8Access : ULongVec8 {
    pointer Ucopy(iterator _First, iterator _Last, pointer _Ptr)
    {
        return _Ucopy(_First, _Last, _Ptr);
    }
};

template <>
__declspec(noinline) ULongVec::vector(const ULongVec &_Right)
{
    ULongVec &_RightMut = const_cast<ULongVec &>(_Right);
    if (_Buy(_RightMut.size()))
        _Mylast = reinterpret_cast<ULongVec8Access *>(this)->Ucopy(
            _RightMut.begin(), _RightMut.end(), _Myfirst);
}

void CopyVector(ULongVec *dst, const ULongVec *src)
{
    new ((void *)dst) ULongVec(*src);
}
