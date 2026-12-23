// @ 0x1023af50 exact

#include <regex>

// Emits allocator<_Loop_vals_t>::construct(_Loop_vals_t *), which value-initializes
// the 8-byte aggregate (both fields zeroed behind a null check).
template class std::allocator<std::_Loop_vals_t>;
