// build: ltcg /EHs-c-
// Library template members from p2dpc.obj.
#include <vector>

// The original keeps vector<bool>'s constructor out of line: declare the
// specialization here and define the constructor below (a member defined in the
// class would be inlined into _Parser's constructor by the whole-program link).
namespace std {
template<> class vector<bool, allocator<bool> >
	: public _Vb_val<allocator<bool> >
{	// varying size array of bits, constructor kept out of line
public:
	typedef _Vb_val<allocator<bool> > _Mybase;
	typedef _Mybase::size_type size_type;

	vector(size_type _Count, const bool& _Val = false);
};
}

__declspec(noinline)
std::vector<bool, std::allocator<bool> >::vector(size_type _Count, const bool& _Val)
	: _Mybase(_Count, _Val)
{	// construct from _Count * _Val
	this->_Mysize = _Count;
}

#include <regex>

// @ 0x10229840 exact
template std::_Parser<const char*, char, std::regex_traits<char> >::_Parser(
	const std::regex_traits<char>&, const char*, const char*,
	std::regex_constants::syntax_option_type);

void use_parser(std::regex_traits<char>& tr, const char* a, const char* b)
{
	std::_Parser<const char*, char, std::regex_traits<char> > p(
		tr, a, b, std::regex_constants::ECMAScript);
}
