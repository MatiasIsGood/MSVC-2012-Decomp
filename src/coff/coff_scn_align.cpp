// Maps a section alignment byte count to its COFF SCN_ALIGN flag.

// @ 0x101219c0 forced 0,1,2,3,4,12,5,6,10,11,14,13,15/7,8,9,16,17,18,19,20,21,22,23,24,25
unsigned long __fastcall coff_scn_align(unsigned int align)
{
    switch (align) {
    case 1:    return 0x100000;
    case 2:    return 0x200000;
    case 4:    return 0x300000;
    case 8:    return 0x400000;
    case 16:   return 0x500000;
    case 32:   return 0x600000;
    case 64:   return 0x700000;
    case 128:  return 0x800000;
    case 256:  return 0x900000;
    case 512:  return 0xa00000;
    case 1024: return 0xb00000;
    case 2048: return 0xc00000;
    case 4096: return 0xd00000;
    case 8192: return 0xe00000;
    default:   __assume(0);
    }
}
