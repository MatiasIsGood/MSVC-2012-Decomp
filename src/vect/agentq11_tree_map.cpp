// Tree members from vect.obj (the tuple-pair map).
#include <map>
#include <utility>
#include "pool.h"

class Tuple;

// @ 0x10174fa0 forced 0,4,5,1,3,2; inline ??R?$less@H@std@@QBE_NABH0@Z no; conv ??R?$less@H@std@@QBE_NABH0@Z dead=0
template class std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
                        UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > >;

template class std::_Tree<std::_Tmap_traits<int, std::pair<Tuple *, Tuple *>, std::less<int>,
                                           UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > >,
                                           false> >;
