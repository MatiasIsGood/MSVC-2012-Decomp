// @ 0x10239a50 exact
// std::vector<std::sub_match<const char *>, UTCPoolAllocator<8, std::sub_match<const char *> > >::_Grow_to.
#include "pool.h"
#include <regex>
#include <vector>

typedef std::vector<std::sub_match<const char *>,
                   UTCPoolAllocator<8, std::sub_match<const char *> > > Vsub;

// capacity() stays an out-of-line call while max_size() folds to a constant.
template <> __declspec(noinline) Vsub::size_type Vsub::capacity() const {
    return (this->_Myend - this->_Myfirst);
}

template class std::vector<std::sub_match<const char *>,
                           UTCPoolAllocator<8, std::sub_match<const char *> > >;
