// Library template members from p2dpc.obj.
// Hand-declared: the VC11 <vector> inlines the fill loop into _Ufill, while the
// original calls std::_Fill_n directly.

namespace std {
template <class _Ty>
class allocator;

template <class _OutIt, class _Diff, class _Ty>
_OutIt _Fill_n(_OutIt, _Diff, const _Ty &);

template <class _Ty, class _Alloc>
class vector {
public:
    typedef unsigned int size_type;
    typedef _Ty value_type;
    typedef _Ty *pointer;

protected:
    pointer _Ufill(pointer _Ptr, size_type _Count, const value_type *_Pval);
};
}

template <class _Ty, class _Alloc>
_Ty *std::vector<_Ty, _Alloc>::_Ufill(pointer _Ptr, size_type _Count,
                                     const value_type *_Pval) {
    _Fill_n(_Ptr, _Count, *_Pval);
    return _Ptr + _Count;
}

// @ 0x1023ac10 exact
template class std::vector<unsigned int, std::allocator<bool> >;
