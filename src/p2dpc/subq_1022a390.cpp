// @ 0x1022a390 exact
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::~_Matcher
// from p2dpc.obj.
#include <regex>

namespace std {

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

    __forceinline ~_Tgt_state_t() {}
};

// Out-of-line destructor so it is emitted as its own function, as in the original.
template<>
class _Matcher<const char *, char, regex_traits<char>, const char *>
{
public:
    _Tgt_state_t<const char *> _Tgt_state;
    _Tgt_state_t<const char *> _Res;
    vector<_Loop_vals_t> _Loop_vals;

    ~_Matcher();
};

_Matcher<const char *, char, regex_traits<char>, const char *>::~_Matcher()
{
}

}
