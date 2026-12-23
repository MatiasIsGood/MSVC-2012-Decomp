// build: ltcg
// @ 0x10229070 exact
// std::vector<std::sub_match<const char *>, UTCPoolAllocator<8, std::sub_match<const char *> > >::_Umove.
#include "pool.h"
#include <regex>
#include <vector>

typedef std::vector<std::sub_match<const char *>,
                   UTCPoolAllocator<8, std::sub_match<const char *> > > Vsub;

template std::sub_match<const char *> *Vsub::_Umove<std::sub_match<const char *> *>(
    std::sub_match<const char *> *, std::sub_match<const char *> *,
    std::sub_match<const char *> *);
