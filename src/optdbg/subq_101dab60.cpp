// @ 0x101dab60 exact
// build: ltcg
// std::_Uninit_move for unsigned char elements with the compiler's pool
// allocator (optdbg.obj). The pool allocator constructs through
// std::allocator<char>::construct, which stays an out-of-line call.
//
// The std pieces are declared here so the mangled names are the library's and
// the allocator's construct stays a call instead of being inlined.

namespace std {

struct _Nonscalar_ptr_iterator_tag {
};

template <class _Ty>
class allocator {
public:
    allocator() {}
    template <class _Objty, class _Type>
    void construct(_Objty *, _Type &&);
};

template <class _Alloc>
struct _Wrap_alloc : public _Alloc {
    typedef _Alloc _Mybase;
    template <class _Ty>
    void construct(_Ty *_Ptr, _Ty &&_Val)
    {
        _Mybase::construct(_Ptr, static_cast<_Ty &&>(_Val));
    }
};

template <class _InIt, class _FwdIt, class _Alloc, class _Valty>
_FwdIt _Uninit_move(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Valty *, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, (_Valty &&)*_First);
    return _Dest;
}

}

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    template <class U> void construct(pointer p, U &&v) const
    {
        std::allocator<char>().construct((char *)p, (char &)v);
    }
    void destroy(pointer p) const { p->~T(); }
};

// The allocator is empty, so construct never reads `this`: LTCG may pass any
// address for the temporary and keep the incoming ecx, as the original does.
// Its body must clobber edx (the division does) so that _Last stays in ebx
// across the call, again as in the original.
template <>
template <>
__declspec(noinline) void std::allocator<char>::construct<char, char &>(char *_Ptr, char &_Val)
{
    unsigned _Bits = (unsigned char)_Val;
    *_Ptr = (char)(_Bits / 3u);
}

template unsigned char *std::_Uninit_move<unsigned char *, unsigned char *, UTCPoolAllocator<8, unsigned char>,
    unsigned char>(unsigned char *, unsigned char *, unsigned char *,
    std::_Wrap_alloc<UTCPoolAllocator<8, unsigned char> > &, unsigned char *, std::_Nonscalar_ptr_iterator_tag);
