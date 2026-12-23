// @ 0x10239420 forced frame align pad
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::_Do_rep0
// from p2dpc.obj.
// build: /EHs-c-
#include <regex>

namespace std {

// The original keeps the implicit copy constructor and copy assignment of
// _Tgt_state_t out of line; the installed header's versions get inlined, so
// declare this specialization with the same members and force them out.
template<>
class _Tgt_state_t<const char *>
    : public _Bt_state_t<const char *>
{   // holds the current state of the match
public:
    struct _Grp_t
        {   // stores a pair of iterators
        const char *_Begin;
        const char *_End;
        };

    vector<_Grp_t> _Grps;

    _Tgt_state_t()
        {   // construct
        }

    __declspec(noinline)
    _Tgt_state_t(const _Tgt_state_t& _Right)
        : _Bt_state_t<const char *>(_Right), _Grps(_Right._Grps)
        {   // copy constructor
        }

    void operator=(const _Bt_state_t<const char *>& _Other)
        {   // assign from object of type _Bt_state_t
        *(_Bt_state_t<const char *> *)this = _Other;
        }

    __declspec(noinline)
    _Tgt_state_t& operator=(const _Tgt_state_t& _Right)
        {   // assign from object of type _Tgt_state_t
        *(_Bt_state_t<const char *> *)this = _Right;
        _Grps = _Right._Grps;
        return (*this);
        }
};

}

template class std::_Matcher<const char *, char, std::regex_traits<char>,
                             const char *>;
