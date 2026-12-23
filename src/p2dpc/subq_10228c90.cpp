// @ 0x10228c90 open
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::
// _Match for match_results held in the compiler's pool allocator, from p2dpc.obj.
// build: ltcg
#include "pool.h"
#include <regex>

template bool
std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::
    _Match<UTCPoolAllocator<8, std::sub_match<const char *> > >(
        std::match_results<const char *,
            UTCPoolAllocator<8, std::sub_match<const char *> > > *,
        bool);
