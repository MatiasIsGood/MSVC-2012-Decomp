// @ 0x101be540 forced counts entry=1000 bi@5.0=0:0:0 fill; speed off
// std::_Uninit_copy for move_iterator<vector<unsigned long>::iterator> into raw unsigned long,
// from dbg.obj. The original keeps the iterator's operator!= and the allocator's construct out of
// line and has no exception frame, so the library is compiled with _HAS_EXCEPTIONS 0.
// The construct target is the shared address 0x100f2610 (also named
// ?construct@?$allocator@I@std@@QAEXPAIABI@Z); it is declared __stdcall so the caller pushes the
// two arguments and the callee pops them.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>

void __stdcall sub_100f2610(unsigned long *dest, const unsigned long &value);

template <int Pool, class T> class UTCPoolAllocator : public std::allocator<T> {
public:
    void construct(T *p, const T &v) const { sub_100f2610(p, v); }
};

typedef std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<unsigned long> > > > MoveIt;
typedef std::_Wrap_alloc<UTCPoolAllocator<4, unsigned long> > PoolWrap;

template <> __declspec(noinline)
bool std::operator!=<MoveIt::iterator_type, MoveIt::iterator_type>(const MoveIt &_Left, const MoveIt &_Right)
{
    return !(_Left == _Right);
}

// The library's loop with its iterator members written out.
template <>
unsigned long *std::_Uninit_copy<MoveIt, unsigned long *, UTCPoolAllocator<4, unsigned long> >(
    MoveIt _First, MoveIt _Last, unsigned long *_Dest, PoolWrap &, std::_Nonscalar_ptr_iterator_tag)
{
    unsigned long *&_Next = (unsigned long *&)_First;
    for (; _First != _Last; ++_Dest, ++_Next)
        sub_100f2610(_Dest, *_Next);
    return _Dest;
}
