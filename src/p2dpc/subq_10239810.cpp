// @ 0x10239810 exact
// std::_Bitmap::_Find(unsigned int) const, from <regex>: accelerator-table lookup
// used by the regex matcher (_Node->_Small->_Find).
// The cast to unsigned char is what the original bytes show: c2 narrows the
// mask shift to a byte (mov al,1 / shl al,cl) only when the mask is a byte value.

namespace std {

struct _Bitmap {
    bool _Find(unsigned int _Ch) const;
private:
    unsigned char _Chrs[32];    // one bit per character value
};

bool _Bitmap::_Find(unsigned int _Ch) const
{
    return ((_Chrs[_Ch >> 3] & (unsigned char)(1 << (_Ch & 7))) != 0);
}

}
