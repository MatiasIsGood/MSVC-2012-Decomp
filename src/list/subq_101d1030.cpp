// build: ltcg
// Library string members from list.obj.
#include "fleet/list_s050.h"
#include <string>

// The original keeps _Xlen as a call instead of inlining its throw.
template <> __declspec(noinline) void ListerString::_Xlen() const;

// _Grow's clone in the original never reads its trim argument (every caller passes
// the default), so the call in append pushes a dead value; this stand-in has the
// same shape so that a whole-program link can drop the argument here too.
template <> __declspec(noinline) bool ListerString::_Grow(ListerString::size_type _Newsize, bool)
{
    return _Newsize <= this->_Myres;
}

// @ 0x101d1030 open 92% regalloc: _Xlen call sunk to a cold block and _Mysize not spilled before _Grow
template <> ListerString& ListerString::append(const char *_Ptr, ListerString::size_type _Count)
{
    if (_Inside(_Ptr))
        return append(*this, _Ptr - this->_Myptr(), _Count);
    if (npos - this->_Mysize <= _Count)
        _Xlen();
    if (0 < _Count && _Grow(this->_Mysize + _Count))
        {
        std::char_traits<char>::copy(this->_Myptr() + this->_Mysize, _Ptr, _Count);
        _Eos(this->_Mysize + _Count);
        }
    return *this;
}

// the address of the specialization keeps it in the object
ListerString& (ListerString::*subq_101d1030_append_fn)(const char*, ListerString::size_type) =
    &ListerString::append;
