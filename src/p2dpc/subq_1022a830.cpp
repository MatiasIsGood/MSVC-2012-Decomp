// Library member from p2dpc.obj: std::match_results<const char *,
// UTCPoolAllocator<8, std::sub_match<const char *> > >::operator[].
#include "pool.h"

namespace std {

template<class T> class sub_match {
public:
    const T *first;
    const T *second;
    bool matched;
};

template<class T, class Alloc> class vector {
public:
    typedef unsigned int size_type;
    const T &operator[](size_type _Pos) const { return (*(_Myfirst + _Pos)); }
    size_type size() const;     // a real call in the original, never inlined
private:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
};

template<class BidIt, class Alloc> class match_results {
public:
    typedef sub_match<BidIt> value_type;
    typedef unsigned int size_type;
    typedef const value_type &const_reference;
    const_reference operator[](size_type _Sub) const;
private:
    BidIt _Org;
    bool _Ready;
    vector<value_type, Alloc> _Matches;
    value_type _Prefix;
    value_type _Suffix;
    value_type _Null_elem;
};

} // namespace std

template<class BidIt, class Alloc>
typename std::match_results<BidIt, Alloc>::const_reference
std::match_results<BidIt, Alloc>::operator[](
    typename std::match_results<BidIt, Alloc>::size_type _Sub) const
{
    return (_Matches.size() <= _Sub ? _Null_elem : _Matches[_Sub]);
}

// @ 0x1022a830 exact
template class std::match_results<const char *, UTCPoolAllocator<8, std::sub_match<const char *> > >;
