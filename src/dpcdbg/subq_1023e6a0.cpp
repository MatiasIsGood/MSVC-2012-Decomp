// CDPCDbgInfoGenerator::FilterDefRangesByBytecodeAddrRange (dpcdbg.obj):
// keep the def ranges whose bytecode range overlaps [lo, hi].
#include "pool.h"

struct DEFRANGESYMHLSL;

namespace std {
template<class _Ty, class _Alloc> class vector {
public:
    typedef unsigned size_type;
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    _Alloc _Alval;
    size_type size() const { return (_Mylast - _Myfirst); }
    _Ty &operator[](size_type _Pos) { return (*(_Myfirst + _Pos)); }
    const _Ty &operator[](size_type _Pos) const { return (*(_Myfirst + _Pos)); }
    void push_back(const _Ty &);
};
}

typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;

template <int Pool, class T> T *__fastcall Allocate();

bool __fastcall sub_1023e500(const DEFRANGESYMHLSL *, unsigned long, unsigned long);

namespace DebugInfoClasses {
class CDPCDbgInfoGenerator {
    static const DefRangeVec *__fastcall FilterDefRangesByBytecodeAddrRange(
        const DefRangeVec &, unsigned long, unsigned long);
};
}

// @ 0x1023e6a0 forced frame align pad
const DefRangeVec *__fastcall DebugInfoClasses::CDPCDbgInfoGenerator::FilterDefRangesByBytecodeAddrRange(
    const DefRangeVec &_Defs, unsigned long _Lo, unsigned long _Hi)
{
    DefRangeVec *_Result = Allocate<8, DefRangeVec>();
    for (unsigned _Idx = 0; _Idx < _Defs.size(); ++_Idx) {
        const DEFRANGESYMHLSL *const &_Range = _Defs[_Idx];
        if (sub_1023e500(_Range, _Lo, _Hi))
            _Result->push_back(_Range);
    }
    return _Result;
}
