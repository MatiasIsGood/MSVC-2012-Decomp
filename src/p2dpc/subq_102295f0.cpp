// build: ltcg /EHs-c-
// @ 0x102295f0 forced frame align pad
// Library locale function from p2dpc.obj: std::use_facet<std::collate<char> >
// The original TU had exceptions off: a bad cast calls abort, it does not throw.
#define _HAS_EXCEPTIONS 0
#include <locale>

template const std::collate<char> &__cdecl std::use_facet<std::collate<char> >(const std::locale &);

const std::collate<char>& get_collate(const std::locale& loc)
{
	return std::use_facet<std::collate<char> >(loc);
}
