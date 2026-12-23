// @ 0x101bebe0 exact
// build: ltcg
// std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
//     UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::clear
// Hand-declared: the original calls an imported _Container_base0::_Orphan_all and keeps
// _Destroy_range out of line, which the VC11 headers do not produce here.

extern void subq_101bebe0_sink(void *);

template<int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    void destroy(pointer _Ptr) { subq_101bebe0_sink(_Ptr); }
};

namespace std {

class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};

struct _Nonscalar_ptr_iterator_tag {};

template<class _Alloc> struct _Wrap_alloc : public _Alloc {
public:
    typedef typename _Alloc::pointer pointer;
    void destroy(pointer _Ptr) { _Alloc::destroy(_Ptr); }
};

template<class _Ty>
_Nonscalar_ptr_iterator_tag _Ptr_cat(_Ty *, _Ty *)
{
    return _Nonscalar_ptr_iterator_tag();
}

template<class _Alloc>
__declspec(noinline)
void _Destroy_range(typename _Alloc::pointer _First, typename _Alloc::pointer _Last,
    _Alloc &_Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_First)
        _Al.destroy(_First);
}

template<class T, class A> class vector : public _Container_base0 {
public:
    typedef T value_type;
    typedef A allocator_type;
    typedef typename _Wrap_alloc<A>::pointer pointer;
    void clear();
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
};

#pragma inline_depth(0)
template<class T, class A> void vector<T, A>::clear()
{
    this->_Orphan_all();
    _Wrap_alloc<A> _Alval;
    _Nonscalar_ptr_iterator_tag _Tag;   // dispatch-only; its value is never read
    _Destroy_range(this->_Myfirst, this->_Mylast, _Alval, _Tag);
    this->_Mylast = this->_Myfirst;
}
#pragma inline_depth()

}

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > SymbolOffsetVector;
template class std::vector<SymbolOffsetVector, UTCPoolAllocator<4, SymbolOffsetVector> >;
