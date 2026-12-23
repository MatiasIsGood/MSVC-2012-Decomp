// @ 0x10134000 open 96% layout: the build rotates the loop (profile kept the test at the top) and reloads ecx for the first key compare; the original's _End leaves the hasher in ecx
// std::_Hash<std::_Umap_traits<unsigned int, tagRICHTYPE *,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<33, std::pair<unsigned int, tagRICHTYPE *> >, false> >::_Insert
// from typeSysBuild.obj. The std pieces are hand-declared (as in subq_1018ca90.cpp): the
// calls the original keeps stay declarations here.
#include "pool.h"
#include <utility>

struct tagRICHTYPE;
class Tuple;

namespace std {

struct _Iterator_base0 {
    };

template <class T> struct _Simple_types { };

template <class Val> class _String_val : public _Simple_types<char> { };

template <class Val> class _String_const_iterator {
public:
    bool operator==(const _String_const_iterator &_Right) const;
    bool operator!=(const _String_const_iterator &_Right) const;
protected:
    void *_Ptr;
};

template <class Val>
__declspec(noinline) bool _String_const_iterator<Val>::operator==(
    const _String_const_iterator<Val> &_Right) const
{
    return (_Ptr == _Right._Ptr);
}

template <class Val>
__declspec(noinline) bool _String_const_iterator<Val>::operator!=(
    const _String_const_iterator<Val> &_Right) const
{
    return (_Ptr != _Right._Ptr);
}

template <class Val> struct _List_simple_types {
    typedef Val value_type;
};

template <class _Mylist> class _List_unchecked_const_iterator;

template <class Val> class _List_val {
public:
    typedef typename Val::value_type value_type;
    struct _Node {
        _Node *_Next, *_Prev;
        value_type _Myval;
    };
    typedef _Node *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;

    _Nodeptr &_Nextnode(_Nodeptr _Pnode) { return (_Pnode->_Next); }
    _Nodeptr &_Prevnode(_Nodeptr _Pnode) { return (_Pnode->_Prev); }

    __forceinline void _Unchecked_splice(_List_unchecked_const_iterator<_List_val> _Where,
        _List_unchecked_const_iterator<_List_val> _First,
        _List_unchecked_const_iterator<_List_val> _Last)
        {   // splice [_First, _Last) before _Where
        _Nextnode(_Prevnode(_First._Mynode())) = _Last._Mynode();
        _Nextnode(_Prevnode(_Last._Mynode())) = _Where._Mynode();
        _Nextnode(_Prevnode(_Where._Mynode())) = _First._Mynode();

        _Nodeptr _Pnode = _Prevnode(_Where._Mynode());
        _Prevnode(_Where._Mynode()) = _Prevnode(_Last._Mynode());
        _Prevnode(_Last._Mynode()) = _Prevnode(_First._Mynode());
        _Prevnode(_First._Mynode()) = _Pnode;
        }
};

template <class _Mylist> class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type &reference;
    _List_unchecked_const_iterator() { }
    _List_unchecked_const_iterator(_Nodeptr _Pnode) { this->_Ptr = _Pnode; }
    reference operator*() const
        { return (static_cast<_Nodeptr>(this->_Ptr)->_Myval); }
    _Nodeptr _Mynode() const
        { return (static_cast<_Nodeptr>(this->_Ptr)); }
};

template <class _Mylist> class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_unchecked_iterator() { }
    _List_unchecked_iterator(_Nodeptr _Pnode)
        : _List_unchecked_const_iterator<_Mylist>(_Pnode) { }
    _Myiter &operator++()
        { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Next; return (*this); }
    _Myiter &operator--()
        { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Prev; return (*this); }
};

template <class _Mylist> class _List_const_iterator {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_const_iterator() : _Ptr(0) { }
    _List_const_iterator(_Nodeptr _Pnode, const _Mylist *) : _Ptr(_Pnode) { }
    _Nodeptr _Ptr;
};

template <class _Mylist> class _List_iterator : public _List_const_iterator<_Mylist> {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_iterator() { }
    _List_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _List_const_iterator<_Mylist>(_Pnode, _Plist) { }
};

template <class T, class A> class list {
public:
    typedef _List_val<_List_simple_types<T> > _Mylist;
    typedef _List_iterator<_Mylist> iterator;
    __declspec(noinline) iterator erase(iterator);
};

template <class T> class _Vector {
public:
    T &operator[](unsigned _Pos) { return _Myfirst[_Pos]; }
    const T &operator[](unsigned _Pos) const { return _Myfirst[_Pos]; }
    T *_Myfirst, *_Mylast, *_Myend;
};

