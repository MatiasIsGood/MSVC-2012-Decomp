// Library template member from p2dpc.obj: std::vector<sub_match<const char *>>::erase.
// The original build kept the iterator comparisons, clear and _Move out of line,
// so the std pieces are declared by hand with the shipped headers' names and
// layout; only erase is instantiated. No standard header is included.

// Only the name of the pool allocator is needed, as a template argument.
template <int Pool, class T>
class UTCPoolAllocator;

namespace std {
    template <class _BidIt>
    class sub_match { };    // only its name matters here

    struct _Nonscalar_ptr_iterator_tag { };

    template <class _Ty>
    struct _Simple_types {
        typedef _Ty value_type;
        typedef _Ty *pointer;
        typedef const _Ty *const_pointer;
        typedef _Ty &reference;
        typedef const _Ty &const_reference;
        typedef unsigned int size_type;
        typedef int difference_type;
    };

    template <class _Myvec>
    class _Vector_const_iterator;

    template <class _Myvec>
    class _Vector_iterator;

    template <class _Val_types>
    class _Vector_val {
    public:
        typedef _Vector_val<_Val_types> _Myt;
        typedef typename _Val_types::value_type value_type;
        typedef typename _Val_types::size_type size_type;
        typedef typename _Val_types::difference_type difference_type;
        typedef typename _Val_types::pointer pointer;
        typedef typename _Val_types::const_pointer const_pointer;
        typedef typename _Val_types::reference reference;
        typedef typename _Val_types::const_reference const_reference;
        typedef _Vector_iterator<_Myt> iterator;
        typedef _Vector_const_iterator<_Myt> const_iterator;

        _Vector_val() : _Myfirst(0), _Mylast(0), _Myend(0) { }

        pointer _Myfirst;   // pointer to beginning of array
        pointer _Mylast;    // pointer to current end of sequence
        pointer _Myend;     // pointer to end of array
    };

    template <class _Myvec>
    class _Vector_const_iterator {
    public:
        typedef _Vector_const_iterator<_Myvec> _Myiter;
        typedef typename _Myvec::pointer _Tptr;

        _Vector_const_iterator() : _Ptr(0) { }
        _Vector_const_iterator(_Tptr _Parg) : _Ptr(_Parg) { }

        // kept out of line in the original, so never inlined here either
        __declspec(noinline) bool operator==(const _Myiter &_Right) const
            { return (_Ptr == _Right._Ptr); }
        __declspec(noinline) bool operator!=(const _Myiter &_Right) const
            { return (_Ptr != _Right._Ptr); }

        _Tptr _Ptr;
    };

    template <class _Myvec>
    class _Vector_iterator : public _Vector_const_iterator<_Myvec> {
    public:
        typedef _Vector_iterator<_Myvec> _Myiter;
        typedef _Vector_const_iterator<_Myvec> _Mybase;

        _Vector_iterator() { }
        _Vector_iterator(typename _Myvec::pointer _Parg) : _Mybase(_Parg) { }
    };

    template <class _Ty, class _Alloc>
    class vector : public _Vector_val<_Simple_types<_Ty> > {
    public:
        typedef _Vector_val<_Simple_types<_Ty> > _Mybase;
        typedef typename _Mybase::pointer pointer;
        typedef typename _Mybase::iterator iterator;
        typedef typename _Mybase::const_iterator const_iterator;
        typedef typename _Mybase::size_type size_type;

        iterator begin() { return (iterator(this->_Myfirst)); }
        iterator end() { return (iterator(this->_Mylast)); }
        iterator _Make_iter(const_iterator _Where) const
            { return (iterator(_Where._Ptr)); }

        void clear();   // out of line in the original

        iterator erase(const_iterator _First_arg, const_iterator _Last_arg);
    };

    template <class _InIt, class _OutIt>
    _OutIt _Move(_InIt _First, _InIt _Last, _OutIt _Dest,
        _Nonscalar_ptr_iterator_tag);

    template <class _InIt, class _OutIt>
    _OutIt _Move(_InIt _First, _InIt _Last, _OutIt _Dest)
        { return (_Move(_First, _Last, _Dest, _Nonscalar_ptr_iterator_tag())); }

    // sub_match has a trivial destructor: destroying is a no-op
    template <class _Ty>
    void _Destroy(_Ty *, _Ty *) { }

    template <class _Ty, class _Alloc>
    typename vector<_Ty, _Alloc>::iterator vector<_Ty, _Alloc>::erase(
        const_iterator _First_arg, const_iterator _Last_arg)
    {   // erase [_First, _Last)
        if (_First_arg == begin() && _Last_arg == end())
            clear();
        else if (_First_arg != _Last_arg)
            {   // clear partial
            iterator _First = _Make_iter(_First_arg);
            iterator _Last = _Make_iter(_Last_arg);

            if (_First != _Last)
                {   // worth doing, copy down over hole
                _Nonscalar_ptr_iterator_tag _Tag;
                pointer _Ptr = _Move(_Last._Ptr, this->_Mylast, _First._Ptr,
                    _Tag);
                _Destroy(_Ptr, this->_Mylast);
                this->_Mylast = _Ptr;
                }
            }
        return (_Make_iter(_First_arg));
    }
}

typedef std::vector<std::sub_match<const char *>,
    UTCPoolAllocator<8, std::sub_match<const char *> > > SubMatchVec;

// @ 0x1023b1f0 exact
template SubMatchVec::iterator SubMatchVec::erase(
    SubMatchVec::const_iterator, SubMatchVec::const_iterator);
