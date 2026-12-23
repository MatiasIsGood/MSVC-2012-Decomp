// build: ltcg /Ob0
// @ 0x10238fd0 open 94% frame: only the padding around the nested call is left (MdmAlignCallTree in the link: a callee and callers with doubles in this file gave it, which the rules exclude; c2force has no line for it)
#include <regex>

template class std::basic_regex<char, std::regex_traits<char> >;
