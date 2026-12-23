// @ 0x1014eb70 forced frame align pad
// Library vector members from misc.obj.
#include "pool.h"

namespace std {

template <class T, class Alloc> class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;

    vector(unsigned count, const T &val)
        : _Myfirst(0), _Mylast(0), _Myend(0)
        { _Construct_n(count, &val); }

    void _Construct_n(unsigned, const T *);
protected:
    bool _Buy(unsigned);
};

template class vector<unsigned char, UTCPoolAllocator<8, unsigned char> >;

}
