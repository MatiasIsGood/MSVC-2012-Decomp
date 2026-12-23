// @ 0x101dd570 open 89%
// build: ltcg
// std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> >::push_back from optdbg.obj.
// The original link folded this member with other vectors' members: the calls below go to the
// names that survived (vector<unsigned long, allocator<unsigned long> >::_Inside and
// allocator<char>::construct), so the std pieces are declared by hand instead of included.
#include "pool.h"

namespace std {

template<class T> class allocator {
public:
    template<class T1, class T2>
    __declspec(noinline) void construct(T1 *_Ptr, T2 &&_Val)
    {
        ::new ((void *)_Ptr) T1(std::forward<T2>(_Val));
    }
};

template<class T, class Alloc> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    void push_back(const T &);
protected:
    bool _Inside(const T *p) const;
    void _Reserve(unsigned _Count);
};

struct ULongVecAccess : vector<unsigned long, allocator<unsigned long> > {
    using vector<unsigned long, allocator<unsigned long> >::_Inside;
};

// the link's count-1 clone of _Reserve: the argument is not read
template<>
__declspec(noinline) void vector<unsigned char, UTCPoolAllocator<8, unsigned char> >::_Reserve(unsigned)
{
    if (this->_Mylast == this->_Myend)
        *this->_Mylast = 0;
}

template<>
void vector<unsigned char, UTCPoolAllocator<8, unsigned char> >::push_back(const unsigned char &_Val)
{
    if (((const ULongVecAccess *)this)->_Inside((const unsigned long *)&_Val))
    {
        unsigned _Idx = (unsigned char *)&_Val - this->_Myfirst;
        if (this->_Mylast == this->_Myend)
            _Reserve(1);
        allocator<char> _A;
        _A.construct((char *)this->_Mylast, (char &)this->_Myfirst[_Idx]);
        ++this->_Mylast;
    }
    else
    {
        if (this->_Mylast == this->_Myend)
            _Reserve(1);
        ((allocator<char> *)this)->construct((char *)this->_Mylast, (char &)_Val);
        ++this->_Mylast;
    }
}

}
