// @ 0x10239320 forced frame align pad
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::_Do_if
// from p2dpc.obj.
// build: /EHs-c-
#include <regex>

namespace std {

// The original keeps _Tgt_state_t's copy constructor and copy assignment out of
// line: declare them without a body so the calls stay.
template<>
class _Tgt_state_t<const char *> : public _Bt_state_t<const char *>
{
public:
    struct _Grp_t
    {
        const char *_Begin;
        const char *_End;
    };

    vector<_Grp_t> _Grps;

    _Tgt_state_t() {}
    _Tgt_state_t(const _Tgt_state_t&);
    _Tgt_state_t& operator=(const _Tgt_state_t&);
    void operator=(const _Bt_state_t<const char *>& _Other)
    {
        *(_Bt_state_t<const char *> *)this = _Other;
    }

    __forceinline ~_Tgt_state_t() {}
};

template class _Matcher<const char *, char, regex_traits<char>, const char *>;

}
