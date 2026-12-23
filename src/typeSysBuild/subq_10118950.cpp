// build: ltcg
// @ 0x10118950 forced frame align pad
// std::vector<TypeSystem::VftableSlot *, UTCPoolAllocator<34, TypeSystem::VftableSlot *> >::_Reserve(unsigned int)
// from typeSysBuild.obj. The link specializes _Reserve for the constant 1 that push_back passes,
// and the identical _Xlen/_Grow_to COMDATs were folded in the original link: its calls
// carry the char and UTCPoolAllocator<4, unsigned long> instantiations' names.
#include "pool.h"
#include <vector>

namespace TypeSystem {
struct VftableSlot;
}

typedef std::vector<TypeSystem::VftableSlot *, UTCPoolAllocator<34, TypeSystem::VftableSlot *> > Vvs;
typedef std::vector<char, std::allocator<char> > Vc;
typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > Vul;

// The original link kept vector<char>'s _Xlen as the name of the folded body, and the
// call stayed out of line.
template <> __declspec(noinline) void Vc::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}

struct XlenChar : Vc { void Xlen() { _Xlen(); } };
struct GrowUlong : Vul { unsigned long GrowTo(unsigned int n) { return _Grow_to(n); } };

template <>
void Vvs::_Reserve(unsigned int _Count)
{
    if (_Unused_capacity() < _Count)
        {
        if (max_size() - size() < _Count)
            ((XlenChar *)this)->Xlen();
        _Reallocate(((GrowUlong *)this)->GrowTo(size() + _Count));
        }
}

template void Vvs::push_back(TypeSystem::VftableSlot *const &);
