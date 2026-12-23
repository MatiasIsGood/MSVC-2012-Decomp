// build: ltcg
// @ 0x101cdb60 exact
// std::_Tree<...>::_Insert_at for the ListerMap from list.obj.
// The original calls _Destroy_if_not_nil out of line, and passes the merged
// string blob it knows by address to the length-error handler, so xtree's
// literal is redirected to that symbol while the header is parsed.
#include "fleet/list_s050.h"

// "map/set<T> too long": the original's merged string blob, named by its address.
extern const char g_1002793c[];

#define _Xlength_error(x) _Xlength_error((const char *)g_1002793c)
#include <map>
#undef _Xlength_error
#include <set>

extern const char g_1002793c[] = "map/set<T> too long";

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > > ListerMap;

namespace std {
typedef _Tmap_traits<tagMOD *, ListerSet, less<tagMOD *>, UTCPoolAllocator<8, pair<tagMOD *, ListerSet> >, false> ListerMapTraits;
typedef _Tree<ListerMapTraits> ListerTree;

// The original keeps the call in _Insert_at's overflow path.
template<>
__declspec(noinline) void ListerTree::_Destroy_if_not_nil(ListerTree::_Nodeptr _Newnode)
{
    this->_Getal().destroy(&this->_Myval(_Newnode));
    this->_Getal().deallocate(_Newnode, 1);
}
}

template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
