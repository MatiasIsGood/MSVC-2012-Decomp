// @ 0x1018b660 exact
// std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
//     UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::_Reserve
// from dbg.obj. Hand-declared vector: in the original _Unused_capacity and size are calls, and they
// were ICF-folded onto the sub_match vector's copies, so they are called through that type; the
// _Xlen call was folded onto vector<char>::_Xlen.
#include "pool.h"

namespace std {

template<class T, class Alloc> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    unsigned int size() const;
    unsigned int _Unused_capacity() const;
    unsigned int max_size() const { return (unsigned int)-1 / sizeof(T); }
protected:
    unsigned int _Grow_to(unsigned int) const;
    void _Reallocate(unsigned int);
    void _Reserve(unsigned int);
};

template<class T> class sub_match {
public:
    const T *_first;
    const T *_last;
    bool _matched;
    char _pad[3];
};

} // namespace std

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > ULongVec;
typedef std::vector<ULongVec, UTCPoolAllocator<4, ULongVec> > VecVec;
typedef std::vector<std::sub_match<const char *>, UTCPoolAllocator<8, std::sub_match<const char *> > > SubMatchVec;

#pragma warning(disable: 4483)
extern "C" __declspec(noreturn) void __cdecl __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();

template<>
void VecVec::_Reserve(unsigned _Count)
{	// ensure room for _Count new elements, grow exponentially
    SubMatchVec *v = (SubMatchVec *)this;
    if (v->_Unused_capacity() < _Count)
        {	// need more room, try to increase
        if (max_size() - v->size() < _Count)
            __identifier("?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ")();
        _Reallocate(_Grow_to(v->size() + _Count));
        }
}

// _Reserve is protected in the library vector; expose it to odr-use the specialization above
struct _VecVec : VecVec {
    static void (_VecVec::*_Reserve_ptr())(unsigned)
    {
        return &_VecVec::_Reserve;
    }
};
void (_VecVec::*g_1018b660_p)(unsigned) = _VecVec::_Reserve_ptr();
