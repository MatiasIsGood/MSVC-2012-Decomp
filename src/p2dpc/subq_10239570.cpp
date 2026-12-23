// @ 0x10239570 forced frame align pad
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::_Do_rep
// from p2dpc.obj.
// build: /EHs-c-
#include <regex>

namespace std {

// Keep the state copy ctor/assignment out of line, as the original does.
template <>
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

    _Tgt_state_t(const _Tgt_state_t &);

    void operator=(const _Bt_state_t<const char *> &_Other)
    {
        *(_Bt_state_t<const char *> *)this = _Other;
    }

    _Tgt_state_t &operator=(const _Tgt_state_t &);

    ~_Tgt_state_t();
};

inline _Tgt_state_t<const char *>::~_Tgt_state_t() {}

__declspec(noinline)
_Tgt_state_t<const char *>::_Tgt_state_t(const _Tgt_state_t &_Right)
    : _Bt_state_t<const char *>(_Right), _Grps(_Right._Grps) {}

__declspec(noinline)
_Tgt_state_t<const char *> &
_Tgt_state_t<const char *>::operator=(const _Tgt_state_t &_Right)
{
    *(_Bt_state_t<const char *> *)this = _Right;
    _Grps = _Right._Grps;
    return *this;
}

}

template class std::_Matcher<const char *, char, std::regex_traits<char>,
                             const char *>;
