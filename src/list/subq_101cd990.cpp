// @ 0x101cd990 exact
// std::pair converting constructor: pair(tagMOD *&, set<LISTER_BUFFER *, ...> &&).
#include "fleet/list_s050.h"
#include <set>
#include <utility>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListBufferSet;
typedef std::pair<tagMOD *, ListBufferSet> ModBufferPair;

// The original keeps the set's move constructor as a call; pin it out of line.
template <> __declspec(noinline) ListBufferSet::set(ListBufferSet &&_Right)
    : _Mybase(_STD move(_Right), _Right._Getal()) {}

// Force the converting constructor out of line, as the original has it.
#pragma inline_depth(0)
ModBufferPair make_mod_buffer_pair(tagMOD *&mod, ListBufferSet &&buffers)
{
    return ModBufferPair(mod, static_cast<ListBufferSet &&>(buffers));
}
#pragma inline_depth()
