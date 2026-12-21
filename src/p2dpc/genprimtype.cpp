// build: /Zc:wchar_t-
__declspec(noreturn) void assert(const unsigned short *, int);
class TupleType { public: unsigned value; };
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
    };
protected:
    char pad[0x18];
    TextBuffer text;
    void GenPrimType(TupleType);
    void GenCond(unsigned char, int);
};

// @ 0x10232350 forced 0,1,2,3,4,5,6,7,8,19,20,9,10,11,12,13,14,15,16,17,18
void DPCCodeEmitter::GenPrimType(TupleType t)
{
    switch (t.value) {
    case 0x1001: case 0x1004: case 0x1008: case 0x9000:
        text.Append("int"); break;
    case 0x2001: case 0x2004: case 0x2008: case 0x3004: case 0x3008: case 0x6001: case 0x6004:
        text.Append("uint"); break;
    case 0x5004: text.Append("float"); break;
    case 0x5008: text.Append("double"); break;
    default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x1431);
    }
}

// @ 0x1022ef50 forced 0,1,2,3,4,5,6,7,8,15,9,10,11,12,13,14
void DPCCodeEmitter::GenCond(unsigned char op, int invert)
{
    if (!invert) {
        switch (op) {
        case 1: text.Append("=="); break;
        case 2: text.Append("!="); break;
        case 3: case 7: text.Append("<"); break;
        case 4: case 8: text.Append(">"); break;
        case 5: case 9: text.Append("<="); break;
        case 6: case 10: text.Append(">="); break;
        default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x16e8);
        }
    } else {
        switch (op) {
        case 2: text.Append("=="); break;
        case 1: text.Append("!="); break;
        case 3: case 7: text.Append(">="); break;
        case 4: case 8: text.Append("<="); break;
        case 5: case 9: text.Append(">"); break;
        case 6: case 10: text.Append("<"); break;
        default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x1704);
        }
    }
}
