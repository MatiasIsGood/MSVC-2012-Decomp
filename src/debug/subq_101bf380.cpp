// @ 0x101bf380 exact
// build: ltcg /EHs-c-
// std::pair<_iobuf *, Stream> forwarding ctor from debug.obj. The std classes are
// declared here by hand (as in subq_101bf5f0.cpp) so the stream's move ctor stays an
// out-of-line call. The third parameter is the enable_if<..., void>::type ** tag of
// the VC11 pair ctor, which mangles as void **. Stream has a virtual base (basic_ios
// is one in the real STL), so its ctor takes the hidden vbase flag: the original
// passes it as `push ecx` (a known non-zero value, 1 byte cheaper than `push 1`).

struct _iobuf;

template<int Pool, class T> class UTCPoolAllocator;

namespace std {

template<class _Elem> struct char_traits;

template<class _Elem, class _Traits, class _Alloc> class _Stream_base {
public:
    int _state;
    _Stream_base() {}
    _Stream_base(_Stream_base &&) {}
};

template<class _Elem, class _Traits, class _Alloc>
class __declspec(align(8)) basic_stringstream
    : virtual public _Stream_base<_Elem, _Traits, _Alloc> {
public:
    basic_stringstream() {}
    basic_stringstream(const basic_stringstream &) {}
    __declspec(noinline) basic_stringstream(basic_stringstream &&);
};

int g_stream_move_count;

template<class _Elem, class _Traits, class _Alloc>
__declspec(noinline) basic_stringstream<_Elem, _Traits, _Alloc>::
    basic_stringstream(basic_stringstream &&_Right)
    : _Stream_base<_Elem, _Traits, _Alloc>(
        static_cast<_Stream_base<_Elem, _Traits, _Alloc> &&>(_Right))
{
    g_stream_move_count += _Right._state;
}

template<class _Ty1, class _Ty2> struct pair {
    _Ty1 first;
    _Ty2 second;
    template<class _Other1, class _Other2>
    __declspec(noinline) pair(_Other1 &&_Val1, _Other2 &&_Val2, void ** = 0)
        : first(_Val1), second(static_cast<_Other2 &&>(_Val2))
    {
    }
};

}

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;

void force_pair_ctor(_iobuf *const &_Val1, Stream &&_Val2)
{
    std::pair<_iobuf *, Stream> _Pair(_Val1, static_cast<Stream &&>(_Val2));
}
