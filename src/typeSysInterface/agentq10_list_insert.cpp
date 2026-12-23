// Library container member from typeSysInterface.obj.
#include <list>
#include "pool.h"

struct tagRICHTYPE;
typedef std::list<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> > RichtypeList;

// Only the member that exists in the original is instantiated.
// @ 0x1018e530 forced conv ?_Incsize@?$list@PAUtagRICHTYPE@@V?$UTCPoolAllocator@$07PAUtagRICHTYPE@@@@@std@@QAEXI@Z dead=1; frame align pad
template void RichtypeList::_Insert<tagRICHTYPE *const &>(RichtypeList::_Unchecked_const_iterator,
    tagRICHTYPE *const &);
