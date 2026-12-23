// build: ltcg
// @ 0x10229320 open 91% other: the _Buynode call went to the map<unsigned, unsigned> tree's node buy (identical body, one COMDAT kept by the original build); a single-file LTCG link keeps this tree's COMDAT, and MSVC 2012 rejects an explicit insert/_Buynode specialization (C2768)
// std::_Tree<std::_Tmap_traits<const unsigned char *, tagSYM *, CompareUTFStrings,
//     UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> >, false> >::insert
// <std::pair<unsigned char *, tagSYM *> > from p2dpc.obj.
#include <map>
#include "pool.h"

struct tagSYM;

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *, const unsigned char *);
};

typedef std::_Tree<std::_Tmap_traits<const unsigned char *, tagSYM *, CompareUTFStrings,
    UTCPoolAllocator<0, std::pair<const unsigned char *, tagSYM *> >, false> > NameSymTree;

template std::pair<NameSymTree::iterator, bool> NameSymTree::insert<std::pair<unsigned char *, tagSYM *> >(std::pair<unsigned char *, tagSYM *> &&);
