// build: ltcg /Ob0
// @ 0x10238fd0 open 94% frame: byte-exact with `conv ??A?$vector@_NV?$allocator@_N@std@@@std@@QAE?AV?$_Vb_reference@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@1@I@Z align; frame align pad`; waits for c2force to learn the `conv CALLEE align` line
#include <regex>

template class std::basic_regex<char, std::regex_traits<char> >;
