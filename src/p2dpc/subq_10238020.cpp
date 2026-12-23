// Library template member from p2dpc.obj.
// build: /Oi
#include <regex>

// The DLL imports the allocator through the operator new IAT entry.
extern void *(__cdecl *g_103fc9c8)(unsigned);
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return g_103fc9c8(size); }

// @ 0x10238020 exact
template class std::_Builder<const char *, char, std::regex_traits<char> >;
