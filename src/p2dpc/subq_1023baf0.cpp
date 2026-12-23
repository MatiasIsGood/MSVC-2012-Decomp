// build: ltcg /EHs-c-
// std::vector<sub_match<const char *>, UTCPoolAllocator<8, ...> >::resize, from p2dpc.obj.
// The original resize has no EH frame, so <vector> is parsed with exceptions off;
// <regex> (which defines sub_match) still needs them.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <vector>
#undef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 1
#include <regex>

typedef std::vector<std::sub_match<const char *>,
                    UTCPoolAllocator<8, std::sub_match<const char *> > > SubMatchVector;
typedef UTCPoolAllocator<8, std::sub_match<const char *> > SubMatchAlloc;
typedef std::_Wrap_alloc<SubMatchAlloc> SubMatchWrapAlloc;

// The original calls size() five times but inlines begin()/end(): keep size out of line.
template <>
__declspec(noinline) SubMatchVector::size_type SubMatchVector::size() const
{
    return this->_Mylast - this->_Myfirst;
}

// The original calls the fill helper instead of inlining it.
namespace std {
template <>
__declspec(noinline)
void _Uninit_def_fill_n<std::sub_match<const char *> *, unsigned int,
    SubMatchAlloc, std::sub_match<const char *> >(
        std::sub_match<const char *> * _First, unsigned int _Count,
        SubMatchWrapAlloc & _Al, std::sub_match<const char *> *,
        _Nonscalar_ptr_iterator_tag)
{
    for (; 0 < _Count; --_Count, ++_First)
        _Al.construct(_First);
}
}

// @ 0x1023baf0 forced frame align pad
template void SubMatchVector::resize(unsigned int);
