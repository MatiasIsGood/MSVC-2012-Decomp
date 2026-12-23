// Library template member from p2dpc.obj: vector<char> range ctor from string iterators.
#include <string>
#include <vector>

// @ 0x10226390 exact
typedef std::_String_iterator<std::_String_val<std::_Simple_types<char> > > _Siter;

template std::vector<char>::vector(_Siter, _Siter, void **);
