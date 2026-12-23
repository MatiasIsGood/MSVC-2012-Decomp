// @ 0x10228420 exact
#include <regex>

typedef std::_Cmp_icase<std::regex_traits<char> > Icase;

template const char *
std::_Cmp_chrange<const char *, const char *, Icase>(
    const char *, const char *, const char *, const char *, Icase, bool);
