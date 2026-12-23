// @ 0x101374d0 forced 0,2,3,4,10,7,5,8,9,1,6
// Library tree member from ip-restrict.obj: _Tree_unchecked_const_iterator::operator-- for the
// unsigned long -> RestrictnessNode map (UTCPoolAllocator<45, ...>).
#include "pool.h"
#include <map>

namespace InterProceduralRestrictAnalysis { class RestrictnessNode; }
using InterProceduralRestrictAnalysis::RestrictnessNode;

typedef std::map<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> > > RestrictNodeMap;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned long, RestrictnessNode *> > > RestrictNodeVal;

template class std::_Tree_val<std::_Tree_simple_types<unsigned long> >;

// The original keeps _Max out of line; a declaration keeps the call a call.
template<> __declspec(noinline) RestrictNodeVal::_Nodeptr RestrictNodeVal::_Max(RestrictNodeVal::_Nodeptr);

template class std::map<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> > >;
