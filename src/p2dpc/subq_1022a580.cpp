// @ 0x1022a580 exact
// Implicit copy assignment of std::_Tgt_state_t<const char *>. The base
// assignment is force-inlined so it is expanded into ours, as in the original.
#include <regex>

namespace std {
template<> class _Bt_state_t<const char *>
{	// holds the state needed for backtracking
public:
	const char *_Cur;
	vector<bool> _Grp_valid;

	__forceinline _Bt_state_t &operator=(const _Bt_state_t &_Right)
	{
		_Cur = _Right._Cur;
		_Grp_valid = _Right._Grp_valid;
		return *this;
	}
};
}

typedef std::_Tgt_state_t<const char *> _Tgt_state;

_Tgt_state &(_Tgt_state::*subq_1022a580_pm)(const _Tgt_state &) = &_Tgt_state::operator=;
