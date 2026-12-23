// Library template member from p2dpc.obj.
#include <regex>

// The DLL imports the allocator through the operator new IAT entry.
#pragma warning(disable:4483)
extern "C" void *(__cdecl * __identifier("_imp_??2@YAPAXI@Z"))(unsigned);
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return __identifier("_imp_??2@YAPAXI@Z")(size); }

#pragma inline_depth(0)
// @ 0x10238690 forced spill _this$1
template class std::_Builder<const char *, char, std::regex_traits<char> >;
