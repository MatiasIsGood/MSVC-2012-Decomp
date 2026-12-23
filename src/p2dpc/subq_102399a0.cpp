// build: ltcg
// std::basic_string<unsigned short, char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short>
// >::_Grow from p2dpc.obj. The original is a whole-program clone: the _Trim branch is folded
// away (it still pops both args) and the _Xlen call is kept in line, reusing ecx.
#include <string>
#include "pool.h"

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> > UString;
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > CharString;

namespace std {
// The link folded the two _Xlen bodies; the call goes to basic_string<char>'s.
// Never run here: the body must not be known to not return, and must leave ecx alone.
template<> __declspec(noinline) void CharString::_Xlen() const
{
}
}

struct CharStringAccess : CharString {
    void Xlen() const { _Xlen(); }
};

namespace std {
template<>
bool UString::_Grow(size_type _Newsize, bool)
{
    if (max_size() < _Newsize)
        ((const CharStringAccess *)this)->Xlen();
    if (this->_Myres < _Newsize)
        _Copy(_Newsize, this->_Mysize);
    else if (_Newsize == 0)
        _Eos(0);
    return (0 < _Newsize);
}
}

// @ 0x102399a0 forced 0,1,2,3,4,5,6,7,8; frame align pad
template class std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >;
