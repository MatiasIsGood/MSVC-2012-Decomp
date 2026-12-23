// @ 0x101be460 forced frame align pad
// std::_Move<vector<unsigned long, UTCPoolAllocator<4, unsigned long> > *,
// ...> from dbg.obj: move-assign each vector element. The move assignment
// operator itself is a call in the original, so it is declared here only.
namespace std {
template <class T> class allocator;
template <class T, class A> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    vector &operator=(vector &&_Right);
};

struct _Nonscalar_ptr_iterator_tag {};

template <class T> T &&move(T &_X) { return ((T &&)_X); }

template <class _InIt, class _OutIt>
_OutIt _Move(_InIt _First, _InIt _Last, _OutIt _Dest, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        *_Dest = move(*_First);
    return (_Dest);
}
} // namespace std

template <int P, class T> class UTCPoolAllocator;

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > PoolVector;

void MovePoolVectors(PoolVector *first, PoolVector *last, PoolVector *dest)
{
    std::_Move(first, last, dest, std::_Nonscalar_ptr_iterator_tag());
}
