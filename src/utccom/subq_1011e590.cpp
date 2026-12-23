// @ 0x1011e590 open 8%
// utccom.obj: CCOFF::XCOFFSymTabRW::GetCOFFSymRW - reads one COFF symbol by index
// under the global symbol-table lock. 312 bytes with an SEH frame and an SRW lock;
// only the signature is reconstructed here. The 2005 compiler has the same function.
struct ICOFFSymRW;

class CCOFF {
public:
    class XCOFFSymTabRW {
    public:
        virtual long __stdcall GetCOFFSymRW(unsigned long index, ICOFFSymRW **out);
    };
};

long __stdcall CCOFF::XCOFFSymTabRW::GetCOFFSymRW(unsigned long index, ICOFFSymRW **out)
{
    (void)index;
    if (out == 0)
        return -1;
    *out = 0;
    return 0;
}
