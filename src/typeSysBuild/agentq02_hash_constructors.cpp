// build: /EHs-c-
// Library _Hash constructors from typeSysBuild.obj. The original has no exception frame here, and keeps the
// _List_alloc constructor out of line.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagRICHTYPE;
struct tagMOD;
struct tagSYMBOL;
namespace TypeSystem {
class PdbTRP;
}

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > > Uric35;
typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > > Uric37;
typedef std::unordered_multimap<unsigned long, std::pair<tagMOD *, tagSYMBOL *>, std::hash<unsigned long>,
    std::equal_to<unsigned long>,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > > Mmod34;
typedef std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>,
    std::equal_to<unsigned short *>,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > Updb37;

// @ 0x1012ee60 forced inline ??0?$list@U?$pair@$$CBII@std@@V?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@Z#1/??0?$_List_buy@U?$pair@$$CBII@std@@V?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@Z#1/??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@$$CBII@std@@V?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@Z no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@$$CBII@std@@V?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@Z dead=1
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > >;

// @ 0x10135550 forced inline ??0?$list@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@V?$UTCPoolAllocator@$0CD@U?$pair@IPAUtagRICHTYPE@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CD@U?$pair@IPAUtagRICHTYPE@@@std@@@@@Z#1/??0?$_List_buy@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@V?$UTCPoolAllocator@$0CD@U?$pair@IPAUtagRICHTYPE@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CD@U?$pair@IPAUtagRICHTYPE@@@std@@@@@Z#1/??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@V?$UTCPoolAllocator@$0CD@U?$pair@IPAUtagRICHTYPE@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CD@U?$pair@IPAUtagRICHTYPE@@@std@@@@@Z no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@V?$UTCPoolAllocator@$0CD@U?$pair@IPAUtagRICHTYPE@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CD@U?$pair@IPAUtagRICHTYPE@@@std@@@@@Z dead=1
template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > >;

// @ 0x10135f10 forced inline ??0?$list@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@IPAUtagRICHTYPE@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CF@U?$pair@IPAUtagRICHTYPE@@@std@@@@@Z#1/??0?$_List_buy@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@IPAUtagRICHTYPE@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CF@U?$pair@IPAUtagRICHTYPE@@@std@@@@@Z#1/??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@IPAUtagRICHTYPE@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CF@U?$pair@IPAUtagRICHTYPE@@@std@@@@@Z no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@IPAUtagRICHTYPE@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CF@U?$pair@IPAUtagRICHTYPE@@@std@@@@@Z dead=1
template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > >;

// @ 0x101915d0 forced inline ??0?$list@U?$pair@$$CBKU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@V?$UTCPoolAllocator@$0CC@U?$pair@KU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CC@U?$pair@KU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@@@@Z#1/??0?$_List_buy@U?$pair@$$CBKU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@V?$UTCPoolAllocator@$0CC@U?$pair@KU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CC@U?$pair@KU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@@@@Z#1/??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@$$CBKU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@V?$UTCPoolAllocator@$0CC@U?$pair@KU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CC@U?$pair@KU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@@@@Z no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@$$CBKU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@V?$UTCPoolAllocator@$0CC@U?$pair@KU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CC@U?$pair@KU?$pair@PAUtagMOD@@PAUtagSYMBOL@@@std@@@std@@@@@Z dead=1
template class std::unordered_multimap<unsigned long, std::pair<tagMOD *, tagSYMBOL *>, std::hash<unsigned long>,
    std::equal_to<unsigned long>,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > > >;

// @ 0x101af330 forced inline ??0?$list@U?$pair@QAGPAVPdbTRP@TypeSystem@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@Z#1/??0?$_List_buy@U?$pair@QAGPAVPdbTRP@TypeSystem@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@Z#1/??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@QAGPAVPdbTRP@TypeSystem@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@Z no; conv ??0?$_List_alloc@$0A@U?$_List_base_types@U?$pair@QAGPAVPdbTRP@TypeSystem@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@Z dead=1
template class std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>,
    std::equal_to<unsigned short *>,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > >;
