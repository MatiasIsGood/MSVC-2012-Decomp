// @ 0x102296f0 exact
// std::_Bt_state_t is the backtracking state of std::regex: the current iterator plus the group-valid bitmap.
// Its copy constructor copies _Cur and delegates the bitmap to vector<bool>'s copy constructor.
#define _DEBUG 1
#include <regex>

std::_Bt_state_t<const char *> g_bt_state;
std::_Bt_state_t<const char *> g_bt_state_copy(g_bt_state);
