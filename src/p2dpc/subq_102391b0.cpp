// build: ltcg
// @ 0x102391b0 open 93%
// std::_Parser<const char *, char, std::regex_traits<char> >::_Do_ex_class from p2dpc.obj.
#include <regex>

template <>
__forceinline void std::_Builder<const char *, char, std::regex_traits<char> >::_Add_named_class(
    std::_Regex_traits_base::char_class_type _Cl)
{
    std::_Node_class<char, std::regex_traits<char> > *_Node =
        (std::_Node_class<char, std::regex_traits<char> > *)_Current;
    _Add_elts(_Node, _Cl, _Traits);
    static int _Max = _Bmp_max;
    if (_Max < (std::numeric_limits<char>::max)())
        _Node->_Classes = (std::_Regex_traits_base::char_class_type)(_Node->_Classes | _Cl);
}

template <>
__declspec(noinline) void std::_Builder<const char *, char, std::regex_traits<char> >::_Add_coll(
    const char *, const char *, int);

template <>
void std::_Parser<const char *, char, std::regex_traits<char> >::_Do_ex_class(std::_Meta_type _End)
{	// handle delimited expressions within bracket expression
	regex_constants::error_type _Errtype =
		_End == _Meta_colon ? regex_constants::error_ctype
		: _End == _Meta_equal ? regex_constants::error_collate
		: _End == _Meta_dot ? regex_constants::error_collate
		: regex_constants::error_syntax;
	const char *_Beg = _Pat;
	int _Diff = 0;

	while (_Mchar != _Meta_colon && _Mchar != _Meta_equal
		&& _Mchar != _Meta_dot && _Mchar != _Meta_eos)
		{	// advance to end delimiter
		_Next();
		++_Diff;
		}
	if (_Mchar != _End)
		_Error(_Errtype);
	else if (_End == _Meta_colon)
		{	// handle named character class
		std::regex_traits<char>::char_class_type _Cls =
			_Traits.lookup_classname(_Beg, _Pat, ((unsigned int)_Flags >> 8) & 1);
		if (!_Cls)
			_Error(regex_constants::error_ctype);
		_Nfa._Add_named_class(_Cls);
		}
	else if (_End == _Meta_equal)
		if (_Beg == _Pat)
			_Error(regex_constants::error_collate);
		else
			_Nfa._Add_equiv(_Beg, _Pat, _Diff);
	else if (_End == _Meta_dot)
		if (_Beg == _Pat)
			_Error(regex_constants::error_collate);
		else
			_Nfa._Add_coll(_Beg, _Pat, _Diff);
	_Next();
	_Expect(_Meta_rsq, _Errtype);
}


