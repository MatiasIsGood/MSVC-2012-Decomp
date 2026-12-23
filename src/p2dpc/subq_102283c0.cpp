// build: ltcg
// @ 0x102283c0 exact
#include <regex>

typedef std::_Cmp_cs<std::regex_traits<char> > Cs;

namespace std {
// The original keeps the character compare out of line.
template<> __declspec(noinline)
bool Cs::operator()(char _E1, char _E2)
{
    return (_E1 == _E2);
}
}

template const char *
std::_Cmp_chrange<const char *, const char *, Cs>(
    const char *, const char *, const char *, const char *, Cs, bool);
