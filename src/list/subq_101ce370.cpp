// @ 0x101ce370 exact
// _Tree_unchecked_const_iterator preincrement from list.obj.
// Hand-declared std pieces (as in src/p2dpc/assign_ops.cpp); the body is
// _Tree_unchecked_const_iterator::operator++ as in the VC11 <xtree>.
class LISTER_BUFFER;

namespace std {
struct _Iterator_base0 { };

template<class _Value_type> struct _Tree_simple_types {
    typedef _Value_type value_type;
};

template<class _Value_type, class _Voidptr> struct _Tree_node {
    _Tree_node *_Left, *_Parent, *_Right;
    char _Color;
    bool _Isnil;
    _Value_type _Myval;
};

template<class _Traits> class _Tree_val {
public:
    typedef typename _Traits::value_type value_type;
    typedef _Tree_node<value_type, void *> *_Nodeptr;

    static bool _Isnil(_Nodeptr _Pnode) { return _Pnode->_Isnil; }
    static _Nodeptr _Parent(_Nodeptr _Pnode) { return _Pnode->_Parent; }
    static _Nodeptr _Right(_Nodeptr _Pnode) { return _Pnode->_Right; }
};

// Every _Min instantiation is the same code and the linker kept one copy, so
// the only surviving public name is the unsigned long one; list.obj's
// preincrement was emitted against it. Declared here with that exact name so
// the call in the body below reproduces the original.
template<> class _Tree_val<_Tree_simple_types<unsigned long> > {
public:
    static _Tree_node<unsigned long, void *> *_Min(_Tree_node<unsigned long, void *> *_Pnode);
};

template<class _Mytree, class _Base = _Iterator_base0>
class _Tree_unchecked_const_iterator : public _Base {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Nodeptr _Ptr;
    _Myiter &operator++();
};
}

template<class _Mytree, class _Base>
std::_Tree_unchecked_const_iterator<_Mytree, _Base> &
std::_Tree_unchecked_const_iterator<_Mytree, _Base>::operator++()
{
    if (_Mytree::_Isnil(_Ptr))
        ;   // end() shouldn't be incremented, don't move
    else if (!_Mytree::_Isnil(_Mytree::_Right(_Ptr)))
        _Ptr = reinterpret_cast<_Nodeptr>(
            std::_Tree_val<std::_Tree_simple_types<unsigned long> >::_Min(
                reinterpret_cast<std::_Tree_node<unsigned long, void *> *>(
                    _Mytree::_Right(_Ptr))));
    else {
        _Nodeptr _Pnode;
        while (!_Mytree::_Isnil(_Pnode = _Mytree::_Parent(_Ptr))
            && _Ptr == _Mytree::_Right(_Pnode))
            _Ptr = _Pnode;
        _Ptr = _Pnode;
    }
    return *this;
}

template class std::_Tree_unchecked_const_iterator<
    std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> >, std::_Iterator_base0>;
