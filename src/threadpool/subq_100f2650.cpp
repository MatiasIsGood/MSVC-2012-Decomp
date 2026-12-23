// build: ltcg
// @ 0x100f2650 forced frame align pad
// std::vector<ThreadPool::Thread *, UTCPoolAllocator<48, ThreadPool::Thread *> >::_Reserve
// from threadpool.obj. The link specializes _Reserve for the constant 1 that push_back
// passes, and the identical _Xlen/_Grow_to COMDATs were folded in the original link:
// its calls carry the char and UTCPoolAllocator<8, unsigned int> instantiations' names.
#include "pool.h"
#include <vector>

namespace ThreadPool {
struct Thread;
}

typedef std::vector<ThreadPool::Thread *, UTCPoolAllocator<48, ThreadPool::Thread *> > Threads;
typedef std::vector<char, std::allocator<char> > Vc;
typedef std::vector<unsigned int, UTCPoolAllocator<8, unsigned int> > Vui;

// The original link kept vector<char>'s _Xlen as the name of the folded body, and the
// call stayed out of line.
template <> __declspec(noinline) void Vc::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}

struct XlenChar : Vc { void Xlen() { _Xlen(); } };
struct GrowUint : Vui { unsigned int GrowTo(unsigned int n) { return _Grow_to(n); } };

template <>
void Threads::_Reserve(unsigned int _Count)
{
    if (_Unused_capacity() < _Count)
        {
        if (max_size() - size() < _Count)
            ((XlenChar *)this)->Xlen();
        _Reallocate(((GrowUint *)this)->GrowTo(size() + _Count));
        }
}

ThreadPool::Thread *thread_sink;

void reserve_thread(Threads *v, ThreadPool::Thread *x)
{
    v->push_back(x);
    thread_sink = v->front();
}
