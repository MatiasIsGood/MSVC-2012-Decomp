// @ 0x10238260 forced frame align pad
// std::_Parser member from p2dpc.obj. The class is re-declared here (same members,
// same layout) so that _Expect and the other helpers stay out-of-line calls, while
// _Error is inlined, exactly as in the original.
#include <regex>

namespace std {

template <> class _Parser<const char *, char, regex_traits<char> > {
public:
    typedef regex_traits<char>::char_class_type char_class_type;

    _Parser(const regex_traits<char>&, const char *, const char *, regex_constants::syntax_option_type);
    _Root_node *_Compile();

    unsigned int _Mark_count() const
    {   // return number of capture groups
        return (_Grp_idx + 1);
    }

private:
    // lexing
    void _Error(regex_constants::error_type _Code)
    {   // handle error
        _Xregex_error(_Code);
    }

    bool _Is_esc() const;
    void _Trans();
    void _Next();
    void _Expect(_Meta_type, regex_constants::error_type);

    // parsing
    int _Do_digits(int, int);
    bool _DecimalDigits();
    void _HexDigits(int);
    bool _OctalDigits();
    void _Do_ex_class(_Meta_type);
    bool _CharacterClassEscape(bool);
    _Prs_ret _ClassEscape(bool);
    _Prs_ret _ClassAtom();
    void _ClassRanges();
    void _CharacterClass();
    bool _IdentityEscape();
    bool _Do_ffn(char);
    bool _Do_ffnx(char);
    bool _CharacterEscape();
    void _AtomEscape();
    void _Do_capture_group();
    void _Do_noncapture_group();
    void _Do_assert_group(bool);
    bool _Wrapped_disjunction();
    void _Quantifier();
    bool _Alternative();
    void _Disjunction();

    const char *_Pat;
    const char *_Begin;
    const char *_End;
    int _Grp_idx;
    int _Disj_count;
    vector<bool> _Finished_grps;
    _Builder<const char *, char, regex_traits<char> > _Nfa;
    const regex_traits<char> &_Traits;
    regex_constants::syntax_option_type _Flags;
    int _Val;
    char _Char;
    _Meta_type _Mchar;
    unsigned int _L_flags;
};

bool _Parser<const char *, char, regex_traits<char> >::_Alternative()
{   // check for valid alternative
    bool _Found = false;
    for (;;)
        {   // concatenate valid elements
        bool _Quant = true;
        if (_Mchar == _Meta_eos || _Mchar == _Meta_bar
            || _Mchar == _Meta_rpar && _Disj_count != 0)
            return (_Found);
        else if (_Mchar == _Meta_rpar && !(_L_flags & _L_paren_bal))
            _Error(regex_constants::error_paren);
        else if (_Mchar == _Meta_dot)
            {   // add dot node
            _Nfa._Add_dot();
            _Next();
            }
        else if (_Mchar == _Meta_esc)
            {   // check for valid escape sequence
            _Next();
            if ((_L_flags & _L_asrt_wrd) && _Char == _Esc_word)
                {   // add word assert
                _Nfa._Add_wbound();
                _Next();
                _Quant = false;
                }
            else if ((_L_flags & _L_asrt_wrd) && _Char == _Esc_not_word)
                {   // add not-word assert
                _Nfa._Add_wbound();
                _Nfa._Negate();
                _Next();
                _Quant = false;
                }
            else
                _AtomEscape();
            }
        else if (_Mchar == _Meta_lsq)
            {   // add bracket expression
            _Next();
            _CharacterClass();
            _Expect(_Meta_rsq, regex_constants::error_brack);
            }
        else if (_Mchar == _Meta_lpar)
            {   // check for valid group
            _Next();
            _Quant = _Wrapped_disjunction();
            _Expect(_Meta_rpar, regex_constants::error_paren);
            }
        else if (_Mchar == _Meta_caret)
            {   // add bol node
            _Nfa._Add_bol();
            _Next();
            _Quant = false;
            }
        else if (_Mchar == _Meta_dlr)
            {   // add eol node
            _Nfa._Add_eol();
            _Next();
            _Quant = false;
            }
        else if (_Mchar == _Meta_star
            || _Mchar == _Meta_plus
            || _Mchar == _Meta_query
            || _Mchar == _Meta_lbr)
            _Error(regex_constants::error_badrepeat);
        else if (_Mchar == _Meta_rbr && !(_L_flags & _L_paren_bal))
            _Error(regex_constants::error_brace);
        else if (_Mchar == _Meta_rsq && !(_L_flags & _L_paren_bal))
            _Error(regex_constants::error_brack);
        else
            {   // add character
            _Nfa._Add_char(_Char);
            _Next();
            }
        if (_Quant)
            _Quantifier();
        _Found = true;
        }
}

} // namespace std
