// @ 0x10238d80 exact
// std::_Parser<const char *, char, std::regex_traits<char> >::_Compile from p2dpc.obj.
// Hand-declared std pieces: the original's STL had exceptions off (_TRY_BEGIN is a
// plain block) and the helpers out of line.
#include <vector>

namespace std {

namespace regex_constants {
enum syntax_option_type { _Gmask = 0x1f };
enum error_type { error_syntax = 0xe };
}

__declspec(dllimport, noreturn) void __cdecl _Xregex_error(regex_constants::error_type _Code);

enum _Node_type {
    _N_end = 0x15
};

enum _Node_flags { _Fl_none = 0 };

class _Node_base {
public:
    _Node_base(_Node_type _Kind, _Node_flags _Fl = _Fl_none)
        : _Kind(_Kind), _Flags(_Fl), _Next(0), _Prev(0) {}
    _Node_type _Kind;
    _Node_flags _Flags;
    _Node_base *_Next;
    _Node_base *_Prev;
    virtual ~_Node_base();
};

class _Root_node : public _Node_base {
public:
    regex_constants::syntax_option_type _Fl;  // +0x14
    unsigned int _Loops;                     // +0x18
    unsigned int _Marks;                     // +0x1c
};

template<class _Elem> class regex_traits;

template<class FwdIt, class Elem, class RxTraits> class _Parser;

template<class FwdIt, class Elem, class RxTraits>
class _Builder {
public:
    _Node_base *_Begin_capture_group(unsigned int _Idx);
    void _End_group(_Node_base *_Back);
    _Root_node *_End_pattern()
        {   // wrap up
        _New_node(_N_end);
        return (_Root);
        }
private:
    _Node_base *_New_node(_Node_type _Kind);
    _Root_node *_Root;                          // +0x00
    _Node_base *_Current;                       // +0x04
    regex_constants::syntax_option_type _Flags; // +0x08
    const RxTraits &_Traits;                    // +0x0c
    const int _Bmax;                            // +0x10
    const int _Tmax;                            // +0x14
};

template<class FwdIt, class Elem, class RxTraits>
class _Parser {
public:
    _Root_node *_Compile();
    unsigned int _Mark_count() const
        {   // return number of capture groups
        return (_Grp_idx + 1);
        }
private:
    void _Error(regex_constants::error_type _Err) { _Xregex_error(_Err); }
    void _Disjunction();

    FwdIt _Pat;                                // +0x00
    FwdIt _Begin;                              // +0x04
    FwdIt _End;                                // +0x08
    int _Grp_idx;                              // +0x0c
    int _Disj_count;                           // +0x10
    vector<bool> _Finished_grps;               // +0x14
    _Builder<FwdIt, Elem, RxTraits> _Nfa;       // +0x24
    const RxTraits &_Traits;                    // +0x3c
    regex_constants::syntax_option_type _Flags; // +0x40
};

template<class FwdIt, class Elem, class RxTraits>
_Root_node *_Parser<FwdIt, Elem, RxTraits>::_Compile()
{   // compile regular expression
    _Root_node *_Res = 0;
    _Node_base *_Pos1 = _Nfa._Begin_capture_group(0);
    _Disjunction();
    if (_Pat != _End)
        _Error(regex_constants::error_syntax);
    _Nfa._End_group(_Pos1);
    _Res = _Nfa._End_pattern();
    _Res->_Fl = _Flags;
    _Res->_Marks = _Mark_count();
    return (_Res);
}

} // namespace std

template std::_Root_node *std::_Parser<const char *, char, std::regex_traits<char> >::_Compile();
