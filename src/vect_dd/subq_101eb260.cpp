// build: ltcg /EHs-c-
// @ 0x101eb260 open 87% regalloc: _Leftish init is `and [ebp-4],0` (orig `xor edi,edi` kept in a register), esi/edi roles differ and _Insert_at tails are duplicated instead of shared; block order also differs
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <functional>
#include <utility>
#include <xutility>

struct tagDDSortedReferences;

namespace std {

template<class _Ty>
struct less;

template<class _Value_type, class _Voidptr>
struct _Tree_node
{
    _Voidptr _Left;
    _Voidptr _Parent;
    _Voidptr _Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
private:
    _Tree_node &operator=(const _Tree_node &);
};

template<class _Value_type>
struct _Tree_node<_Value_type, void *>
{
    typedef _Tree_node<_Value_type, void *> *_Nodeptr;
    _Nodeptr _Left;
    _Nodeptr _Parent;
    _Nodeptr _Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
private:
    _Tree_node &operator=(const _Tree_node &);
};

template<class _Ty>
struct _Tree_simple_types
{
    typedef _Tree_node<_Ty, void *> _Node;
    typedef _Node *_Nodeptr;
    typedef _Ty value_type;
    typedef unsigned int size_type;
    typedef int difference_type;
    typedef _Ty *pointer;
    typedef const _Ty *const_pointer;
    typedef _Ty &reference;
    typedef const _Ty &const_reference;
};

template<class _Val_types>
class _Tree_val
{
public:
    typedef _Tree_val<_Val_types> _Myt;
    typedef typename _Val_types::_Node _Node;
    typedef typename _Val_types::_Nodeptr _Nodeptr;
    typedef _Nodeptr &_Nodepref;
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::size_type size_type;
    typedef typename _Val_types::difference_type difference_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::const_pointer const_pointer;
    typedef typename _Val_types::reference reference;
    typedef typename _Val_types::const_reference const_reference;

    enum { _Red, _Black };

    static char &_Color(_Nodeptr _Pnode) { return ((char &)_Pnode->_Color); }
    static char &_Isnil(_Nodeptr _Pnode) { return ((char &)_Pnode->_Isnil); }
    static _Nodepref _Left(_Nodeptr _Pnode) { return ((_Nodepref)_Pnode->_Left); }
    static _Nodepref _Parent(_Nodeptr _Pnode) { return ((_Nodepref)_Pnode->_Parent); }
    static _Nodepref _Right(_Nodeptr _Pnode) { return ((_Nodepref)_Pnode->_Right); }
    static reference _Myval(_Nodeptr _Pnode) { return ((reference)_Pnode->_Myval); }

    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return (_Pnode);
    }

    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return (_Pnode);
    }

    _Nodeptr _Lmost() { return (_Left(_Myhead)); }
    _Nodeptr _Rmost() { return (_Right(_Myhead)); }

    _Nodeptr _Myhead;
    size_type _Mysize;
};

template<class _Mytree, class _Base = _Iterator_base0>
class _Tree_unchecked_const_iterator
    : public _Iterator012<bidirectional_iterator_tag,
        typename _Mytree::value_type, typename _Mytree::difference_type,
        typename _Mytree::const_pointer, typename _Mytree::const_reference, _Base>
{
public:
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    typedef bidirectional_iterator_tag iterator_category;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    typedef typename _Mytree::value_type value_type;
    typedef typename _Mytree::difference_type difference_type;
    typedef typename _Mytree::const_pointer pointer;
    typedef typename _Mytree::const_reference reference;

    _Tree_unchecked_const_iterator()
        : _Ptr(0)
    {
    }

    _Tree_unchecked_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        : _Ptr(_Pnode)
    {
    }

    reference operator*() const { return (_Mytree::_Myval(_Ptr)); }

    _Myiter &operator++();
    _Myiter operator++(int);
    _Myiter &operator--();
    _Myiter operator--(int);
    bool operator==(const _Myiter &_Right) const;
    bool operator!=(const _Myiter &_Right) const;

    _Nodeptr _Mynode() const { return (_Ptr); }

    _Nodeptr _Ptr;
};

