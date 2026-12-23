// @ 0x10134110 exact
// std::_List_buy<...>::_Buynode (rvalue pair) from typeSysBuild.obj.
// build: ltcg
#include <list>
#include <utility>
#include "pool.h"

struct tagMOD;
struct tagSYMBOL;

typedef std::pair<const unsigned long, std::pair<tagMOD *, tagSYMBOL *> > ModSymPair;
typedef std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > ModSymArg;
typedef UTCPoolAllocator<34, ModSymArg> ModSymAlloc;
typedef std::_List_node<ModSymPair, void *> ModSymNode;
typedef UTCPoolAllocator<34, ModSymNode> ModSymNodeAlloc;

namespace std {
// The allocator's construct stays a call, as in the original.
template<>
__declspec(noinline)
void _Alloc_construct::_Fn<ModSymNodeAlloc, ModSymPair, ModSymPair>(
    _Wrap_int,
    ModSymNodeAlloc &,
    ModSymPair *_Ptr,
    ModSymPair &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) ModSymPair(std::move(_Val));
}
}

template class std::_List_buy<ModSymPair, ModSymAlloc>;
template ModSymNode *std::_List_buy<ModSymPair, ModSymAlloc>::_Buynode<ModSymPair>(
    ModSymNode *, ModSymNode *, ModSymPair &&);
