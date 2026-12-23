// build: ltcg /Zc:wchar_t- /EHs-c-
// @ 0x101bfa50 exact
// std::basic_stringbuf ctor from debug.obj. The class is declared here instead of
// included so that _Init and _Getstate stay out-of-line calls, as in the original.
#include <streambuf>
#include "pool.h"

namespace std {

template <class _Elem, class _Traits, class _Alloc>
class basic_stringbuf : public basic_streambuf<_Elem, _Traits> {
public:
    typedef basic_stringbuf<_Elem, _Traits, _Alloc> _Myt;

    explicit basic_stringbuf(ios_base::openmode _Mode = ios_base::in | ios_base::out);

private:
    enum
        {   // constants for bits in stream state
        _Allocated = 1, _Constant = 2, _Noread = 4, _Append = 8, _Atend = 16};
    typedef int _Strstate;

    _Strstate _Getstate(ios_base::openmode _Mode);

protected:
    void _Init(const _Elem *_Ptr, size_t _Count, _Strstate _State);

private:
    _Elem *_Seekhigh;   // +0x38
    _Strstate _Mystate; // +0x3c
    _Alloc _Al;
};

template <class _Elem, class _Traits, class _Alloc>
basic_stringbuf<_Elem, _Traits, _Alloc>::basic_stringbuf(ios_base::openmode _Mode)
{   // construct empty character buffer from mode
    _Init(0, 0, _Getstate(_Mode));
}

template class std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> >;

template <class _Elem, class _Traits, class _Alloc>
typename basic_stringbuf<_Elem, _Traits, _Alloc>::_Strstate
basic_stringbuf<_Elem, _Traits, _Alloc>::_Getstate(ios_base::openmode _Mode)
{   // convert open mode to stream state bits
    _Strstate _State = (_Strstate)0;
    if (!(_Mode & ios_base::in))
        _State |= _Noread;
    if (!(_Mode & ios_base::out))
        _State |= _Constant;
    if (_Mode & ios_base::app)
        _State |= _Append;
    if (_Mode & ios_base::ate)
        _State |= _Atend;
    return (_State);
}

} // namespace std
