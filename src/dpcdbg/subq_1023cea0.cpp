// @ 0x1023cea0 open 97%
// build: ltcg
// std::_Tree::_Insert_nohint for the multimap of tagSYM* to tagSYMBOL* (dpcdbg.obj),
// the LTCG specialisation for _Leftish == false. The std pieces are declared by hand
// so that the calls keep the original's ICF-folded names: the comparator is
// less<unsigned int> and _Insert_at is the one of the std::map<unsigned int, long>
// tree, which shares the multimap's code in the original link.

struct tagSYM;
struct tagSYMBOL;

template<int Pool, class T> class UTCPoolAllocator;

namespace std {

template<class _Ty1, class _Ty2> struct pair {
    _Ty1 first;
    _Ty2 second;
};

template<class _Ty> struct less {
    bool operator()(const _Ty &, const _Ty &) const;
};

template<class _Vt> struct _Tree_simple_types {
    typedef _Vt value_type;
};

template<class _Ty> class _Tree_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef void *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;
};

template<class _Mytree> class _Tree_const_iterator {
public:
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    _Tree_const_iterator() : _Ptr(0) {}
    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *) : _Ptr(_Pnode) {}
    _Nodeptr _Ptr;
};

template<class _Mytree> class _Tree_iterator : public _Tree_const_iterator<_Mytree> {
public:
    _Tree_iterator() {}
    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Tree_const_iterator<_Mytree>(_Pnode, _Plist) {}
};

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef _Pr key_compare;
    typedef pair<const _Kty, _Ty> value_type;
    enum { _Multi = _Mfl };
    static const _Kty &_Kfn(const value_type &_Val) { return _Val.first; }
};

template<class _Value, class _Voidptr> struct _Tree_node {
    typedef _Tree_node<_Value, _Voidptr> *_Nodeptr;
    _Nodeptr _Left;
    _Nodeptr _Parent;
    _Nodeptr _Right;
    char _Color;
    char _Isnil;
    _Value _Myval;
};

template<class _Traits> class _Tree
    : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef _Tree<_Traits> _Myt;
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::key_compare key_compare;
    typedef typename _Traits::value_type value_type;
    typedef _Tree_node<value_type, void *> *_Nodeptr;
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<value_type> > > iterator;

    template<class _Traits2> friend class _Tree;

    key_compare _Getcomp() const { return key_compare(); }
    _Nodeptr _Root() const { return ((_Nodeptr)_Myhead)->_Parent; }
    _Nodeptr _Left(_Nodeptr _Pnode) const { return _Pnode->_Left; }
    _Nodeptr _Right(_Nodeptr _Pnode) const { return _Pnode->_Right; }
    const key_type &_Key(_Nodeptr _Pnode) const { return _Traits::_Kfn(_Pnode->_Myval); }
    bool _Isnil(_Nodeptr _Pnode) const { return _Pnode->_Isnil != 0; }

protected:
    template<class _Valty, class _Nodety>
    iterator _Insert_at(bool, _Nodeptr, _Valty &&, _Nodety);

    template<class _Valty, class _Nodety>
    pair<iterator, bool> _Insert_nohint(bool, _Valty &&, _Nodety);
};

} // namespace std

typedef std::_Tree<std::_Tmap_traits<tagSYM *, tagSYMBOL *, std::less<tagSYM *>,
    UTCPoolAllocator<0, std::pair<tagSYM *, tagSYMBOL *> >, true> > TagSymTree;
typedef std::_Tree_node<std::pair<tagSYM * const, tagSYMBOL *>, void *> TagSymNode;
typedef std::_Tree<std::_Tmap_traits<unsigned int, long, std::less<unsigned int>,
    UTCPoolAllocator<8, std::pair<unsigned int, long> >, false> > SymTagTree;
typedef std::_Tree_node<std::pair<const unsigned int, long>, void *> SymTagNode;

namespace std {

// The comparator stays a call in the original; its body is known to the LTCG
// build, so c2 does not materialise the empty temporary for it.
__declspec(noinline) bool less<unsigned int>::operator()(
    const unsigned int &_Left, const unsigned int &_Right) const
{
    return _Left < _Right;
}

template<class _Traits>
template<class _Valty, class _Nodety>
pair<typename _Tree<_Traits>::iterator, bool>
_Tree<_Traits>::_Insert_nohint(bool _Leftish, _Valty &&_Val, _Nodety _Newnode)
{
    _Nodeptr _Trynode = _Root();
    _Nodeptr _Wherenode = (_Nodeptr)this->_Myhead;
    bool _Addleft = true;
    while (!_Isnil(_Trynode)) {
        _Wherenode = _Trynode;
        _Addleft = less<unsigned int>()(
            *(const unsigned int *)&_Traits::_Kfn(_Val),
            *(const unsigned int *)&_Key(_Trynode));
        _Trynode = _Addleft ? _Left(_Trynode) : _Right(_Trynode);
    }
    pair<iterator, bool> _Res;
    _Res.first = (iterator &)((SymTagTree *)this)->_Insert_at(
        _Addleft, (SymTagNode *)_Wherenode,
        *(pair<const unsigned int, long> *)&_Val, (SymTagNode *)_Newnode);
    _Res.second = true;
    return _Res;
}

} // namespace std

template std::pair<TagSymTree::iterator, bool>
TagSymTree::_Insert_nohint<TagSymTree::value_type &, TagSymNode *>(
    bool, TagSymTree::value_type &, TagSymNode *);
