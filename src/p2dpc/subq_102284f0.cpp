// @ 0x102284f0 exact
#define _HAS_EXCEPTIONS 0
#pragma inline_depth(0)
#include <vector>
#include <string>

// begin() stays inlined in the original even though insert does not; build the
// iterator in place so no out-of-line constructor is needed.
template <> __forceinline std::vector<char>::iterator
std::vector<char>::begin() _NOEXCEPT
{
    iterator _It;
    _It._Ptr = _Myfirst;
    return _It;
}

void probe_102284f0(std::string &s)
{
    std::vector<char> v(s.begin(), s.end());
}
