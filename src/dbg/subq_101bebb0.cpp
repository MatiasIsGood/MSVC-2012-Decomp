// @ 0x101bebb0 exact
// std::vector<T, std::allocator<T> >::_Tidy, ICF-folded across the six vector types listed
// at the address. Hand-declared: the original calls an imported _Container_base0::_Orphan_all
// and operator delete through the IAT, which the VC11 headers do not produce at
// _ITERATOR_DEBUG_LEVEL 0.

namespace std {

class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};

#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

template<class T> class allocator {
public:
    typedef unsigned int size_type;
    typedef T value_type;
    typedef T *pointer;
    void deallocate(pointer p, size_type) { __identifier("??3@YAXPAX@Z")(p); }
};

template<class T, class A> class vector : public _Container_base0 {
public:
    typedef T value_type;
    typedef A allocator_type;
    typedef unsigned int size_type;
protected:
    void _Tidy();
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    A _Alval;
};

}

template<class T, class A> void std::vector<T, A>::_Tidy()
{
    if (this->_Myfirst != 0)
    {
        this->_Orphan_all();
        this->_Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
        this->_Myfirst = 0;
        this->_Mylast = 0;
        this->_Myend = 0;
    }
}

template class std::vector<char, std::allocator<char> >;
