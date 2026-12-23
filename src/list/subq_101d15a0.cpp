// build: /GS /EHs-c- /Oy
// @ 0x101d15a0 forced frame align on
// std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::shrink_to_fit
// methods.cpp declares it as a noinline specialization, so the body is out of line here.
#include "fleet/list_s050.h"

// The library string's _Tidy is a function of its own in the original (0x101d0ec0): declared here, not defined, so
// the destructor calls it instead of inlining it.
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::_Tidy(bool, unsigned int);

template <>
__declspec(noinline) void ListerString::shrink_to_fit()
{	// reduce capacity
    if ((size() | this->_ALLOC_MASK) < capacity())
        {	// worth shrinking, do it
        ListerString _Tmp(*this);
        swap(_Tmp);
        }
}

// the address keeps the specialization in the object
void (ListerString::*subq_101d15a0_fn)() = &ListerString::shrink_to_fit;
