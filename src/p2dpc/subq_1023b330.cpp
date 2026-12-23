// @ 0x1023b330 forced conv ??R?$less@I@std@@QBE_NABI0@Z dead=0
// std::_Tree<...>::find from p2dpc.obj.
// Hand-declared scaffolding: only what find touches, with the layout the
// original shows (_Myhead at +0, the pair's first at node +0x10).

namespace std {

template<class _Ty1, class _Ty2> struct pair {
    _Ty1 first;
    _Ty2 second;
};

template<class T> struct less {
    bool operator()(const T &, const T &) const;
};

template<class T> __declspec(noinline) bool less<T>::operator()(const T &_Left, const T &_Right) const
{ return _Left < _Right; }

struct _Iterator_base0 { };

template<class Value> struct _Tree_simple_types { typedef Value value_type; };

template<class Value, class Alloc> struct _Tree_node {
    _Tree_node *_Left, *_Parent, *_Right;
    unsigned _Color;
    Value _Myval;
};

template<class Traits> class _Tree_val {
public:
    typedef _Tree_node<typename Traits::value_type, void *> Node;
};

template<class Val> class _Tree_const_iterator {
public:
    typename Val::Node *_Ptr;
    bool operator==(const _Tree_const_iterator &) const;
};

template<class Val> __declspec(noinline) bool _Tree_const_iterator<Val>::operator==(const _Tree_const_iterator &_Right) const
{ return _Ptr == _Right._Ptr; }

template<class Val> class _Tree_iterator : public _Tree_const_iterator<Val> {
public:
    _Tree_iterator() { }
    _Tree_iterator(typename Val::Node *_P) { this->_Ptr = _P; }
};

template<class K, class V, class Pr, class Alloc, bool M> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, V> value_type;
};

template<class Traits> class _Tree {
public:
    typedef _Tree_val<_Tree_simple_types<typename Traits::value_type> > _Myval;
    typedef _Tree_iterator<_Myval> iterator;
    iterator find(const typename Traits::key_type &);
    iterator end() { return iterator(_Myhead); }
protected:
    _Tree_node<typename Traits::value_type, void *> *_Lbound(const typename Traits::key_type &);
    _Tree_node<typename Traits::value_type, void *> *_Myhead;
};

}

template<int Pool, class T> class UTCPoolAllocator;

typedef std::_Tree<std::_Tmap_traits<unsigned int, long, std::less<unsigned int>,
    UTCPoolAllocator<8, std::pair<unsigned int, long> > , false> > Tree;

Tree::iterator Tree::find(const unsigned int &_Keyval)
{	// find an element in mutable sequence that matches _Keyval
    iterator _Where = _Lbound(_Keyval);
    return _Where == end() || std::less<unsigned int>()(_Keyval, _Where._Ptr->_Myval.first)
        ? end() : _Where;
}
