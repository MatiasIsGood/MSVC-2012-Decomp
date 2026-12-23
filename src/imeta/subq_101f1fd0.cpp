// build: ltcg
// @ 0x101f1fd0 exact
// std::deque<unsigned int>::back() from imeta.obj.
#include <deque>

unsigned int &(std::deque<unsigned int>::*g_back_proto)() = &std::deque<unsigned int>::back;
