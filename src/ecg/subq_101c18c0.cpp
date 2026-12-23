// build: ltcg
// @ 0x101c18c0 open 93% regalloc: _Root() address CSE, shrink-wrapped pops, tail this in [ebp-4]
// std::_Tree erase(const_iterator) for the call graph node/symbol set (ecg.obj).
// The original's xtree returns a const_iterator from erase, the shipped one returns
// iterator, so the tree is specialized here with the original's signature.
#include "pool.h"
#include <set>

struct tagCALLGRAPHNODE;
struct tagSYMBOL;
class CallGraphNodeSymbolPairLess
{
    bool operator()(const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &,
                    const std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> &) const;
};

typedef std::pair<tagCALLGRAPHNODE *, tagSYMBOL *> CallGraphNodeSymbolPair;
typedef UTCPoolAllocator<8, CallGraphNodeSymbolPair> CallGraphNodeSymbolAlloc;
typedef std::_Tset_traits<CallGraphNodeSymbolPair, CallGraphNodeSymbolPairLess,
                         CallGraphNodeSymbolAlloc, false> CallGraphNodeSymbolTraits;

namespace std
{
// Keep _Min/_Max out of line: the original calls them. The original object's
// COMDATs were folded into the unsigned long instantiation, so that name is used.
template <>
__declspec(noinline) _Tree_node<unsigned long, void *> *
    _Tree_val<_Tree_simple_types<unsigned long> >::_Min(
        _Tree_node<unsigned long, void *> *_Pnode)
{
    while (!_Isnil(_Left(_Pnode)))
        _Pnode = _Left(_Pnode);
    return (_Pnode);
}

template <>
__declspec(noinline) _Tree_node<unsigned long, void *> *
    _Tree_val<_Tree_simple_types<unsigned long> >::_Max(
        _Tree_node<unsigned long, void *> *_Pnode)
{
    while (!_Isnil(_Right(_Pnode)))
        _Pnode = _Right(_Pnode);
    return (_Pnode);
}

template <>
class _Tree<CallGraphNodeSymbolTraits>
    : public _Tree_val<_Tree_simple_types<CallGraphNodeSymbolPair> >
{
public:
    typedef _Tree<CallGraphNodeSymbolTraits> _Myt;
    typedef _Tree_val<_Tree_simple_types<CallGraphNodeSymbolPair> > _Mybase;
    typedef _Mybase::_Nodeptr _Nodeptr;
    typedef _Mybase::_Nodepref _Nodepref;
    typedef _Mybase::const_iterator const_iterator;
    typedef _Mybase::iterator iterator;

    _Nodeptr &_Root() const
    { // return root of nonmutable tree
        return (this->_Parent(this->_Myhead));
    }

    _Nodeptr &_Lmost() const
    { // return leftmost node in nonmutable tree
        return (this->_Left(this->_Myhead));
    }

    _Nodeptr &_Rmost() const
    { // return rightmost node in nonmutable tree
        return (this->_Right(this->_Myhead));
    }

    static _Nodeptr _Min(_Nodeptr _Pnode)
    { // the original object folded this COMDAT into the unsigned long one
        return reinterpret_cast<_Nodeptr>(
            _Tree_val<_Tree_simple_types<unsigned long> >::_Min(
                reinterpret_cast<_Tree_node<unsigned long, void *> *>(_Pnode)));
    }

    static _Nodeptr _Max(_Nodeptr _Pnode)
    { // the original object folded this COMDAT into the unsigned long one
        return reinterpret_cast<_Nodeptr>(
            _Tree_val<_Tree_simple_types<unsigned long> >::_Max(
                reinterpret_cast<_Tree_node<unsigned long, void *> *>(_Pnode)));
    }

    const_iterator erase(const_iterator _Where)
    { // erase element at _Where
        if (this->_Isnil(_Where._Mynode()))
            _Xout_of_range("invalid map/set<T> iterator");
        _Nodeptr _Erasednode = _Where._Mynode(); // node to erase
        ++_Where; // save successor iterator for return

        _Nodeptr _Fixnode; // the node to recolor as needed
        _Nodeptr _Fixnodeparent; // parent of _Fixnode (which may be nil)
        _Nodeptr _Pnode = _Erasednode;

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
                this->_Right(_Fixnodeparent) =
                    _Fixnode; // link down to right

            if (_Lmost() == _Erasednode)
                _Lmost() = this->_Isnil(_Fixnode)
                    ? _Fixnodeparent // smallest is parent of erased node
                    : this->_Min(_Fixnode); // smallest in relinked subtree

            if (_Rmost() == _Erasednode)
                _Rmost() = this->_Isnil(_Fixnode)
                    ? _Fixnodeparent // largest is parent of erased node
                    : this->_Max(_Fixnode); // largest in relinked subtree
        }
        else
        { // erased has two subtrees, _Pnode is successor to erased
            this->_Parent(this->_Left(_Erasednode)) =
                _Pnode; // link left up
            this->_Left(_Pnode) =
                this->_Left(_Erasednode); // link successor down

            if (_Pnode == this->_Right(_Erasednode))
                _Fixnodeparent = _Pnode; // successor is next to erased
            else
            { // successor further down, link in place of erased
                _Fixnodeparent =
                    this->_Parent(_Pnode); // parent is successor's
                if (!this->_Isnil(_Fixnode))
                    this->_Parent(_Fixnode) = _Fixnodeparent; // link fix up
                this->_Left(_Fixnodeparent) = _Fixnode; // link fix down
                this->_Right(_Pnode) =
                    this->_Right(_Erasednode); // link next down
                this->_Parent(this->_Right(_Erasednode)) =
                    _Pnode; // right up
            }

            if (_Root() == _Erasednode)
                _Root() = _Pnode; // link down from root
            else if (this->_Left(this->_Parent(_Erasednode)) == _Erasednode)
                this->_Left(this->_Parent(_Erasednode)) =
                    _Pnode; // link down to left
            else
                this->_Right(this->_Parent(_Erasednode)) =
                    _Pnode; // link down to right

            this->_Parent(_Pnode) =
                this->_Parent(_Erasednode); // link successor up
            swap(this->_Color(_Pnode),
                this->_Color(_Erasednode)); // recolor it
        }

        if (this->_Color(_Erasednode) == this->_Black)
        { // erasing black link, must recolor/rebalance tree
            for (; _Fixnode != _Root()
                && this->_Color(_Fixnode) == this->_Black;
                _Fixnodeparent = this->_Parent(_Fixnode))
                if (_Fixnode == this->_Left(_Fixnodeparent))
                { // fixup left subtree
                    _Pnode = this->_Right(_Fixnodeparent);
                    if (this->_Color(_Pnode) == this->_Red)
                    { // rotate red up from right subtree
                        this->_Color(_Pnode) = this->_Black;
                        this->_Color(_Fixnodeparent) = this->_Red;
                        _Lrotate(_Fixnodeparent);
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
                        if (this->_Color(this->_Right(_Pnode))
                            == this->_Black)
                        { // rotate red up from left sub-subtree
                            this->_Color(this->_Left(_Pnode)) = this->_Black;
                            this->_Color(_Pnode) = this->_Red;
                            _Rrotate(_Pnode);
                            _Pnode = this->_Right(_Fixnodeparent);
                        }

                        this->_Color(_Pnode) = this->_Color(_Fixnodeparent);
                        this->_Color(_Fixnodeparent) = this->_Black;
                        this->_Color(this->_Right(_Pnode)) = this->_Black;
                        _Lrotate(_Fixnodeparent);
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
                        _Rrotate(_Fixnodeparent);
                        _Pnode = this->_Left(_Fixnodeparent);
                    }

                    if (this->_Isnil(_Pnode))
                        _Fixnode = _Fixnodeparent; // shouldn't happen
                    else if (this->_Color(this->_Right(_Pnode)) ==
                        this->_Black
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
                            _Lrotate(_Pnode);
                            _Pnode = this->_Left(_Fixnodeparent);
                        }

                        this->_Color(_Pnode) = this->_Color(_Fixnodeparent);
                        this->_Color(_Fixnodeparent) = this->_Black;
                        this->_Color(this->_Left(_Pnode)) = this->_Black;
                        _Rrotate(_Fixnodeparent);
                        break; // tree now recolored/rebalanced
                    }
                }

            this->_Color(_Fixnode) = this->_Black; // stopping node is black
        }

