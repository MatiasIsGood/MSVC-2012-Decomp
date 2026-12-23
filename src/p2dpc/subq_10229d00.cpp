// @ 0x10229d00 exact
// std::match_results<const char *, UTCPoolAllocator<8, std::sub_match<const char *> > >
// default constructor from p2dpc.obj. Only _Ready is set; _Org stays uninitialized and the
// vector and the three sub_match members get their default constructors.
#include <regex>
#include "pool.h"

typedef std::match_results<const char *, UTCPoolAllocator<8, std::sub_match<const char *> > > MatchResults;

template MatchResults::match_results();
