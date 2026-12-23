// Library template member from p2dpc.obj.
#include <string>
#include <vector>

// @ 0x102293a0 exact
template std::vector<char, std::allocator<char> >::iterator
    std::vector<char, std::allocator<char> >::insert<std::string::iterator>(
        std::vector<char, std::allocator<char> >::const_iterator,
        std::string::iterator, std::string::iterator);
