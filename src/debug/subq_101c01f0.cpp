// build: ltcg
// @ 0x101c01f0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
// std::basic_string<char, std::char_traits<char>, std::allocator<char> >::assign(const _Myt&, size_type, size_type)
#include <string>

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > CharString;

namespace std {
// _Xran is a call of its own in the original.
template<> __declspec(noinline) void CharString::_Xran() const;

// The original's _Grow is a whole-program clone that never reads _Trim (its callers all pass
// false), so the caller pushes a dead register instead of materializing the constant.
template<> bool CharString::_Grow(size_type _Newsize, bool)
{
    if (max_size() < _Newsize)
        _Xlen();
    if (this->_Myres < _Newsize)
        _Copy(_Newsize, this->_Mysize);
    else if (_Newsize == 0)
        _Eos(0);
    return (0 < _Newsize);
}
}

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
