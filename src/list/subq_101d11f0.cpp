// build: ltcg
// std::_Tree<...>::erase(const_iterator) for the module/buffer map in list.obj:
// map<tagMOD *, set<LISTER_BUFFER *, ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *>>,
//     less<tagMOD *>, UTCPoolAllocator<8, pair<tagMOD *, set<...>>>>
// The original link folded identical helper bodies: _Min/_Max/_Rrotate carry the unsigned long
// set's name and _Lrotate the unsigned int map's (both also matched elsewhere).
#include <set>
#include <map>
#include "fleet/list_s050.h"

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;

namespace std {

typedef _Tmap_traits<tagMOD *, ListerSet, less<tagMOD *>,
    UTCPoolAllocator<8, pair<tagMOD *, ListerSet> >, false> _Lister_traits;
typedef pair<tagMOD *const, ListerSet> _Lister_value;
typedef _Tree_node<_Lister_value, void *> _Lister_node;
typedef _Tree_val<_Tree_simple_types<_Lister_value> > _Lister_val;
typedef _Tree<_Lister_traits> _Lister_tree;

typedef _Tmap_traits<unsigned int, long, less<unsigned int>,
    UTCPoolAllocator<8, pair<unsigned int, long> >, false> _Uint_traits;
typedef _Tree_node<pair<unsigned int const, long>, void *> _Uint_node;
typedef _Tree<_Uint_traits> _Uint_tree;

typedef _Tset_traits<unsigned long, less<unsigned long>,
    UTCPoolAllocator<4, unsigned long>, false> _KSet_traits;
typedef _Tree<_KSet_traits> _KSet_tree;
typedef _Tree_node<unsigned long, void *> _K_node;

// Kept out of line, under the folded names the original's calls use.
template <> __declspec(noinline) _K_node *
    _Tree_val<_Tree_simple_types<unsigned long> >::_Min(_K_node *_Pnode)
{
    while (!_Isnil(_Left(_Pnode)))
        _Pnode = _Left(_Pnode);
    return (_Pnode);
}

template <> __declspec(noinline) _K_node *
    _Tree_val<_Tree_simple_types<unsigned long> >::_Max(_K_node *_Pnode)
{
    while (!_Isnil(_Right(_Pnode)))
        _Pnode = _Right(_Pnode);
    return (_Pnode);
}

// The rotations are protected, so the folded instantiations are reached through derived
// helpers; the calls they make carry those names.
struct _Uint_access : _Uint_tree
{
    static void _RotateLeft(_Uint_tree *_Tree_, _Uint_node *_Pnode)
    {
        ((_Uint_access *)_Tree_)->_Lrotate(_Pnode);
    }
};

struct _KSet_access : _KSet_tree
{
    static void _RotateRight(_KSet_tree *_Tree_, _K_node *_Pnode)
    {
        ((_KSet_access *)_Tree_)->_Rrotate(_Pnode);
    }
};

template <>
_Lister_tree::iterator _Lister_tree::erase(_Lister_tree::const_iterator _Where)
{ // erase element at _Where
    if (this->_Isnil(_Where._Mynode()))
        _Xout_of_range("invalid map/set<T> iterator");
    _Lister_node *_Erasednode = _Where._Mynode(); // node to erase
    ++_Where; // save successor iterator for return

    _Lister_node *_Fixnode; // the node to recolor as needed
    _Lister_node *_Fixnodeparent; // parent of _Fixnode (which may be nil)
    _Lister_node *_Pnode = _Erasednode;

    if (this->_Isnil(this->_Left(_Pnode)))
        _Fixnode = this->_Right(_Pnode); // stitch up right subtree
    else if (this->_Isnil(this->_Right(_Pnode)))
        _Fixnode = this->_Left(_Pnode); // stitch up left subtree
    else
    { // two subtrees, must lift successor node to replace erased
        _Pnode = _Where._Mynode(); // _Pnode is successor node
        _Fixnode = this->_Right(_Pnode); // _Fixnode is only subtree
    }

    if (_Pnode == _Erasednode)
    { // at most one subtree, relink it
        _Fixnodeparent = this->_Parent(_Erasednode);
        if (!this->_Isnil(_Fixnode))
            this->_Parent(_Fixnode) = _Fixnodeparent; // link up

        if (_Root() == _Erasednode)
            _Root() = _Fixnode; // link down from root
        else if (this->_Left(_Fixnodeparent) == _Erasednode)
            this->_Left(_Fixnodeparent) = _Fixnode; // link down to left
        else
            this->_Right(_Fixnodeparent) = _Fixnode; // link down to right

        if (_Lmost() == _Erasednode)
            _Lmost() = this->_Isnil(_Fixnode)
                ? _Fixnodeparent // smallest is parent of erased node
                : (_Lister_node *)_Tree_val<_Tree_simple_types<unsigned long> >::_Min((_K_node *)_Fixnode); // smallest in relinked subtree

        if (_Rmost() == _Erasednode)
            _Rmost() = this->_Isnil(_Fixnode)
                ? _Fixnodeparent // largest is parent of erased node
                : (_Lister_node *)_Tree_val<_Tree_simple_types<unsigned long> >::_Max((_K_node *)_Fixnode); // largest in relinked subtree
    }
    else
    { // erased has two subtrees, _Pnode is successor to erased
        this->_Parent(this->_Left(_Erasednode)) = _Pnode; // link left up
        this->_Left(_Pnode) = this->_Left(_Erasednode); // link successor down

        if (_Pnode == this->_Right(_Erasednode))
            _Fixnodeparent = _Pnode; // successor is next to erased
        else
        { // successor further down, link in place of erased
            _Fixnodeparent = this->_Parent(_Pnode); // parent is successor's
            if (!this->_Isnil(_Fixnode))
                this->_Parent(_Fixnode) = _Fixnodeparent; // link fix up
            this->_Left(_Fixnodeparent) = _Fixnode; // link fix down
            this->_Right(_Pnode) = this->_Right(_Erasednode); // link next down
            this->_Parent(this->_Right(_Erasednode)) = _Pnode; // right up
        }

        if (_Root() == _Erasednode)
            _Root() = _Pnode; // link down from root
        else if (this->_Left(this->_Parent(_Erasednode)) == _Erasednode)
            this->_Left(this->_Parent(_Erasednode)) = _Pnode; // link down to left
        else
            this->_Right(this->_Parent(_Erasednode)) = _Pnode; // link down to right

        this->_Parent(_Pnode) = this->_Parent(_Erasednode); // link successor up
        std::swap(this->_Color(_Pnode), this->_Color(_Erasednode)); // recolor it
    }

    if (this->_Color(_Erasednode) == this->_Black)
    { // erasing black link, must recolor/rebalance tree
        for (; _Fixnode != _Root() && this->_Color(_Fixnode) == this->_Black;
            _Fixnodeparent = this->_Parent(_Fixnode))
            if (_Fixnode == this->_Left(_Fixnodeparent))
            { // fixup left subtree
                _Pnode = this->_Right(_Fixnodeparent);
                if (this->_Color(_Pnode) == this->_Red)
                { // rotate red up from right subtree
                    this->_Color(_Pnode) = this->_Black;
                    this->_Color(_Fixnodeparent) = this->_Red;
                    _Uint_access::_RotateLeft((_Uint_tree *)this, (_Uint_node *)_Fixnodeparent);
                    _Pnode = this->_Right(_Fixnodeparent);
                }

                if (this->_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent; // shouldn't happen
                else if (this->_Color(this->_Left(_Pnode)) == this->_Black
                    && this->_Color(this->_Right(_Pnode)) == this->_Black)
                { // redden right subtree with black children
                    this->_Color(_Pnode) = this->_Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                { // must rearrange right subtree
                    if (this->_Color(this->_Right(_Pnode)) == this->_Black)
                    { // rotate red up from left sub-subtree
                        this->_Color(this->_Left(_Pnode)) = this->_Black;
                        this->_Color(_Pnode) = this->_Red;
                        _KSet_access::_RotateRight((_KSet_tree *)this, (_K_node *)_Pnode);
                        _Pnode = this->_Right(_Fixnodeparent);
                    }

                    this->_Color(_Pnode) = this->_Color(_Fixnodeparent);
                    this->_Color(_Fixnodeparent) = this->_Black;
                    this->_Color(this->_Right(_Pnode)) = this->_Black;
                    _Uint_access::_RotateLeft((_Uint_tree *)this, (_Uint_node *)_Fixnodeparent);
                    break; // tree now recolored/rebalanced
                }
            }
            else
            { // fixup right subtree
                _Pnode = this->_Left(_Fixnodeparent);
                if (this->_Color(_Pnode) == this->_Red)
                { // rotate red up from left subtree
                    this->_Color(_Pnode) = this->_Black;
                    this->_Color(_Fixnodeparent) = this->_Red;
                    _KSet_access::_RotateRight((_KSet_tree *)this, (_K_node *)_Fixnodeparent);
                    _Pnode = this->_Left(_Fixnodeparent);
                }

                if (this->_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent; // shouldn't happen
                else if (this->_Color(this->_Right(_Pnode)) == this->_Black
                    && this->_Color(this->_Left(_Pnode)) == this->_Black)
                { // redden left subtree with black children
                    this->_Color(_Pnode) = this->_Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                { // must rearrange left subtree
                    if (this->_Color(this->_Left(_Pnode)) == this->_Black)
                    { // rotate red up from right sub-subtree
                        this->_Color(this->_Right(_Pnode)) = this->_Black;
                        this->_Color(_Pnode) = this->_Red;
                        _Uint_access::_RotateLeft((_Uint_tree *)this, (_Uint_node *)_Pnode);
                        _Pnode = this->_Left(_Fixnodeparent);
                    }

                    this->_Color(_Pnode) = this->_Color(_Fixnodeparent);
                    this->_Color(_Fixnodeparent) = this->_Black;
                    this->_Color(this->_Left(_Pnode)) = this->_Black;
                    _KSet_access::_RotateRight((_KSet_tree *)this, (_K_node *)_Fixnodeparent);
                    break; // tree now recolored/rebalanced
                }
            }

        this->_Color(_Fixnode) = this->_Black; // stopping node is black
    }

    this->_Getal().destroy(addressof(this->_Myval(_Erasednode))); // delete erased node
    this->_Getal().deallocate(_Erasednode, 1); // pool memory: nothing to free

    if (0 < this->_Mysize)
        --this->_Mysize;

    return (iterator(_Where._Ptr, this)); // return successor iterator
}

} // namespace std

template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;

// @ 0x101d11f0 exact