template<class _Mytree>
class _Tree_unchecked_iterator
    : public _Tree_unchecked_const_iterator<_Mytree>
{
public:
    typedef _Tree_unchecked_iterator<_Mytree> _Myiter;
    typedef _Tree_unchecked_const_iterator<_Mytree> _Mybase;
    typedef bidirectional_iterator_tag iterator_category;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    typedef typename _Mytree::value_type value_type;
    typedef typename _Mytree::difference_type difference_type;
    typedef typename _Mytree::pointer pointer;
    typedef typename _Mytree::reference reference;

    _Tree_unchecked_iterator()
    {
    }

    _Tree_unchecked_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist)
    {
    }

    reference operator*() const { return ((reference)**(_Mybase *)this); }
    _Myiter &operator++() { ++(*(_Mybase *)this); return (*this); }
    _Myiter &operator--() { --(*(_Mybase *)this); return (*this); }
};

template<class _Mytree>
class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<_Mytree, _Iterator_base>
{
public:
    typedef _Tree_const_iterator<_Mytree> _Myiter;
    typedef _Tree_unchecked_const_iterator<_Mytree, _Iterator_base> _Mybase;
    typedef bidirectional_iterator_tag iterator_category;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    typedef typename _Mytree::value_type value_type;
    typedef typename _Mytree::difference_type difference_type;
    typedef typename _Mytree::const_pointer pointer;
    typedef typename _Mytree::const_reference reference;

    _Tree_const_iterator()
        : _Mybase()
    {
    }

    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist)
    {
    }

    typedef _Tree_unchecked_const_iterator<_Mytree> _Unchecked_type;

    reference operator*() const { return (_Mytree::_Myval(this->_Ptr)); }

    _Myiter &operator++()
    {
        ++(*(_Mybase *)this);
        return (*this);
    }

    _Myiter &operator--()
    {
        --(*(_Mybase *)this);
        return (*this);
    }
};

template<class _Mytree>
class _Tree_iterator
    : public _Tree_unchecked_iterator<_Mytree>
{
public:
    typedef _Tree_iterator<_Mytree> _Myiter;
    typedef _Tree_unchecked_iterator<_Mytree> _Mybase;
    typedef bidirectional_iterator_tag iterator_category;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    typedef typename _Mytree::value_type value_type;
    typedef typename _Mytree::difference_type difference_type;
    typedef typename _Mytree::pointer pointer;
    typedef typename _Mytree::reference reference;

    _Tree_iterator()
    {
    }

    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist)
    {
    }

    reference operator*() const { return ((reference)**(_Mybase *)this); }

    _Myiter &operator++()
    {
        ++(*(_Mybase *)this);
        return (*this);
    }

    _Myiter &operator--()
    {
        --(*(_Mybase *)this);
        return (*this);
    }
};

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl>
class _Tmap_traits
{
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;

    enum { _Multi = _Mfl };

    template<class _Ty1, class _Ty2>
    static const _Kty &_Kfn(const pair<_Ty1, _Ty2> &_Val)
    {
        return (_Val.first);
    }
};

