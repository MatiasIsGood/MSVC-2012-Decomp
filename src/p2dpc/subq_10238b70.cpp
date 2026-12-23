// build: ltcg
// @ 0x10238b70 forced frame align pad
// std::_Parser<const char *, char, std::regex_traits<char> >::_ClassAtom from p2dpc.obj.
#include <regex>

// _Do_ffnx stays a call in the original: keep it out of line.
template <> __declspec(noinline) bool std::_Parser<const char*, char, std::regex_traits<char> >::_Do_ffnx(char);

template std::_Prs_ret std::_Parser<const char*, char, std::regex_traits<char> >::_ClassAtom();
