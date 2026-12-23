// @ 0x10228360 exact
// std::_Cmp_chrange<const char *, const char *, std::_Cmp_collate<std::regex_traits<char> > >
// from p2dpc.obj: compares two character ranges with the collate functor.
#include <regex>

template const char *
std::_Cmp_chrange<const char *, const char *, std::_Cmp_collate<std::regex_traits<char> > >(
    const char *, const char *, const char *, const char *,
    std::_Cmp_collate<std::regex_traits<char> >, bool);
