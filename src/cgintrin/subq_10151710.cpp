// CgiChangeToCall from cgintrin.obj: turns an intrinsic with no inline expansion into a call of
// its library function (2005: c2/cgintrin.c line 3708).
#include "pool.h"

struct tagSYM;
class Tuple;

class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    int line;                       // 0x20
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char field_38[0x10];
    unsigned short intrin;          // 0x48
    static Tuple *MakeUserAddr(tagSYM *);
    static Tuple *ChangeToCall(Tuple *, int, Tuple *);
};

struct MathIncludeEntry {
    char *name;                     // 0x00
    char pad_04[0x14];
};

extern MathIncludeEntry g_102e7684[];
extern char g_1001b2c0[];
extern char g_1001b2c8[];
extern char g_1003ee14[];
extern char g_1003ee1c[];
extern char g_1003ee24[];
extern char g_1003ee2c[];
extern char g_1003ee34[];
extern char *g_1001cd00;
extern char *g_1001cd18;

tagSYM *__fastcall libentry(char *, int, int);
Tuple *__fastcall ReverseList(Tuple *);
Tuple *__fastcall LoLowerCall(Tuple *);

// @ 0x10151710 open 78%
Tuple *__fastcall CgiChangeToCall(Tuple *t)
{
    unsigned short intr = t->intrin;
    char *name;
    switch (intr) {
    case 0xa4: name = g_1003ee14; break;
    case 0xa5: name = g_1001b2c0; break;
    case 0xa7: name = g_1003ee24; break;
    case 0xaa: name = g_1001b2c8; break;
    case 0x34c: name = g_1003ee1c; break;
    case 0x34d: name = g_1003ee34; break;
    case 0x34f: name = g_1003ee2c; break;
    case 0x5fd: name = g_1001cd18; break;
    case 0xbb2: name = g_1001cd00; break;
    default:
        t->src = ReverseList(t->src);
        name = g_102e7684[intr].name;
        break;
    }
    tagSYM *lib = libentry(name, 0, 0);
    Tuple *c = Tuple::ChangeToCall(t, 0x18, Tuple::MakeUserAddr(lib));
    LoLowerCall(c);
    return c;
}
