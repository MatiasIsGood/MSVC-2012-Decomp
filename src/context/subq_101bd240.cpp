// build: ltcg /Zc:wchar_t-
// @ 0x101bd240 exact
// Scalar deleting destructor of basic_stringstream<unsigned short,
// char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >.
#include <sstream>
#include "pool.h"

// The DLL imports the deallocator through the operator delete IAT entry;
// forwarding through the pointer keeps that indirect call.
extern void (__cdecl *g_103fc9b0)(void *);

__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

template class std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >;
