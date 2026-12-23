// build: ltcg
// @ 0x1023a630 forced 0,1,2,3,4; inline ?_Xlen@?$vector@U_Loop_vals_t@std@@V?$allocator@U_Loop_vals_t@std@@@2@@std@@IBEXXZ no
// std::vector<std::_Loop_vals_t, std::allocator<std::_Loop_vals_t> >::_Reserve from
// p2dpc.obj (the regex matcher for const char * instantiates it). The original keeps
// _Xlen out of line and before the reallocate tail; c2 wants to inline it and move it cold.
#include <regex>

template void std::vector<std::_Loop_vals_t, std::allocator<std::_Loop_vals_t> >::_Reserve(unsigned);
