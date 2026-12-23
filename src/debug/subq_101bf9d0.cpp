// @ 0x101bf9d0 exact
// Library basic_string move constructor from debug.obj.
#include <string>
#include "pool.h"

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > WideString;

// The original keeps both helpers out of line in this instantiation.
template <> __declspec(noinline) void WideString::_Tidy(bool, unsigned);
template <> __declspec(noinline) void WideString::_Assign_rv(WideString &&);

template class std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >;
