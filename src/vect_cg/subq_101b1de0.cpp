// build: ltcg
// @ 0x101b1de0 forced 0,2,3,4/1; frame align pad
// std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >::resize(unsigned int) from vect_cg.obj.
// The original c2.dll was built with exceptions off in the STL. Its resize calls go to the
// ICF-kept vector<unsigned int, UTCPoolAllocator<8, unsigned int> > COMDATs, so the body below
// spells them out through that instantiation.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <vector>

class Tuple;

namespace std {

// Kept out of line: the original calls it from resize.
template <>
__declspec(noinline)
void _Uninit_def_fill_n<unsigned int *, unsigned, UTCPoolAllocator<8, unsigned int>, unsigned int>(
    unsigned int *_First, unsigned _Count,
    _Wrap_alloc<UTCPoolAllocator<8, unsigned int> > &_Al, unsigned int *, _Nonscalar_ptr_iterator_tag)
{
    unsigned int *_Next = _First;
    for (; 0 < _Count; --_Count, ++_First)
        _Al.construct(_First);
}

typedef vector<unsigned int, UTCPoolAllocator<8, unsigned int> > UintVec;

// Kept out of line: the original's cold erase is a call under this COMDAT name.
template <>
__declspec(noinline) UintVec::iterator UintVec::erase(const_iterator _First_arg, const_iterator _Last_arg)
{
    iterator _First = _Make_iter(_First_arg);
    iterator _Last = _Make_iter(_Last_arg);
    if (_First != _Last)
    {
        iterator _Newend = _Move(_Last, end(), _First);
        _Destroy(_Newend._Ptr, _Mylast);
        _Mylast = _Newend._Ptr;
    }
    return _First;
}

template <>
void vector<Tuple *, UTCPoolAllocator<8, Tuple *> >::resize(size_type _Newsize)
{
    if (_Newsize < size())
        ((UintVec *)this)->erase(((UintVec *)this)->begin() + _Newsize, ((UintVec *)this)->end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        _Uninit_def_fill_n<unsigned int *, unsigned, UTCPoolAllocator<8, unsigned int>, unsigned int>(
            (unsigned int *)_Mylast, _Newsize - size(),
            *(_Wrap_alloc<UTCPoolAllocator<8, unsigned int> > *)&_Alval, (unsigned int *)0,
            _Nonscalar_ptr_iterator_tag());
        this->_Mylast += _Newsize - size();
    }
}

}

template class std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >;
