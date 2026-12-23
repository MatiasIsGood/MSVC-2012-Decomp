// @ 0x1022ac50 exact
// std::_Node_back deleting destructor (p2dpc.obj).
#include <regex>

// The DLL imports operator delete through its IAT entry.
extern void (__cdecl *g_103fc9b0)(void *);
__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

#pragma inline_depth(0)
void subq_1022ac50_probe()
{
    std::_Node_back *p = new std::_Node_back(0);
    delete p;
}
