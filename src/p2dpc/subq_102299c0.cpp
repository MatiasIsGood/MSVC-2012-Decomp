// build: ltcg /EHs-c-
// @ 0x102299c0 forced frame align pad
// std::basic_regex<char, std::regex_traits<char> >::basic_regex(
//     const char *, syntax_option_type) (p2dpc.obj): the constructor is
// specialized by LTCG for the default _Flags, so the second argument is
// never read; a caller with the default argument reproduces it.
#include <regex>

void ParsePattern(const char *p)
{
    std::basic_regex<char> re(p);
}
