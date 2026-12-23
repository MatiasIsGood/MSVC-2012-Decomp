// build: /GS /EHs-c-
// std::basic_stringstream<unsigned short, char_traits<unsigned short>,
// UTCPoolAllocator<48, unsigned short> >::_Assign_rv from debug.obj.
#include <sstream>
#include "pool.h"

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > UString;
typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > UStream;

// The original keeps the empty-string constructor out of line and calls _Tidy
// from the destructor (same pattern as src/list/list.cpp).
template <> __declspec(noinline) UString::basic_string() {}
template <> __declspec(noinline) void UString::_Tidy(bool, unsigned int);

// @ 0x101bfd90 forced frame align pad
template void UStream::_Assign_rv(UStream &&);
