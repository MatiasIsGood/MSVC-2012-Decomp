// @ 0x100fa7a0 forced conv ?_Freeheadnode@?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@@@@std@@@std@@QAEXPAU?$_Tree_node@U?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@PAX@2@@Z dead=0
// build: ltcg /Zc:wchar_t-
// Scalar deleting destructor of the _iobuf -> string-stream map from context.obj.
#include <sstream>
#include <map>
#include "pool.h"

struct _iobuf;

// The map object itself lives in pool storage: deleting it frees nothing.
void __cdecl operator delete(void *p) throw() { (void)p; }

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > SStream;
typedef std::map<_iobuf *, SStream, std::less<_iobuf *>, UTCPoolAllocator<48, std::pair<_iobuf *, SStream> > > IoMap;
typedef std::_Tree<std::_Tmap_traits<_iobuf *, SStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, SStream> >, false> > IoTree;
typedef std::_Tree_alloc<false, std::_Tree_base_types<std::pair<_iobuf *const, SStream>,
    UTCPoolAllocator<48, std::pair<_iobuf *, SStream> > > > IoTreeAlloc;

// Both are out of line in the original.
template <> __declspec(noinline) void IoTree::_Tidy()
{
    erase(begin(), end());
}
template <> void IoTreeAlloc::_Freeheadnode(IoTree::_Nodeptr);

IoMap *subq_100fa7a0_p;

void subq_100fa7a0_probe()
{
    delete subq_100fa7a0_p;
}
