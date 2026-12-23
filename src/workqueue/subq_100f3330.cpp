// std::_Deque_alloc<false, std::_Deque_base_types<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> > >
// from workqueue.obj. Hand-declared scaffolding (as in queue.cpp): the original calls the
// DLL's _Container_base12::_Orphan_all through its import, then frees the proxy.

struct tagSYMBOL;

template <int Pool, class T> class UTCPoolAllocator;

namespace std {

struct _Container_base12 {
    void *_Myproxy;
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class Alloc> struct _Deque_base_types;

template <bool _Al_has_storage, class Types> class _Deque_alloc;

template <>
class _Deque_alloc<false, _Deque_base_types<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> > >
    : public _Container_base12 {
public:
    void _Free_proxy();
};

}

extern "C" __declspec(dllimport) void __cdecl free(void *);

// @ 0x100f3330 exact
void std::_Deque_alloc<false, std::_Deque_base_types<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> > >::_Free_proxy()
{
    _Orphan_all();
    free(_Myproxy);
    _Myproxy = 0;
}
