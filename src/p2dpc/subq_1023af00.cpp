// build: ltcg
// @ 0x1023af00 open 86% inline: LTCG-specialized clone of basic_string::compare(const char*); the original passes a global buffer, calls char_traits::length with the arg in ecx, and pushes a dead _Off

#include <string>

// basic_string<char>::compare(const char*) const
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
