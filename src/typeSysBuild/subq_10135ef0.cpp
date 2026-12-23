// @ 0x10135ef0 forced 0,4,1/2,3
// std::_Fill<std::_List_unchecked_iterator<...> *, std::_List_unchecked_iterator<...> >
// from typeSysBuild.obj, for the list inside an unordered_map<unsigned int, tagRICHTYPE *>.
// Hand-declared: only the names and the 4-byte iterator layout matter; nothing here runs.

#include <utility>

namespace std {

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
    };

template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef void *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned int _Mysize;
    };

template<class _Mylist> class _List_unchecked_iterator {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _Nodeptr _Ptr;                              // pointer to node
    };

template<class _FwdIt, class _Ty> void _Fill(_FwdIt _First, _FwdIt _Last, const _Ty &_Val)
    {   // copy _Val through [_First, _Last)
    for (; _First != _Last; ++_First)
        *_First = _Val;
    }

} // namespace std

struct tagRICHTYPE;
typedef std::_List_unchecked_iterator<
    std::_List_val<std::_List_simple_types<std::pair<unsigned int const, tagRICHTYPE *> > > >
    TypeIter;

template void std::_Fill<TypeIter *, TypeIter>(TypeIter *, TypeIter *, TypeIter const &);
