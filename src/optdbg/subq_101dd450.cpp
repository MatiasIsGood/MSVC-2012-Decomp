// build: ltcg
// @ 0x101dd450 forced 0,1,2,3,4; frame align pad
// std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> >::_Reserve from optdbg.obj.
#include "pool.h"
#include <vector>

typedef std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > ByteVec;
typedef std::vector<char, std::allocator<char> > CharVec;

namespace std {
template<> __declspec(noreturn, noinline) void CharVec::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}
}

// The original link kept vector<char>'s _Xlen and _Grow_to bodies for both instantiations, so the
// calls below go through vector<char>; a derived class reaches its protected members.
struct CharVecAccess : CharVec {
    void Xlen() const { _Xlen(); }
    unsigned Grow(unsigned n) const { return _Grow_to(n); }
};

namespace std {
template<>
void ByteVec::_Reserve(size_type _Count)
{
    if (_Unused_capacity() < _Count)
    {
        if (max_size() - size() < _Count)
            ((const CharVecAccess *)this)->Xlen();
        _Reallocate(((const CharVecAccess *)this)->Grow(size() + _Count));
    }
}
}

// push_back calls _Reserve(1), which the whole-program compiler makes a count-1 clone
void PushByte(ByteVec *v, unsigned char c)
{
    v->push_back(c);
}
