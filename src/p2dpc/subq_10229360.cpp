// @ 0x10229360 forced frame align pad
// build: ltcg
#include <map>
#include "pool.h"

typedef std::_Tree<std::_Tmap_traits<unsigned int, unsigned int, std::less<unsigned int>, UTCPoolAllocator<0, std::pair<unsigned int, unsigned int> >, false> > UIntTree;

template std::pair<UIntTree::iterator, bool> UIntTree::insert<std::pair<unsigned int, unsigned int> >(std::pair<unsigned int, unsigned int> &&);
