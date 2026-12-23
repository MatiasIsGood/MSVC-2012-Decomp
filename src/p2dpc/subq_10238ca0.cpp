// @ 0x10238ca0 open 98% regalloc: ebx/esi saved late (shrinkwrap) and loop head duplicated at the else back edge; header source is right (all instructions present)
// std::_Parser<const char *, char, std::regex_traits<char> >::_ClassRanges from p2dpc.obj.
#include <regex>

template void std::_Parser<const char *, char, std::regex_traits<char> >::_ClassRanges();
