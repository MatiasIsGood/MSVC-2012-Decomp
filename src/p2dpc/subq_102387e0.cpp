// build: ltcg
// @ 0x102387e0 forced 0,1,2,3,4,5
// std::vector<std::_Tgt_state_t<const char *>::_Grp_t,
//     std::allocator<std::_Tgt_state_t<const char *>::_Grp_t> >::_Buy from p2dpc.obj.
// The original link kept vector<char>'s _Xlen and _Allocate<_Loop_vals_t> as the
// names of these ICF-folded bodies, so the calls below go through them.
#include <regex>

typedef std::vector<std::_Tgt_state_t<const char *>::_Grp_t,
    std::allocator<std::_Tgt_state_t<const char *>::_Grp_t> > GrpVec;
typedef std::vector<char, std::allocator<char> > CharVec;

namespace std {
template<> __declspec(noreturn, noinline) void CharVec::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}
}

// A derived class reaches the protected members of vector.
struct CharVecAccess : CharVec {
    void Xlen() const { _Xlen(); }
};

namespace std {
template<> __declspec(noinline) _Loop_vals_t *_Allocate<_Loop_vals_t>(size_t _Count, _Loop_vals_t *)
{
    void *_Ptr = 0;
    if (_Count == 0)
        ;
    else if (((size_t)(-1) / sizeof(_Loop_vals_t) < _Count))
        _Xbad_alloc();
    else
        _Ptr = ::operator new(_Count * sizeof(_Loop_vals_t));
    return ((_Loop_vals_t *)_Ptr);
}

template<> __declspec(noinline) bool GrpVec::_Buy(size_type _Capacity)
{
    this->_Myfirst = pointer();
    this->_Mylast = pointer();
    this->_Myend = pointer();

    if (_Capacity == 0)
        return (false);
    else if (max_size() < _Capacity)
        ((const CharVecAccess *)this)->Xlen();
    else
        {   // nonempty array, allocate storage
        this->_Myfirst = (pointer)_Allocate<_Loop_vals_t>(_Capacity, (_Loop_vals_t *)0);
        this->_Mylast = this->_Myfirst;
        this->_Myend = this->_Myfirst + _Capacity;
        }
    return (true);
}
}

struct GrpVecAccess : GrpVec {
    bool Buy(unsigned n) { return _Buy(n); }
};

void UseBuy(GrpVecAccess *v, unsigned n) { v->Buy(n); }