template<class _Traits>
class _Tree
    : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> >
{
public:
    typedef _Tree<_Traits> _Myt;
    typedef _Tree_val<_Tree_simple_types<typename _Traits::value_type> > _Mybase;
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef typename _Mybase::size_type size_type;
    typedef typename _Mybase::difference_type difference_type;
    typedef typename _Mybase::pointer pointer;
    typedef typename _Mybase::const_pointer const_pointer;
    typedef typename _Mybase::reference reference;
    typedef typename _Mybase::const_reference const_reference;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Mybase::_Node _Node;
    typedef _Tree_const_iterator<_Mybase> const_iterator;
    typedef _Tree_iterator<_Mybase> iterator;
    typedef pair<iterator, bool> _Pairib;

    enum { _Multi = _Traits::_Multi };

    typedef typename _Traits::key_compare key_compare;

    static const key_type &_Key(_Nodeptr _Pnode)
    {
        return (_Traits::_Kfn(_Mybase::_Myval(_Pnode)));
    }

    size_type size() const { return (this->_Mysize); }

    iterator begin()
    {
        return (iterator(this->_Lmost(), this));
    }

    const_iterator begin() const
    {
        return (const_iterator(this->_Lmost(), this));
    }

    iterator end()
    {
        return (iterator(this->_Myhead, this));
    }

    const_iterator end() const
    {
        return (const_iterator(this->_Myhead, this));
    }

    key_compare &_Getcomp() { return (_Comp); }
    const key_compare &_Getcomp() const { return (_Comp); }

protected:
    template<class _Valty, class _Nodety>
    iterator _Insert_hint(const_iterator _Where, _Valty &&_Val, _Nodety _Newnode)
    {
        const_iterator _Next;
        bool _Leftish = false;

        if (size() == 0)
            return (_Insert_at(true, this->_Myhead,
                _STD forward<_Valty>(_Val), _Newnode));
        else if (_Multi)
            {
            if (_Where == begin())
                {
                if (!_Getcomp()(_Key(_Where._Mynode()), _Traits::_Kfn(_Val)))
                    return (_Insert_at(true, _Where._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                _Leftish = true;
                }
            else if (_Where == end())
                {
                if (!_Getcomp()(_Traits::_Kfn(_Val), _Key(this->_Rmost())))
                    return (_Insert_at(false, this->_Rmost(),
                        _STD forward<_Valty>(_Val), _Newnode));
                }
            else if (!_Getcomp()(_Key(_Where._Mynode()), _Traits::_Kfn(_Val))
                && !_Getcomp()(_Traits::_Kfn(_Val),
                    _Key((--(_Next = _Where))._Mynode())))
                {
                if (this->_Isnil(this->_Right(_Next._Mynode())))
                    return (_Insert_at(false, _Next._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                else
                    return (_Insert_at(true, _Where._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                }
            else if (!_Getcomp()(_Traits::_Kfn(_Val), _Key(_Where._Mynode()))
                && (++(_Next = _Where) == end()
                    || !_Getcomp()(_Key(_Next._Mynode()), _Traits::_Kfn(_Val))))
                {
                if (this->_Isnil(this->_Right(_Where._Mynode())))
                    return (_Insert_at(false, _Where._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                else
                    return (_Insert_at(true, _Next._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                }
            else
                _Leftish = true;
            }
        else
            {
            if (_Where == begin())
                {
                if (_Getcomp()(_Traits::_Kfn(_Val), _Key(_Where._Mynode())))
                    return (_Insert_at(true, _Where._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                }
            else if (_Where == end())
                {
                if (_Getcomp()(_Key(this->_Rmost()), _Traits::_Kfn(_Val)))
                    return (_Insert_at(false, this->_Rmost(),
                        _STD forward<_Valty>(_Val), _Newnode));
                }
            else if (_Getcomp()(_Traits::_Kfn(_Val), _Key(_Where._Mynode()))
                && _Getcomp()(_Key((--(_Next = _Where))._Mynode()),
                    _Traits::_Kfn(_Val)))
                {
                if (this->_Isnil(this->_Right(_Next._Mynode())))
                    return (_Insert_at(false, _Next._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                else
                    return (_Insert_at(true, _Where._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                }
            else if (_Getcomp()(_Key(_Where._Mynode()), _Traits::_Kfn(_Val))
                && (++(_Next = _Where) == end()
                    || _Getcomp()(_Traits::_Kfn(_Val), _Key(_Next._Mynode()))))
                {
                if (this->_Isnil(this->_Right(_Where._Mynode())))
                    return (_Insert_at(false, _Where._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                else
                    return (_Insert_at(true, _Next._Mynode(),
                        _STD forward<_Valty>(_Val), _Newnode));
                }
            }

        return (_Insert_nohint(_Leftish,
            _STD forward<_Valty>(_Val), _Newnode).first);
    }

    template<class _Valty, class _Nodety>
    iterator _Insert_at(bool _Addleft, _Nodeptr _Wherenode,
        _Valty &&_Val, _Nodety _Node);

    template<class _Valty, class _Nodety>
    _Pairib _Insert_nohint(bool _Leftish, _Valty &&_Val, _Nodety _Newnode);

    key_compare _Comp;
};

} // namespace std

typedef tagDDSortedReferences *DDPtr;

template <>
__declspec(noinline) bool std::less<DDPtr>::operator()(
    DDPtr const &_Left, DDPtr const &_Right) const
{
    return (_Left < _Right);
}

typedef std::_Tmap_traits<DDPtr, std::pair<int, int>, std::less<DDPtr>,
    UTCPoolAllocator<33, std::pair<DDPtr, std::pair<int, int> > >, false>
    DDTraits;
typedef std::_Tree<DDTraits> DDTree;

class DDProbe : public DDTree
{
public:
    __declspec(noinline) iterator hint(const_iterator where,
        std::pair<DDPtr const, std::pair<int, int> > &val, _Nodeptr newnode)
    {
        return (_Insert_hint(where, val, newnode));
    }
};

void subq_101eb260_probe(DDProbe &m, DDProbe::const_iterator where,
    std::pair<DDPtr const, std::pair<int, int> > &val,
    DDTree::_Nodeptr newnode, DDProbe::iterator *out)
{
    *out = m.hint(where, val, newnode);
}
