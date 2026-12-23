// @ 0x1019dac0 exact
// std::find over std::vector<TypeSystem::TRP *> iterators from typeSysBuild.obj.
//
// The original keeps its call to std::_Find; the explicit specialization below is
// __declspec(noinline) so this file reproduces that call instead of the inlined loop.
#include <algorithm>
#include <vector>

namespace TypeSystem { class TRP; }

typedef std::_Vector_iterator<std::_Vector_val<std::_Simple_types<TypeSystem::TRP *> > > TRPIter;

template<>
__declspec(noinline) TypeSystem::TRP **std::_Find<TypeSystem::TRP **, TypeSystem::TRP *>(
    TypeSystem::TRP **_First, TypeSystem::TRP **_Last, TypeSystem::TRP * const &_Val)
    {   // find first matching _Val
    for (; _First != _Last; ++_First)
        if (*_First == _Val)
            break;
    return (_First);
    }

template TRPIter std::find<TRPIter, TypeSystem::TRP *>(TRPIter, TRPIter, TypeSystem::TRP * const &);
