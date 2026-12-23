// @ 0x100ee690 open 87%
// CiCreateUnmanagedEntryDataSymbol from cinfo.obj: the "__unep@"/"__m2mep@"/"__mep@<name>"
// data symbol and its initializer record. Shape from the 2005 source (c2/cinfo.c).
#include "pool.h"
#include <string.h>

#pragma pack(push, 1)
struct tagSYMBOL {
    void *vtable;                  // 0x00
    char *name;                    // 0x04
    void *field_8;                 // 0x08
    tagSYMBOL *seg;                // 0x0c
    char field_10[0xc];            // 0x10
    int field_1c;                  // 0x1c
    unsigned flags_20;             // 0x20
    int field_24;                  // 0x24
    unsigned long key;             // 0x28
    char field_2c[9];              // 0x2c
    unsigned char b35;             // 0x35
    char field_36[5];              // 0x36
    unsigned flags_3b;             // 0x3b
    unsigned char b3f;             // 0x3f
    char field_40[0x1d];           // 0x40..0x5c
    unsigned short word5d;         // 0x5d
};
#pragma pack(pop)

struct initil {
    int field_0;                   // 0x00
    initil *field_4;               // 0x04
    int field_8;                   // 0x08
    int field_c;                   // 0x0c
    union { int field_10; unsigned char kind; };  // 0x10
};

enum INIT_TYPE { INIT_TYPE_0 = 0 };

initil *__fastcall new_init(int type);
initil *__fastcall put_init(initil *list, tagSYMBOL *sym);
tagSYMBOL *__fastcall newsym(int type, int pool);
unsigned __fastcall newkey();
unsigned __fastcall SSSetKey(tagSYMBOL *sym, unsigned key);
tagSYMBOL *__fastcall symadd(tagSYMBOL *sym, int);
void __fastcall SsrSegmap(tagSYMBOL *sym, int seg);

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Const;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Data;
extern "C" const char g_10016388[];
extern "C" const char g_10016390[];
extern "C" const char g_1001639c[];

static __forceinline unsigned StrLen(const char *s)
{
    const char *p = s;
    const char *q = p + 1;
    char c;
    do {
        c = *p++;
    } while (c);
    return (unsigned)(p - q);
}

tagSYMBOL *__fastcall CiCreateUnmanagedEntryDataSymbol(tagSYMBOL *s, INIT_TYPE init)
{
    const char *prefix;
    int isConst = 0;
    unsigned size;
    char *name;
    tagSYMBOL *p;
    int sz;
    initil *i1;
    initil *i2;

    int cls = 1;
    sz = 4;
    switch (init) {
    case 2:
        prefix = g_1001639c;
        isConst = cls;
        sz = 8;
        break;
    case 0x14:
        prefix = g_10016390;
        break;
    default:
        prefix = g_10016388;
        break;
    }
    size = StrLen(prefix) + StrLen(s->name) + 1;
    name = (char *)getmem(4, size);
    strcpy_s(name, size, prefix);
    strcat_s(name, size, s->name);
    p = newsym(cls, 4);
    SSSetKey(p, newkey());
    p->flags_3b = (p->flags_3b & 0xffffffe3) | 3;
    p->b3f = (p->b3f & 0xf5) | 4;
    p->name = name;
    p->flags_20 = 0x1a0;
    p->word5d = (unsigned short)cls;
    p->field_1c = 8;
    p->b35 = 0x26;
    {
        unsigned base = (s->flags_3b & 0x1e0) == 0xa0 ? 1 : 4;
        p->flags_3b ^= (p->flags_3b ^ (base << 5)) & 0x1e0;
    }
    p->seg = (isConst ? Const : Data).value;
    SsrSegmap(p, 0);
    i1 = new_init(0);
    i1->field_c = 0;
    i1->field_10 = p->key;
    i2 = new_init(init);
    i2->field_c = 0;
    i2->field_8 = s->key;
    i2->kind = (unsigned char)sz;
    i1->field_4 = i2;
    put_init(i1, p);
    symadd(p, 0);
    return p;
}
