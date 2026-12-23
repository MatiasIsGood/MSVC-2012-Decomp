// @ 0x10238a40 open 93% other: signed % 32 stays mask-and-sign-fix; the original uses cdq/idiv (profile speed off)
// std::_Parser<const char *, char, std::regex_traits<char> >::_CharacterEscape from p2dpc.obj.
// The original keeps these helpers out of line.
#include <regex>

template <> __declspec(noinline) bool std::_Parser<const char*, char, std::regex_traits<char> >::_Do_ffn(char);
template <> __declspec(noinline) bool std::_Parser<const char*, char, std::regex_traits<char> >::_Do_ffnx(char);
template <> __declspec(noinline) bool std::_Parser<const char*, char, std::regex_traits<char> >::_OctalDigits();

template bool std::_Parser<const char*, char, std::regex_traits<char> >::_CharacterEscape();
