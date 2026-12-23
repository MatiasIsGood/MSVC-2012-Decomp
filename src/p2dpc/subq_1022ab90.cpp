// build: ltcg
// Library stream deleting destructor from p2dpc.obj.
#include <sstream>
#include "pool.h"

// The DLL imports operator delete through its IAT entry.
extern void (__cdecl *g_103fc9b0)(void *);
__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

#pragma inline_depth(0)
// @ 0x1022ab90 exact
template class std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
