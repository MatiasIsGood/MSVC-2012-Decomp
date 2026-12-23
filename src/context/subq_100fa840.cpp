// build: ltcg
// HeapAllocate of the context's stream map: the map's tree base is 8 bytes, and its
// constructor stays an out-of-line call (dead allocator argument).
#include <new>

struct _iobuf;

void *p2malloc(unsigned);

namespace std {

template<class T> struct char_traits;
template<class T> struct less;
template<class K, class V> struct pair;

template<class C, class Traits, class Alloc> class basic_stringstream;

template<class _Ty, class _Alloc0>
struct _Tree_base_types {
    typedef _Alloc0 _Alloc;
};

template<bool _Al_has_storage, class _Alloc_types>
class _Tree_alloc {
public:
    typedef typename _Alloc_types::_Alloc _Alloc;
    __declspec(noinline) _Tree_alloc(const _Alloc & = _Alloc()) { _Myhead = (void *)1; }
    void *_Myhead;
    unsigned _Mysize;
};

template<class _Kty, class _Ty, class _Pr, class _Alloc>
class map : public _Tree_alloc<false, _Tree_base_types<pair<const _Kty, _Ty>, _Alloc> > {
public:
    map()
        : _Tree_alloc<false, _Tree_base_types<pair<const _Kty, _Ty>, _Alloc> >() {}
};

} // namespace std

template<int Pool, class T> class UTCPoolAllocator {};

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > DiagnosticStream;
typedef std::map<_iobuf *, DiagnosticStream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, DiagnosticStream> > > StreamMap;

template<class T> T *HeapAllocate()
{
    void *storage = p2malloc(sizeof(T));
    return storage ? new (storage) T() : 0;
}

// @ 0x100fa840 forced 0,1,3,2
template StreamMap *HeapAllocate<StreamMap>();
