// build: ltcg
// @ 0x101c07f0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15
// std::basic_string<char, std::char_traits<char>, std::allocator<char> >::erase(size_type, size_type)
#include <string>

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > CharString;

namespace std {
// _Xran is a call of its own in the original.
template<> __declspec(noinline) void CharString::_Xran() const;
}

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
