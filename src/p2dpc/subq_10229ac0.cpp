// @ 0x10229ac0 exact
#include <string>

// The original keeps both helpers out of line in this instantiation.
template <> __declspec(noinline) void std::basic_string<char>::_Tidy(bool, unsigned);
template <> __declspec(noinline) std::basic_string<char>& std::basic_string<char>::assign(const char *, unsigned);

template class std::basic_string<char>;
