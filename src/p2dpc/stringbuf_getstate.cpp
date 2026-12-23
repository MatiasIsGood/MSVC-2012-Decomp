// std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char>> member from p2dpc.obj.
#include "pool.h"

namespace std {
template<class T> struct char_traits;
template<class E, class Tr, class Alloc> class basic_stringbuf {
private:
    int _Getstate(int mode);
};
} // namespace std

// @ 0x10239990 exact
int std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::_Getstate(int)
{
    return 0;
}
