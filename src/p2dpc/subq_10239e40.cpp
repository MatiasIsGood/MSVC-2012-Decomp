// @ 0x10239e40 open 89% type: the original's older <vector> passes _Count first on the stack and keeps _Xlen and _Vb_const_iterator::operator+= as calls; the shipped header declares (_Where, _Count) and inlines both
// std::vector<bool>::_Insert_x from p2dpc.obj.
#include <vector>

template class std::vector<bool>;