        if (0 < this->_Mysize)
            --this->_Mysize;

        return (_Where); // return successor iterator
    }

protected:
    void _Lrotate(_Nodeptr _Wherenode)
    { // promote right node to root of subtree
        _Nodeptr _Pnode = this->_Right(_Wherenode);
        this->_Right(_Wherenode) = this->_Left(_Pnode);

        if (!this->_Isnil(this->_Left(_Pnode)))
            this->_Parent(this->_Left(_Pnode)) = _Wherenode;
        this->_Parent(_Pnode) = this->_Parent(_Wherenode);

        if (_Wherenode == _Root())
            _Root() = _Pnode;
        else if (_Wherenode == this->_Left(this->_Parent(_Wherenode)))
            this->_Left(this->_Parent(_Wherenode)) = _Pnode;
        else
            this->_Right(this->_Parent(_Wherenode)) = _Pnode;

        this->_Left(_Pnode) = _Wherenode;
        this->_Parent(_Wherenode) = _Pnode;
    }

    void _Rrotate(_Nodeptr _Wherenode)
    { // promote left node to root of subtree
        _Nodeptr _Pnode = this->_Left(_Wherenode);
        this->_Left(_Wherenode) = this->_Right(_Pnode);

        if (!this->_Isnil(this->_Right(_Pnode)))
            this->_Parent(this->_Right(_Pnode)) = _Wherenode;
        this->_Parent(_Pnode) = this->_Parent(_Wherenode);

        if (_Wherenode == _Root())
            _Root() = _Pnode;
        else if (_Wherenode == this->_Right(this->_Parent(_Wherenode)))
            this->_Right(this->_Parent(_Wherenode)) = _Pnode;
        else
            this->_Left(this->_Parent(_Wherenode)) = _Pnode;

        this->_Right(_Pnode) = _Wherenode;
        this->_Parent(_Wherenode) = _Pnode;
    }
};
} // namespace std

// odr-use so the erase member above is emitted
void probeErase(std::_Tree<CallGraphNodeSymbolTraits> &_Tree_,
    std::_Tree<CallGraphNodeSymbolTraits>::const_iterator _It)
{
    _Tree_.erase(_It);
}
