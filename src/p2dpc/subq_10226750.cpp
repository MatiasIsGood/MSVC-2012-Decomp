// build: ltcg
// Library template member from p2dpc.obj.
// @ 0x10226750 exact
#include <xstring>

namespace std {
// The original link folded this call's argument into the callee, so it was not read.
template<> __declspec(noinline) int
basic_string<char, char_traits<char>, allocator<char> >::compare(const char *) const
{ return this->_Mysize == 0 ? 0 : 1; }
}

#include <string>

// std::operator==(const basic_string<char>&, const char*)
template bool std::operator==<char, std::char_traits<char>, std::allocator<char> >(
    const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &,
    const char *);
