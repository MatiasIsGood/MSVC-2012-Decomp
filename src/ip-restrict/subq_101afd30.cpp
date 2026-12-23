// build: ltcg
// @ 0x101afd30 forced frame align pad
// std::vector<GlobalSideEffectNode *, UTCPoolAllocator<45, GlobalSideEffectNode *> >::_Reserve
// from ip-restrict.obj. The link specializes _Reserve for the constant 1 that push_back passes,
// and the identical _Xlen/_Grow_to COMDATs were folded in the original link: its calls
// carry the char and UTCPoolAllocator<8, unsigned int> instantiations' names.
#include "pool.h"
#include <vector>

namespace InterProceduralRestrictAnalysis {
class GlobalSideEffectNode;
}

typedef std::vector<InterProceduralRestrictAnalysis::GlobalSideEffectNode *,
    UTCPoolAllocator<45, InterProceduralRestrictAnalysis::GlobalSideEffectNode *> > Nodes;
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
void Nodes::_Reserve(unsigned int _Count)
{
    if (_Unused_capacity() < _Count)
        {
        if (max_size() - size() < _Count)
            ((XlenChar *)this)->Xlen();
        _Reallocate(((GrowUint *)this)->GrowTo(size() + _Count));
        }
}

InterProceduralRestrictAnalysis::GlobalSideEffectNode *node_sink;

void reserve_node(Nodes *v, InterProceduralRestrictAnalysis::GlobalSideEffectNode *x)
{
    v->push_back(x);
    node_sink = v->front();
}
