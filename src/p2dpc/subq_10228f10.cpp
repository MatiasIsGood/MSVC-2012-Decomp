// build: ltcg /EHs-c-
// @ 0x10228f10 forced frame align pad
// std::basic_regex<char>::_Reset<const char *>(first, last, flags, forward_iterator_tag):
// build a _Parser, compile it, then _Reset(_Root_node *).  Instantiated by
// assign(first, last): its random_access tag converts to the forward_iterator_tag overload.
#include <regex>

// Keep _Reset(_Root_node *) out of line as in the original.
namespace std {
template <> __declspec(noinline)
void basic_regex<char, regex_traits<char> >::_Reset(_Root_node *);
template <> __declspec(noinline)
void basic_regex<char, regex_traits<char> >::_Reset(_Root_node *_Rx)
{
    if (mark_count() == 0 && _Rx != 0)
        ++_Rx->_Refs;
}
}

void assign_chars(std::regex& re, const char *first, const char *last)
{
    re.assign(first, last);
}
