// build: /EHs-c-
// @ 0x102298e0 exact
// std::_Tgt_state_t<const char *>::_Tgt_state_t(const _Tgt_state_t &) (p2dpc.obj):
// the implicit copy constructor, kept out of line the way the original's
// backtracking code keeps it.
#include <regex>

__declspec(noinline) void SaveState(std::_Tgt_state_t<const char *>) {}

void CopyState(std::_Tgt_state_t<const char *> &state)
{
    SaveState(state);
}
