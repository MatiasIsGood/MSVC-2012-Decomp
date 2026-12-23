// @ 0x1023c8e0 forced 0,2,1,3
// std::_Distance2<_Tree_iterator<...>, unsigned int> from dpcdbg.obj.
// The tree iterator pieces are declared here as the original uses them: both operator++ wrappers
// inline down to _Tree_unchecked_const_iterator::operator++, which stays a call, and so does
// operator!=.
#include <utility>

struct tagSYM;
struct tagSYMBOL;

namespace std {
struct bidirectional_iterator_tag {};
struct _Iterator_base0 {};
template<class T> struct _Tree_simple_types;
template<class T> class _Tree_val;

template<class _Mytree, class _Base = _Iterator_base0>
class _Tree_unchecked_const_iterator {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    _Myiter &operator++();                  // the original keeps this call
};

template<class _Scary_val>
class _Tree_const_iterator : public _Tree_unchecked_const_iterator<_Scary_val> {
public:
    typedef _Tree_const_iterator<_Scary_val> _Myiter;
    bool operator!=(const _Myiter &) const;  // the original keeps this call
    _Myiter &operator++() { ++(*(_Tree_unchecked_const_iterator<_Scary_val> *)this); return *this; }
};

template<class _Scary_val>
class _Tree_iterator : public _Tree_const_iterator<_Scary_val> {
public:
    typedef _Tree_iterator<_Scary_val> _Myiter;
    _Myiter &operator++() { ++(*(_Tree_const_iterator<_Scary_val> *)this); return *this; }
};

template<class _Iter, class _Diff>
void _Distance2(_Iter _First, _Iter _Last, _Diff &_Count, bidirectional_iterator_tag) {
    for (; _First != _Last; ++_First)
        ++_Count;
}
}

typedef std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<tagSYM *const, tagSYMBOL *> > > > SymIter;

template void std::_Distance2<SymIter, unsigned int>(SymIter, SymIter, unsigned int &, std::bidirectional_iterator_tag);
