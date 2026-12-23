// build: ltcg /EHs-c-
// @ 0x1018c120 forced 0,2,3,4/1; frame align pad
// std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
//     UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::resize
// from dbg.obj.
// The original resize has no EH frame, so <vector> is parsed with exceptions off.
// Its size() calls were ICF-folded onto vector<sub_match<const char *> >::size (identical
// body), so the body is written out calling that instantiation through a cast; the fill
// helper is kept out of line.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <vector>
#undef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 1
#include <regex>

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > UlongVector;
typedef std::vector<UlongVector, UTCPoolAllocator<4, UlongVector> > UlongVectorVector;
typedef std::vector<std::sub_match<const char *>,
                    UTCPoolAllocator<8, std::sub_match<const char *> > > SubMatchVector;

// The original calls size() five times but inlines begin()/end(): keep size out of line.
template <> __declspec(noinline) SubMatchVector::size_type SubMatchVector::size() const
{
    return this->_Mylast - this->_Myfirst;
}

// The original calls the fill helper instead of inlining it.
namespace std {
template <>
__declspec(noinline)
void _Uninit_def_fill_n<UlongVector *, unsigned int,
    UTCPoolAllocator<4, UlongVector>, UlongVector>(
        UlongVector * _First, unsigned int _Count,
        _Wrap_alloc<UTCPoolAllocator<4, UlongVector> > & _Al, UlongVector *,
        _Nonscalar_ptr_iterator_tag)
{
    for (; 0 < _Count; --_Count, ++_First)
        _Al.construct(_First);
}
}

template <> void UlongVectorVector::resize(unsigned _Newsize)
{
    if (_Newsize < ((const SubMatchVector *)this)->size())
        erase(begin() + _Newsize, end());
    else if (((const SubMatchVector *)this)->size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - ((const SubMatchVector *)this)->size());
        _Uninitialized_default_fill_n(_Mylast,
            _Newsize - ((const SubMatchVector *)this)->size(), _Alval);
        _Mylast += _Newsize - ((const SubMatchVector *)this)->size();
    }
}

// The specialization above is unreferenced otherwise and the linker would drop it.
void (UlongVectorVector::*volatile g_resize)(unsigned) = &UlongVectorVector::resize;
