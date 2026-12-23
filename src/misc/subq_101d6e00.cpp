// build: ltcg
// @ 0x101d6e00 open 96%
// std::basic_string<char, char_traits<char>, UTCPoolAllocator<8, char> >::append(
//     const basic_string &, size_type, size_type) from misc.obj. The body is the
// library's; the original keeps _Xran/_Xlen as calls (their COMDATs were folded
// with the std::allocator string's), this build inlines them.
#include <string>
#include "pool.h"

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > String;

template String &String::append(const String &, String::size_type, String::size_type);
