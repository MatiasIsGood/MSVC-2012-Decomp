// @ 0x1023d830 exact
// std::multimap<tagSYM *, tagSYMBOL *>::insert(pair<tagSYM *, tagSYMBOL *> &&): the rvalue
// pair binds the member-template overload, which forwards to _Tree::insert and returns the
// iterator half of its pair<iterator, bool> result.
#include "pool.h"
#include <map>

struct tagSYM;
struct tagSYMBOL;

typedef std::pair<tagSYM *, tagSYMBOL *> TagPair;
typedef std::multimap<tagSYM *, tagSYMBOL *, std::less<tagSYM *>,
    UTCPoolAllocator<0, TagPair> > TagMultimap;

// The explicit instantiation keeps the wrapper a function of its own, as it is in the original object.
template TagMultimap::iterator TagMultimap::insert<TagPair>(TagPair &&);
