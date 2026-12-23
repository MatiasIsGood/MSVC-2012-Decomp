// @ 0x10228e00 exact
// std::_Move for sub_match<const char *> * iterators with _Nonscalar_ptr_iterator_tag,
// from p2dpc.obj: move-assigns each 12-byte sub_match (two pointers and the matched bool)
// and returns the advanced destination pointer.
#include <regex>
#include "pool.h"

typedef std::sub_match<const char *> SubMatch;

template SubMatch *std::_Move<SubMatch *, SubMatch *>(SubMatch *, SubMatch *, SubMatch *,
    std::_Nonscalar_ptr_iterator_tag);
