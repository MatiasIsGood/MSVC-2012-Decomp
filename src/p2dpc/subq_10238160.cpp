// @ 0x10238160 forced frame align pad
// std::_Builder<const char *, char, std::regex_traits<char> >::_Add_rep from p2dpc.obj.
#include <regex>

// operator new goes through the DLL's IAT entry, as the original does.
extern void *(__cdecl *g_103fc9c8)(unsigned);
__forceinline void *__cdecl operator new(unsigned size) { return g_103fc9c8(size); }

template void std::_Builder<const char *, char, std::regex_traits<char> >::_Add_rep(int, int, bool);
