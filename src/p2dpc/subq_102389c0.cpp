// build: ltcg
// std::_Parser<const char *, char, std::regex_traits<char> >::_CharacterClassEscape from p2dpc.obj.
#include <regex>

// @ 0x102389c0 open 100% other: redundant movzx eax,al after and al,1 before push eax
template <>
bool std::_Parser<const char *, char, std::regex_traits<char> >::_CharacterClassEscape(bool _Addit)
{	// check for character class escape
	std::regex_traits<char>::char_class_type _Cls;
	const char *_Ch0 = _Pat;
	// icase is bit 8 of _Flags; shift-then-mask matches the original's code.
	if (_Ch0 == _End
		|| (_Cls = _Traits.lookup_classname(_Pat, ++_Ch0,
			((unsigned int)_Flags >> 8) & 1)) == 0)
		return (false);

	if (_Addit)
		_Nfa._Add_class();
	_Nfa._Add_named_class(_Cls);
	if (_Traits.isctype(_Char, std::regex_traits<char>::_Ch_upper))
		_Nfa._Negate();
	_Next();
	return (true);
}
