// @ 0x100c6160 open 75% inline: wcscmp not inlined (original inlines the CRT loop), MakeCall's where/insert/0xc args pushed after instead of before GetCorMethodSym; frame needs align pad 75%
// WvmEhMakeComCall from sehgenw.obj: call Marshal.<name>() into dst, inserted by insert at
// where (2005 reference sehgenw.c). name == "GetExceptionPointers" returns an IntPtr:
// signature element 0x18 instead of 8.
#include <wchar.h>

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(unsigned b) : bits(b) {}
};

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeCall(unsigned long, Tuple *, TupleType, Tuple *, unsigned char,
                           void (*)(Tuple *, Tuple *), Tuple *);
};

struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;                                // 0x18
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};

extern unsigned short g_1001ac90[];             // L"GetExceptionPointers"
extern unsigned short g_1001acc8[];             // L"System.Runtime.InteropServices.Marshal"
tagSYMBOL *__cdecl GetCorMethodSym(unsigned short *cls, unsigned short *name, int, int, unsigned char *sig, int);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
char *__fastcall getmem(unsigned pool, unsigned size);

Tuple *__fastcall WvmEhMakeComCall(Tuple *dst, unsigned short *name,
                                  void (*insert)(Tuple *, Tuple *), Tuple *where)
{
    unsigned char *sig = (unsigned char *)getmem(0, 5);
    tagSYMBOL *m;
    Tuple *target;
    Tuple *call;

    sig[4] = 8;
    *(int *)sig = 1;
    if (wcscmp((const wchar_t *)name, (const wchar_t *)g_1001ac90) == 0) {
        sig[4] = 0x18;
        *(int *)sig = 1;
    }
    m = GetCorMethodSym(g_1001acc8, name, 3, 0, sig, 0);
    target = Tuple::MakeCodeAddr(0x505, m);
    call = Tuple::MakeCall(0x545, dst, dst->type, target, 0xc, insert, where);
    if (dst->kind == 1) {
        tagSYM *s = dst->sym;
        tagSYMLINK *p = s->owner;
        if (p->field_10 == 0)
            s->def = call;
        else
            SymSetSyDef(s, call);
    }
    return call;
}
