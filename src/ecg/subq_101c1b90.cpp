// build: ltcg
// @ 0x101c1b90 exact
// std::_Tree erase(const_iterator) for the lister buffer set (emit.obj).
#include "fleet/list_s050.h"
#include <set>

namespace std {
typedef _Tree_node<LISTER_BUFFER *, void *> ListerNode;
typedef _Tree_val<_Tree_simple_types<LISTER_BUFFER *> > ListerTreeVal;
template <> __declspec(noinline) ListerNode *ListerTreeVal::_Min(ListerNode *_Pnode)
{
    while (!_Isnil(_Left(_Pnode)))
        _Pnode = _Left(_Pnode);
    return _Pnode;
}
template <> __declspec(noinline) ListerNode *ListerTreeVal::_Max(ListerNode *_Pnode)
{
    while (!_Isnil(_Right(_Pnode)))
        _Pnode = _Right(_Pnode);
    return _Pnode;
}
}

template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
