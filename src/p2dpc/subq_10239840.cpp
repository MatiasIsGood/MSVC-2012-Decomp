// build: /GS ltcg /EHs-c-
// @ 0x10239840 forced frame align pad
// std::collate<char>::_Getcat from p2dpc.obj.
#include <locale>
#include <string>

// The DLL imports the allocator through the operator new IAT entry.
extern void *(__cdecl *g_103fc9c8)(unsigned);
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return g_103fc9c8(size); }

template class std::collate<char>;
