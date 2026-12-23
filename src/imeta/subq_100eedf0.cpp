// @ 0x100eedf0 open 92% layout: the 2005 body of this function is in the 2005 tree (imeta.c 10b64c50); the 2012 signature adds int *pAlign and the switch on the element type (jump table, 0x1e entries) is reproduced, but the profiled original puts 259 of 511 bytes in the cold area while this build keeps them hot, and it keeps scope in ebx instead of spilling it
enum CorElementType { ELEMENT_TYPE_END = 0x00 };

struct tagCILMETASCOPE;
struct tagCORSIG {
    unsigned long size;
    unsigned char data[1];
};

unsigned long CorSigUncompressData(const unsigned char *, unsigned long *);
unsigned long CorSigUncompressToken(const unsigned char *, unsigned *);
unsigned long IMetaSkipSigModifier(const unsigned char *, unsigned long);
unsigned int IMetaGetClassSize(tagCILMETASCOPE *, unsigned long, int *);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
extern const unsigned short *g_1003a830;

// c2 type class and size of a signature's element type; returns 1 when it is a scalar
int __fastcall IMetaConvertCorElemType(tagCILMETASCOPE *scope, const unsigned char *sig, unsigned long cb,
                                       unsigned int *pKind, unsigned int *pSize, int *pAlign)
{
    unsigned long skip = IMetaSkipSigModifier(sig, cb);
    unsigned long et = 0, n;
    n = CorSigUncompressData(sig + skip, &et);
    switch (et) {
    case 0x01: *pKind = 7; *pSize = 0; return 1;          // VOID
    case 0x02: *pKind = 2; *pSize = 1; return 1;          // BOOLEAN
    case 0x03: *pKind = 2; *pSize = 2; return 1;          // CHAR
    case 0x04: *pKind = 1; *pSize = 1; return 1;          // I1
    case 0x05: *pKind = 1; *pSize = 2; return 1;          // U1
    case 0x06: *pKind = 1; *pSize = 4; return 1;          // I2
    case 0x07: *pKind = 2; *pSize = 4; return 1;          // U2
    case 0x08: *pKind = 1; *pSize = 8; return 1;          // I4
    case 0x09: *pKind = 2; *pSize = 8; return 1;          // U4
    case 0x0a: case 0x18: *pKind = 1; *pSize = 4; return 1;
    case 0x0b: case 0x19: *pKind = 2; *pSize = 4; return 1;
    case 0x0c: *pKind = 5; *pSize = 4; return 1;          // R4
    case 0x0d: *pKind = 5; *pSize = 8; return 1;          // R8
    case 0x0e: *pKind = 0xc; *pSize = 4; return 0;        // STRING
    case 0x0f: case 0x10: case 0x1b: *pKind = 3; *pSize = 4; return 0;
    case 0x13: case 0x15: case 0x1e: *pKind = 0xe; *pSize = 0; return 0;
    case 0x12: case 0x14: case 0x1c: case 0x1d: *pKind = 0xc; *pSize = 4; return 0;
    case 0x11: {                                        // VALUETYPE
        unsigned token;
        *pKind = 6;
        CorSigUncompressToken(sig + skip + n, &token);
        *pSize = IMetaGetClassSize(scope, token, pAlign);
        return 0;
    }
    case 0x16: *pKind = 6; *pSize = 8; return 0;         // TYPEDBYREF
    default:
        assert(g_1003a830, 0xc99);
    }
    return 0;
}
