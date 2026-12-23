// build: ltcg
// Library vector member from node.obj: std::vector<tagILTREE *, UTCPoolAllocator<28, tagILTREE *> >::_Reserve.
// The link specializes _Reserve for the constant 1 that push_back passes, and the
// identical _Xlen/_Grow_to COMDATs were folded in the original link: its calls carry
// the char and unsigned int instantiations' names.
#include <vector>
#include "pool.h"

struct tagILTREE;
typedef std::vector<tagILTREE *, UTCPoolAllocator<28, tagILTREE *> > Vtn;
typedef std::vector<char, std::allocator<char> > Vc;
typedef std::vector<unsigned long, std::allocator<unsigned long> > Vui;

namespace std {
// The original keeps _Xlen out of line.
template<> __declspec(noreturn, noinline) void Vc::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}
}

struct XlenChar : Vc { void Xlen() { _Xlen(); } };
struct GrowUint : Vui { unsigned long GrowTo(unsigned int n) { return _Grow_to(n); } };

// @ 0x101d7ae0 forced 0,1,2,3,4; frame align pad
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

template void Vtn::push_back(tagILTREE *const &);
