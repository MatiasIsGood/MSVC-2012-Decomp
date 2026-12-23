// @ 0x10228650 forced 0,2,1,3; inline ??9?$_Vb_const_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@std@@QBE_NABV01@@Z no; inline ?_Inc@?$_Vb_const_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@std@@QAEXXZ no
#include <algorithm>
#include <vector>

// std::fill over a std::vector<bool> keeps _Fill out of line in the original.
void FillBoolVector(std::vector<bool> &bits, bool value)
{
    std::fill(bits.begin(), bits.end(), value);
}
