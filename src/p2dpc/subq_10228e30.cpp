// build: ltcg /EHs-c-
// Library template members from p2dpc.obj.
#include "pool.h"
#include <regex>

// The original keeps these as calls instead of inlining them.
namespace std {
template <> __declspec(noinline) regex_constants::syntax_option_type basic_regex<char>::flags() const
{
    return _Rep ? _Rep->_Fl : (flag_type)0;
}

template <> __declspec(noinline) unsigned int basic_regex<char>::mark_count() const
{
    return _Rep ? _Rep->_Marks - 1 : 0;
}

// @ 0x10228e30 forced frame align pad
// The original is the LTCG clone for constant match flags: the match_continuous test is
// gone and the matcher receives the regex's root node where the flags belong (a dead
// argument in the clone), so _Flgs is not read at all.
template <>
bool _Regex_search<const char *, UTCPoolAllocator<8, sub_match<const char *> >, char, regex_traits<char>, const char *>(
    const char *_First, const char *_Last,
    match_results<const char *, UTCPoolAllocator<8, sub_match<const char *> > > *_Matches,
    const basic_regex<char, regex_traits<char> > &_Re,
    regex_constants::match_flag_type, const char *_Org)
{
    if (_Re._Empty())
        return false;
    bool _Found = false;
    const char *_Begin = _First;
    _Matcher<const char *, char, regex_traits<char>, const char *> _Mx(_First, _Last,
        _Re._Get_traits(), _Re._Get(), _Re.mark_count() + 1, _Re.flags(),
        (regex_constants::match_flag_type)(int)_Re._Get());

    if (_Mx._Match(_Matches, false))
        _Found = true;
    else if (_First == _Last)
        ;
    else
        {	// try more on suffixes
        _Mx._Setf(regex_constants::match_prev_avail);
        _Mx._Clearf(regex_constants::_Match_not_null);
        while ((_First = _Mx._Skip(++_First, _Last)) != _Last)
            if (_Mx._Match(_First, _Matches, false))
                {	// found match starting at _First
                _Found = true;
                break;
                }
        if (!_Found && _Mx._Match(_Last, _Matches, false))
            _Found = true;
        }
    if (_Found && _Matches)
        {	// update _Matches
        _Matches->_Org = _Org;
        _Matches->_Pfx().first = _Begin;
        }
    return _Found;
}
}
