// @ 0x10190330 forced 0,2/1
// std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> >::_Tidy,
// ICF-folded with vector<DebugInfoClasses::DebugSInlinedLines *, UTCPoolAllocator<8, ...> >::_Tidy.
// Hand-declared: the original calls an imported _Container_base0::_Orphan_all, which the
// VC11 headers do not produce at _ITERATOR_DEBUG_LEVEL 0.

namespace std {

class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};

template<class T, class A> class vector : public _Container_base0 {
public:
    typedef T value_type;
    typedef A allocator_type;
    typedef unsigned int size_type;
protected:
    void _Tidy();
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    A _Alval;
};

}

#include "pool.h"
namespace TypeSystem { struct Vftable; }

template<class T, class A> void std::vector<T, A>::_Tidy()
{
    if (this->_Myfirst != 0)
    {
        this->_Orphan_all();
        this->_Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
        this->_Myfirst = 0;
        this->_Mylast = 0;
        this->_Myend = 0;
    }
}

template class std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> >;
