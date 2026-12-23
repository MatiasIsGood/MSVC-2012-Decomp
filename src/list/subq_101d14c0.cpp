// build: ltcg
// Library string member from list.obj.
#include "pool.h"
#define private public
#include <string>
#undef private

// All _Xran instantiations are identical and folded by ICF, so the original's
// erase calls the basic_string<char> copy. The original build did not treat it
// as noreturn (the code after the call is laid out as reachable).
namespace std {
template <>
__declspec(noinline) void basic_string<char, char_traits<char>, allocator<char> >::_Xran() const
{
    _Xout_of_range("invalid string position");
}
} // namespace std

// @ 0x101d14c0 forced 0,1,2,3,4,5
template <>
std::string &std::string::erase(std::string::size_type _Off)
{
    if (this->_Mysize < _Off)
        _Xran();
    _Eos(_Off);
    return (*this);
}

// Keep the specialized erase emitted even though nothing calls it.
std::string &(std::string::*g_erase_101d14c0)(std::string::size_type) = &std::string::erase;
