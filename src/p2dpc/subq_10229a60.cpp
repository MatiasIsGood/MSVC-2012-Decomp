// @ 0x10229a60 exact
#include <string>

// The original keeps both helpers out of line in this instantiation.
template <> __declspec(noinline) void std::basic_string<char>::_Tidy(bool, unsigned);
template <> __declspec(noinline) void std::basic_string<char>::_Assign_rv(std::basic_string<char>&&);

template class std::basic_string<char>;
