// build: /Zc:wchar_t-
__declspec(noreturn) void assert(const unsigned short *, int);
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
    };
protected:
    char pad[0x18];
    TextBuffer text;
    void GenOperator(unsigned long);
};

// @ 0x10232230 forced 0,1,2,3,18,4,5,6,7,8,9,10,11,12,13,14,15,16,17
void DPCCodeEmitter::GenOperator(unsigned long op)
{
    switch (op) {
    case 0x50d: case 0x50f: case 0x510: case 0x514: case 0x517: case 0x525:
        break;
    case 0x515: text.Append("~"); break;
    case 0x516: case 0x52d: text.Append("-"); break;
    case 0x52c: text.Append("+"); break;
    case 0x52e: text.Append("*"); break;
    case 0x530: text.Append("<<"); break;
    case 0x531: text.Append("&"); break;
    case 0x532: text.Append("|"); break;
    case 0x533: text.Append("^"); break;
    case 0x534: text.Append("/"); break;
    case 0x535: text.Append("%"); break;
    case 0x537: text.Append(">>"); break;
    case 0x53d: case 0x53f: case 0x540: case 0x541:
    case 0x542: case 0x543: case 0x544:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x1748);
    case 0x524: case 0x528: case 0x545: case 0x546: case 0x547:
    case 0x550: case 0x552: case 0x553:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x1753);
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x1757);
    }
}
