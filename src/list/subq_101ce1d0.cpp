// build: ltcg
// @ 0x101ce1d0 forced conv ?assign@?$basic_string@DU?$char_traits@D@std@@V?$UTCPoolAllocator@$0DA@D@@@std@@QAEAAV12@ABV12@II@Z dead=2,3
#include "fleet/list_s050.h"

// The original translation unit kept the library string's _Tidy and assign out
// of line (both are functions of their own in list.obj).
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::_Tidy(bool, unsigned int);
template <> __declspec(noinline) std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >& std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::assign(const std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >&, unsigned int, unsigned int);

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >;
