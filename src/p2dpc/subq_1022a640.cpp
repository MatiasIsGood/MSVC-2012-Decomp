// build: ltcg
// @ 0x1022a640 forced ftail L10 off; recalc t279 on
// std::vector<unsigned int, std::allocator<bool> >::operator= from p2dpc.obj
// (the storage vector inside std::vector<bool>).
//
// The original was built with STL headers that call _Container_base0::_Orphan_all
// through its DLL import, and that keep empty(), _Move and _Uninit_copy out of
// line; these headers define them inline, so the class is specialized here and
// the calls re-created.
#define _Container_base0 _Container_base0_hdr
#include <vector>
#undef _Container_base0

#pragma warning(disable: 4483)
// The import of the global operator delete. <vector> declares the function itself without dllimport.
extern "C" void (__cdecl *const __identifier("_imp_??3@YAXPAX@Z"))(void *);

namespace std {

// Same name and no layout, as in the original headers: _Orphan_all is imported.
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <>
class vector<unsigned int, allocator<bool> > : public _Container_base0 {
public:
    typedef unsigned int _Ty;
    typedef allocator<bool> _Alloc;
    typedef _Wrap_alloc<_Alloc> _Alty;
    typedef _Ty *pointer;
    typedef unsigned int size_type;

    _Alty &_Getal() { return _Alval; }
    size_type size() const { return _Mylast - _Myfirst; }
    size_type capacity() const { return _Myend - _Myfirst; }
    bool empty() const;
protected:
    bool _Buy(size_type _Count);
public:
    vector &operator=(const vector &_Right);

    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    _Alty _Alval;
};

__declspec(noinline) bool vector<unsigned int, allocator<bool> >::empty() const
{
    return _Myfirst == _Mylast;
}

__declspec(noinline) bool vector<unsigned int, allocator<bool> >::_Buy(size_type _Count)
{
    _Myfirst = _Myend = _Mylast = 0;
    if (_Count == 0)
        return false;
    _Myfirst = (pointer)_Alval.allocate(_Count);
    _Mylast = _Myfirst;
    _Myend = _Myfirst + _Count;
    return true;
}

template <>
__declspec(noinline)
unsigned int *_Move<unsigned int *, unsigned int *>(
    unsigned int *_First, unsigned int *_Last, unsigned int *_Dest,
    _Scalar_ptr_iterator_tag)
{
    ptrdiff_t _Count = _Last - _First;
    memmove(&*_Dest, &*_First, _Count * sizeof(*_First));
    return _Dest + _Count;
}

// The link folded it with the one for allocator<unsigned int>.
typedef _Wrap_alloc<allocator<unsigned int> > _Folded_alloc;
template <>
__declspec(noinline)
unsigned int *_Uninit_copy<unsigned int, unsigned int>(unsigned int *_First, unsigned int *_Last, unsigned int *_Dest,
    _Folded_alloc &_Al, _Scalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, *_First);
    return _Dest;
}

// The body is the older vector header's operator=, which these headers no
// longer contain.
vector<unsigned int, allocator<bool> >&
vector<unsigned int, allocator<bool> >::operator=(const vector &_Right)
{
    if (this != &_Right)
    {
        _Orphan_all();
        if (_Right.empty())
        {
            _Orphan_all();
            _Mylast = _Myfirst;
        }
        else if (_Right.size() <= size())
        {
            pointer _Ptr = _Move(_Right._Myfirst, _Right._Mylast, _Myfirst,
                _Ptr_cat(_Right._Myfirst, _Myfirst));
            _Mylast = _Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            pointer _Ptr = _Right._Myfirst + size();
            _Move(_Right._Myfirst, _Ptr, _Myfirst,
                _Ptr_cat(_Right._Myfirst, _Myfirst));
            _Mylast = _Uninit_copy(_Ptr, _Right._Mylast, _Mylast,
                (_Folded_alloc &)_Getal(), _Ptr_cat(_Ptr, _Mylast));
        }
        else
        {
            if (_Myfirst != pointer())
                __identifier("_imp_??3@YAXPAX@Z")(_Myfirst);
            if (_Buy(_Right.size()))
                _Mylast = _Uninit_copy(_Right._Myfirst, _Right._Mylast,
                    _Myfirst, (_Folded_alloc &)_Getal(), _Ptr_cat(_Right._Myfirst, _Myfirst));
        }
    }
    return *this;
}

}
