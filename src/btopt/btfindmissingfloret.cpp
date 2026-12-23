// Finds the next address pattern after `last` that the mask of open bits allows; gives 0 when there is none.
int PosOfHighBit(unsigned __int64);
unsigned __int64 leftShiftOne(unsigned short);
class btopt {
    char field_0[0x40];
    unsigned __int64 valueMask;
    char field_48[0x1ab8];
    unsigned __int64 mask;
    unsigned __int64 found;
    unsigned __int64 step;
    int BtFindMissingFloret(unsigned __int64 first, unsigned __int64 last);
};
// @ 0x10042350 forced 0,1,5,6,7,8,9,11,12,13,10,2,3,4
int btopt::BtFindMissingFloret(unsigned __int64 first, unsigned __int64 last)
{
    if (first != last) {
        unsigned __int64 open = mask;
        unsigned __int64 common = open & last;
        if (common)
            last |= leftShiftOne((unsigned short)PosOfHighBit(common)) - 1;
        unsigned __int64 next = ~open & last;
        if (next >= first) {
            found = (step + next) & valueMask;
            return 1;
        }
        return 0;
    }
    if (mask & first)
        return 0;
    found = (step + first) & valueMask;
    return 1;
}
