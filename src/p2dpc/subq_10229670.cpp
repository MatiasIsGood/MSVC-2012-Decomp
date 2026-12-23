// @ 0x10229670 exact
// Library locale function from p2dpc.obj: std::use_facet<std::ctype<char> >
// build: ltcg /EHs-c-
// The original TU had exceptions off: a bad cast calls abort, it does not throw.
#define _HAS_EXCEPTIONS 0
#include <locale>

template const std::ctype<char> &__cdecl std::use_facet<std::ctype<char> >(const std::locale &);
