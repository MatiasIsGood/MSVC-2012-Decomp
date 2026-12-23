// Size estimates for the two ways of lowering a switch.
// @ 0x10254150 exact
unsigned long __fastcall SwMdJumpTableSize(long a1, unsigned long a2, unsigned int a3)
{
    unsigned long n = a2 * 4;
    unsigned long r = a3 < 0x100 ? a2 + 4 * (a3 + 4) : n;
    if (a2 > 0x1fffffff)
        return 0x1fffffff;
    unsigned long v = n < r ? n : r;
    unsigned long b = (unsigned char)a2;
    return v + 0x22 + ((b - a2) != 0 ? 3 : 0);
}
