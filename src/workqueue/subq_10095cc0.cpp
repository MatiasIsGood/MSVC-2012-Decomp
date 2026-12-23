// @ 0x10095cc0 exact
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<unsigned int> > >
// ::operator* from workqueue.obj. The same code is also the tagSYMBOL* deque's
// operator* (ICF merges them). Hand-declared: the iterator keeps the VC11 debug
// base (_Myproxy, _Mynextiter) and _Getcont stays an out-of-line call, so the
// std pieces are spelled out here with the library's names.

namespace std {

struct _Container_proxy;

struct _Container_base12
{
    _Container_proxy *_Myproxy;
};

struct _Container_proxy
{
    const _Container_base12 *_Mycont;
    void *_Myfirstiter;
};

struct _Iterator_base12
{
    _Iterator_base12() : _Myproxy(0), _Mynextiter(0) { }

    __declspec(noinline) const _Container_base12 *_Getcont() const
    {
        return (_Myproxy == 0 ? 0 : _Myproxy->_Mycont);
    }

    _Container_proxy *_Myproxy;
    _Iterator_base12 *_Mynextiter;
};

template<class _Ty>
struct _Simple_types
{
    typedef _Ty value_type;
    typedef unsigned int size_type;
    typedef int difference_type;
};

template<class _Ty>
struct _Deque_simple_types
    : _Simple_types<_Ty>
{
    typedef _Ty **_Mapptr;
};

template<class _Val_types>
class _Deque_val
    : public _Container_base12
{
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::size_type size_type;
    typedef typename _Val_types::difference_type difference_type;
    typedef typename _Val_types::_Mapptr _Mapptr;

    enum { _DEQUESIZ = (sizeof(value_type) <= 1 ? 16
        : sizeof(value_type) <= 2 ? 8 : sizeof(value_type) <= 4 ? 4
        : sizeof(value_type) <= 8 ? 2 : 1) };

    size_type _Getblock(size_type _Off) const
    {
        return ((_Off / _DEQUESIZ) & (_Mapsize - 1));
    }

    _Mapptr _Map;
    size_type _Mapsize;
    size_type _Myoff;
    size_type _Mysize;
};

template<class _Mydeque>
class _Deque_const_iterator
    : public _Iterator_base12
{
public:
    typedef _Deque_const_iterator<_Mydeque> _Myiter;
    typedef typename _Mydeque::value_type value_type;
    typedef typename _Mydeque::size_type size_type;
    typedef typename _Mydeque::difference_type difference_type;
    typedef const value_type *pointer;
    typedef const value_type &reference;

    reference operator*() const;

    size_type _Myoff;
};

}

typedef std::_Deque_val<std::_Deque_simple_types<unsigned int> > UintDequeVal;
typedef std::_Deque_const_iterator<UintDequeVal> UintDequeConstIter;

const unsigned int &UintDequeConstIter::operator*() const
{
    UintDequeVal *_Mycont = ((UintDequeVal *)this->_Getcont());
    UintDequeVal::size_type _Block = _Mycont->_Getblock(this->_Myoff);
    UintDequeVal::size_type _Off = this->_Myoff % UintDequeVal::_DEQUESIZ;
    return (_Mycont->_Map[_Block][_Off]);
}
