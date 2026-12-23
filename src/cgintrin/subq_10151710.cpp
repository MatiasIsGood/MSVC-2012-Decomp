// @ 0x10151710 open 79%
// Changes a floating-point intrinsic tuple into a call of its library function:
// picks the library name by intrinsic number and lowers the new call.

struct SSR;
class Tuple {
public:
    void *field_0;                                 // 0x00
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    unsigned char flags;                           // 0x0d
    char field_e[2];
    unsigned type;                                 // 0x10
    char field_14[4];
    Tuple *prev;                                   // 0x18
    char field_1c[0x14];
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    char field_38[0x10];
    unsigned short intrinNum;                      // 0x48
};

extern char g_102e7684[];
extern SSR g_1003ee14, g_1003ee1c, g_1003ee24, g_1003ee2c, g_1003ee34;
extern SSR g_1001b2c0, g_1001b2c8;
extern SSR *g_1001cd00, *g_1001cd18;

Tuple *__fastcall ReverseList(Tuple *list);
SSR *__fastcall libentry(SSR *lib, int, unsigned long);
Tuple *__fastcall MakeUserAddr(SSR *lib);
Tuple *__fastcall ChangeToCall(Tuple *t, unsigned long kind, Tuple *addr, unsigned char);
Tuple *__fastcall LoLowerCall(Tuple *t);

Tuple *__fastcall CgiChangeToCall(Tuple *t)
{
    SSR *lib;
    switch (t->intrinNum) {
    case 0xa4:
        lib = &g_1003ee14;
        break;
    case 0xa5:
        lib = &g_1001b2c0;
        break;
    case 0xa7:
        lib = &g_1003ee24;
        break;
    case 0xaa:
        lib = &g_1001b2c8;
        break;
    case 0x34c:
        lib = &g_1003ee1c;
        break;
    case 0x34d:
        lib = &g_1003ee34;
        break;
    case 0x34f:
        lib = &g_1003ee2c;
        break;
    case 0x5fd:
        lib = g_1001cd18;
        break;
    case 0xbb2:
        lib = g_1001cd00;
        break;
    default:
        lib = *(SSR **)(g_102e7684 + t->intrinNum * 0x18);
        break;
    }
    t->src = ReverseList(t->src);
    SSR *entry = libentry(lib, 0, 0);
    Tuple *ua = MakeUserAddr(entry);
    Tuple *call = ChangeToCall(t, 0x18, ua, 0);
    LoLowerCall(call);
    return call;
}
