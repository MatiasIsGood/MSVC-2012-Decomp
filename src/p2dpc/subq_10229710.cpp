// build: ltcg
#include <regex>

// The DLL imports operator new through its IAT entry.
extern void *(__cdecl *g_103fc9c8)(unsigned);
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return g_103fc9c8(size); }

// @ 0x10229710 exact
void use_builder()
{
    std::regex_traits<char> traits;
    std::_Builder<const char *, char, std::regex_traits<char> > b(traits, std::regex_constants::ECMAScript);
    b._End_pattern();
}
