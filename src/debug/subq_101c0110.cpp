// build: ltcg
// std::basic_string<char>::_Tidy from debug.obj.
#include <string>

// The DLL imports operator delete through its IAT entry.
extern void (__cdecl *g_103fc9b0)(void *);
__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

// @ 0x101c0110 exact
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