template <class _Key, class _Hash, class _Keyeq> class _Uhash_compare {
public:
    bool operator()(const _Key &, const _Key &) const;
};

template <class _Kty, class _Ty, class _Traits, class _Alloc, bool _Maps> class _Umap_traits
    : public _Traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef pair<const _Kty, _Ty> value_type;
    typedef unsigned size_type;

    enum { _Multi = _Maps };

    template <class _Ty1, class _Ty2>
    static const _Kty &_Kfn(const pair<_Ty1, _Ty2> &_Val)
        { return (_Val.first); }
};

template <class _Traits> class _Hash : public _Traits {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _List_iterator<_Mylist> iterator;
    typedef _List_const_iterator<_Mylist> const_iterator;
    typedef pair<iterator, bool> _Pairib;

protected:
    _Unchecked_iterator _Begin(size_type _Bucket) { return (_Vec[2 * _Bucket]); }

    _Unchecked_iterator _End(size_type _Bucket);

    unsigned _Hashval(const key_type &_Keyval) const;

    _Unchecked_iterator _Unchecked_begin()
        { return (_Unchecked_iterator(_List._Myhead->_Next)); }

    iterator _Make_iter(_Unchecked_iterator _Where) const
        { return (iterator(_Where._Mynode(), &_List)); }

    void _Destroy_if_not_nil(_Unchecked_iterator _Pnode)
        {   // the original keeps list<Tuple *>::erase as the folded name
        list<Tuple *, UTCPoolAllocator<8, Tuple *> > &_Lst =
            reinterpret_cast<list<Tuple *, UTCPoolAllocator<8, Tuple *> > &>(*this);
        _Lst.erase(list<Tuple *, UTCPoolAllocator<8, Tuple *> >::iterator(
            reinterpret_cast<list<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Mylist::_Nodeptr>(
                _Pnode._Mynode()), (const list<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Mylist *)&_Lst));
        }

    template <class _Valty>
    _Unchecked_iterator _Buynode_if_nil(_Valty &&, _Unchecked_iterator _Plist)
        { return (_Plist); }

    void _Insert_bucket(_Unchecked_iterator _Plist, _Unchecked_iterator _Where, size_type _Bucket);

    void _Check_size();

    template <class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode);

public:
    void _Probe(value_type &_Val)
        { _Insert(_Val, _Unchecked_iterator()); }

protected:

    _Mylist _List;
    _Vector<_Unchecked_iterator> _Vec;
    unsigned _Mask;
    unsigned _Maxidx;
    float _Max_bucket_size;
};

} // namespace std

typedef std::pair<unsigned int, tagRICHTYPE *> RichPair;
typedef std::pair<const unsigned int, tagRICHTYPE *> RichNodeVal;
typedef std::_Umap_traits<unsigned int, tagRICHTYPE *,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<35, RichPair>, false> Rich35_traits;
typedef std::_Hash<Rich35_traits> Rich35_hash;

template<class _Traits>
template<class _Valty, class _Nodety>
typename std::_Hash<_Traits>::_Pairib
std::_Hash<_Traits>::_Insert(_Valty &&_Val, _Nodety _Pnode)
{	// try to insert existing node with value _Val
    size_type _Bucket;
    _Unchecked_iterator _Where;

    _Bucket = _Hashval(_Kfn(_Val));
    _Where = _End(_Bucket);
    for (; _Where != _Begin(_Bucket); )
        if (((_Traits &)*this)(_Kfn(_Val), _Kfn(*--_Where)))
            ;	// still too high in bucket list
        else if (_Multi
            || ((_Traits &)*this)(_Kfn(*_Where), _Kfn(_Val)))
            {	// found insertion point, back up to it
            ++_Where;
            break;
            }
        else
            {	// discard new list element and return existing
            _Destroy_if_not_nil(_Pnode);
            return (_Pairib(_Make_iter(_Where), false));
            }

    _Unchecked_iterator _Plist =
        _Buynode_if_nil(static_cast<_Valty &&>(_Val), _Pnode);
    _Unchecked_iterator _Next = _Plist;

    if (_Where != ++_Next)	// move element into place
        _List._Unchecked_splice(_Where, _Plist, _Next);

    _Insert_bucket(_Plist, _Where, _Bucket);
    _Check_size();
    return (_Pairib(_Make_iter(_Plist), true));
}

template class std::_Hash<Rich35_traits>;

