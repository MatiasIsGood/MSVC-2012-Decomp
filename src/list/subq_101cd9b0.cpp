// @ 0x101cd9b0 forced frame align pad
// std::pair converting move constructor with the enable_if void ** argument:
// pair<tagMOD *, set<LISTER_BUFFER *, ...> > from the same pair type.
#include "fleet/list_s050.h"
#include <set>
#include <utility>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
                 UTCPoolAllocator<8, LISTER_BUFFER *> > ListBufferSet;
typedef std::pair<tagMOD *, ListBufferSet> ModBufferPair;

// The original keeps the set's move constructor as a call; pin it out of line.
template <> __declspec(noinline) ListBufferSet::set(ListBufferSet &&_Right)
    : _Mybase(_STD move(_Right), _Right._Getal()) {}

ModBufferPair move_mod_buffer_pair(ModBufferPair &&p)
{
    return ModBufferPair(_STD move(p), (void **)0);
}
