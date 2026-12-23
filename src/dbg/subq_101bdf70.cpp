// @ 0x101bdf70 exact
#include <vector>
#include <iterator>

typedef std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<unsigned long> > > VCI;

template<> __declspec(noinline) bool VCI::operator==(const VCI &_Right) const
{
    return (this->_Ptr == _Right._Ptr);
}

typedef std::vector<unsigned long>::iterator VI;
typedef std::move_iterator<VI> MI;

template bool MI::_Equal<VI>(const MI &) const;
