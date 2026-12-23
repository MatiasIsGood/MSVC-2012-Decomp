// build: ltcg
// @ 0x10192510 forced frame align pad
// std::vector<tagRICHTYPE *, UTCPoolAllocator<34, tagRICHTYPE *> >::_Reserve(unsigned int)
// from ecg.obj. The link specializes _Reserve for the constant 1 that push_back passes,
// and the identical _Xlen/_Grow_to COMDATs were folded in the original link: its calls
// carry the char and UTCPoolAllocator<4, unsigned long> instantiations' names.
#include "pool.h"
#include <vector>

struct tagRICHTYPE;
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<34, tagRICHTYPE *> > Vtn;
typedef std::vector<char, std::allocator<char> > Vc;
typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > Vui;

// The original link kept vector<char>'s _Xlen as the name of the folded body, and the
// call stayed out of line.
template <> __declspec(noinline) void Vc::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}

struct XlenChar : Vc { void Xlen() { _Xlen(); } };
struct GrowUint : Vui { unsigned long GrowTo(unsigned int n) { return _Grow_to(n); } };

template <>
void Vtn::_Reserve(unsigned int _Count)
{
    if (_Unused_capacity() < _Count)
        {
        if (max_size() - size() < _Count)
            ((XlenChar *)this)->Xlen();
        _Reallocate(((GrowUint *)this)->GrowTo(size() + _Count));
        }
}

template void Vtn::push_back(tagRICHTYPE *const &);
