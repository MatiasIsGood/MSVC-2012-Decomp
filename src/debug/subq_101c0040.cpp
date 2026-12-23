// @ 0x101c0040 exact
// build: ltcg
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
//     UTCPoolAllocator<48, unsigned short> >::_Init from debug.obj.
// Hand-declared: the original's <sstream> is an older revision whose _Init takes a
// plain int state and uses the three-argument setp overload; its streambuf
// accessors are calls through the import table. Pool 48 allocates through
// p2malloc (0x101200c0). char_traits::copy is defined here so the LTCG link can
// pass its first arguments in registers, as the original does.
// (No standard header is included, so char_traits<unsigned short> is ours to declare.)
typedef unsigned int size_t;
typedef int ptrdiff_t;

void *__fastcall p2malloc(unsigned);

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)p2malloc(n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)p2malloc(n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}     // a pool is freed as a whole
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
};
template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

namespace std {

template <class _Elem, class _Traits>
class basic_streambuf {
public:
    virtual ~basic_streambuf();
protected:
    __declspec(dllimport) void setg(_Elem *, _Elem *, _Elem *);
    __declspec(dllimport) void setp(_Elem *, _Elem *, _Elem *);
    __declspec(dllimport) _Elem *gptr() const;
private:
    _Elem *_Gfirst;
    _Elem *_Pfirst;
    _Elem **_IGfirst;
    _Elem **_IPfirst;
    _Elem *_Gnext;
    _Elem *_Pnext;
    _Elem **_IGnext;
    _Elem **_IPnext;
    int _Gcount;
    int _Pcount;
    int *_IGcount;
    int *_IPcount;
    void *_Plocale;
};

template <class _Elem> struct char_traits;

template <> struct char_traits<unsigned short> {
    typedef unsigned short _Elem;
    static _Elem *__cdecl copy(_Elem *, const _Elem *, size_t);
};

template <class _Elem, class _Traits, class _Alloc>
class basic_string {
    void *_Pad[7];  // the real string is 0x1c bytes; never touched here
};

template <class _Elem, class _Traits, class _Alloc>
class basic_stringbuf : public basic_streambuf<_Elem, _Traits> {
protected:
    enum _Strstate {
        _Allocated = 1,
        _Constant = 2,
        _Noread = 4,
        _Atend = 16 };

    void _Init(const _Elem *, unsigned int, int);

    _Elem *_Seekhigh;   // 0x38
    int _Mystate;       // 0x3c

private:
    basic_string<_Elem, _Traits, _Alloc> _Mystr;
    _Alloc _Al;
};

unsigned short *char_traits<unsigned short>::copy(
    unsigned short *_First1, const unsigned short *_First2, size_t _Count)
{   // copy [_First2, _First2 + _Count) to [_First1, ...)
    for (size_t _Idx = 0; _Idx < _Count; ++_Idx)
        _First1[_Idx] = _First2[_Idx];
    return (_First1);
}

}

template <class _Elem, class _Traits, class _Alloc>
void std::basic_stringbuf<_Elem, _Traits, _Alloc>::_Init(
    const _Elem *_Ptr, unsigned int _Count, int _State)
{   // initialize buffer to [_Ptr, _Ptr + _Count), set state
    _Seekhigh = 0;
    _Mystate = _State;

    if (_Count != 0
        && (_Mystate & (_Noread | _Constant)) != (_Noread | _Constant))
    {   // finite buffer that can be read or written, set it up
        _Elem *_Pnew = _Al.allocate(_Count);
        _Traits::copy(_Pnew, _Ptr, _Count);
        _Seekhigh = _Pnew + _Count;

        if (!(_Mystate & _Noread))
            this->setg(_Pnew, _Pnew, _Pnew + _Count);
        if (!(_Mystate & _Constant))
        {   // setup write buffer, and maybe read buffer
            this->setp(_Pnew, (_Mystate & _Atend) ? _Pnew + _Count : _Pnew, _Pnew + _Count);
            if (this->gptr() == 0)
                this->setg(_Pnew, 0, _Pnew);
        }
        _Mystate |= _Allocated;
    }
}

template void std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> >::_Init(const unsigned short *, unsigned int, int);
