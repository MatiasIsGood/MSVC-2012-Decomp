// Fixups for 64-bit machine code.
// @ 0x10252b20 forced order 0 2 < 3; order 0 4 < 3
struct tagSYMBOL;
unsigned short __fastcall coff_GetFixOffsetType(tagSYMBOL *, unsigned short);

class DATABUF {
public:
    void __thiscall FixX8664Offset(unsigned long a, tagSYMBOL *sym);
    void __thiscall Fixup(unsigned long a, tagSYMBOL *sym, unsigned short t);
};

void __thiscall DATABUF::FixX8664Offset(unsigned long a, tagSYMBOL *sym)
{
    unsigned short t = coff_GetFixOffsetType(sym, 1);
    Fixup(a, sym, t);
}
