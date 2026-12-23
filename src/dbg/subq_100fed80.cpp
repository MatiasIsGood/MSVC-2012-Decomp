// @ 0x100fed80 open 82%
// DebugInfoClasses::DebugSSymbols::db_compile3(tagMOD *) from dbg.obj: appends the
// module's symbol-table header bytes to the debug buffer.
#include "pool.h"

struct tagMOD {
    char field_0[0x348];
    unsigned char field_348;       // 0x348
    char field_349[0x3f];          // -> 0x388
    unsigned field_388;            // 0x388
    char field_38c[8];             // -> 0x394
    unsigned field_394;            // 0x394
    unsigned field_398;            // 0x398
    char field_39c[8];             // -> 0x3a4
    unsigned short field_3a4;      // 0x3a4
    unsigned short field_3a6;      // 0x3a6
    unsigned short field_3a8;      // 0x3a8
    unsigned short field_3aa;      // 0x3aa
};

struct tagBUFFER {
    void Append(const void *);
    void Append(const char *, unsigned);
    void AppendWord(unsigned);
};

extern int Fcvtcil;
extern int Ltcg;
extern const char COMPILER_NAME[];

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    char field_0[8];
    tagBUFFER *buffer;             // 0x08
    void db_compile3(tagMOD *mod);
};
}

void DebugInfoClasses::DebugSSymbols::db_compile3(tagMOD *mod)
{
    tagBUFFER *buf = (tagBUFFER *)((char *)this + 8);
    unsigned char flags = 0;
    unsigned char flags2 = 0;
    unsigned bits;

    buf->AppendWord(0x3a);
    buf->AppendWord(0x113c);
    bits = mod->field_394;
    if (!(bits & 0x1000))
        flags += 2;
    if (Fcvtcil)
        flags |= 0x10;
    if (Ltcg)
        flags |= 4;
    if (mod->field_398 & 2)
        flags |= 0x80;
    if (bits & 0x10000)
        flags |= 0x20;
    if (bits & 0x2000000)
        flags |= 0x40;
    if (mod->field_388 & 4)
        flags2 |= 1;
    if (bits & 0x20000)
        flags2 |= 2;

    char c = mod->field_348;
    buf->Append(&c);
    buf->Append(&flags);
    buf->Append(&flags2);
    unsigned char zero = 0;
    buf->Append(&zero);
    buf->AppendWord(0xd0);
    buf->AppendWord(mod->field_3a4);
    buf->AppendWord(mod->field_3a6);
    buf->AppendWord(mod->field_3a8);
    buf->AppendWord(mod->field_3aa);
    buf->AppendWord(0x11);
    buf->AppendWord(0);
    buf->AppendWord(0xee66);
    buf->AppendWord(0);
    buf->Append(COMPILER_NAME, 0x22);
}
