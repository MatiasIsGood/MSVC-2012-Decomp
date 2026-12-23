// build: ltcg /Zc:wchar_t-
// Library string members from debug.obj.
// @ 0x101c0320 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16; conv ?erase@?$basic_string@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@QAEAAV12@II@Z dead=1
#include <string>
#include "pool.h"

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > UString;
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > CharString;

namespace std {

// _Grow is a whole-program clone that never reads _Trim (its callers all pass false), so
// the caller pushes a dead register instead of materializing the constant.
template<> bool UString::_Grow(size_type _Newsize, bool)
{
    if (max_size() < _Newsize)
        _Xlen();
    if (this->_Myres < _Newsize)
        _Copy(_Newsize, this->_Mysize);
    else if (_Newsize == 0)
        _Eos(0);
    return (0 < _Newsize);
}

// The original's _Xran call was folded onto the char instantiation, which never returns,
// so c2 passed the `this` it already had in ecx instead of the string being checked.
template<> __declspec(noinline) void CharString::_Xran() const;

template<> UString &UString::assign(const UString &_Right, size_type _Roff, size_type _Count)
{
    if (_Right.size() < _Roff)
        ((CharString *)this)->_Xran();	// _Roff off end
    size_type _Num = _Right.size() - _Roff;
    if (_Count < _Num)
        _Num = _Count;	// trim _Num to size

    if (this == &_Right)
        erase((size_type)(_Roff + _Num)), erase(0, _Roff);	// substring
    else if (_Grow(_Num))
        {	// make room and assign new stuff
        char_traits<unsigned short>::copy(this->_Myptr(),
            _Right._Myptr() + _Roff, _Num);
        _Eos(_Num);
        }
    return (*this);
}

} // namespace std

template class std::basic_string<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> >;
