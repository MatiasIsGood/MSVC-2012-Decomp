// @ 0x100c6160 open 92%
// WvmEhMakeComCall: build a call to System.Runtime.InteropServices.Marshal.<name>()
// and make its result the definition of dst.
#include <wchar.h>
#pragma intrinsic(wcscmp)

struct tagSYMBOL;
struct tagCORSIG;
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

typedef void (__fastcall *Insert)(Tuple *, Tuple *);

struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[2];
    tagSYM *base;               // 0x0c
    int field_10;               // 0x10
    int field_14;
    Tuple *definition;          // 0x18
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    char field_d[3];
    TupleType type;             // 0x10
    int field_14;
    Tuple *prev;                // 0x18
    int field_1c;
    unsigned short line;        // 0x20
    unsigned short field_22;
    tagSYM *sym;                // 0x24
    int field_28;
    tagSYM *label;              // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeCodeAddr(unsigned long op, tagSYMBOL *sym);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *callee);
};

char *getmem(unsigned pool, unsigned size);
extern const wchar_t g_1001ac90[];
extern const wchar_t g_1001acc8[];
extern const wchar_t g_1001ac90[] = L"GetExceptionPointers";
extern const wchar_t g_1001acc8[] = L"System.Runtime.InteropServices.Marshal";
tagSYMBOL *__fastcall GetCorMethodSym(const unsigned short *, const unsigned short *, char, char *, ...);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);

Tuple *__fastcall WvmEhMakeComCall(Tuple *dst, unsigned short *name, Insert insert, Tuple *where)
{
    unsigned char *sig = (unsigned char *)getmem(0, 5);
    tagSYMBOL *m;
    Tuple *target;
    Tuple *call;

    sig[4] = 8;
    *(int *)sig = 1;
    if (wcscmp((const wchar_t *)name, g_1001ac90) == 0) {
        sig[4] = 0x18;
        *(int *)sig = 1;
    }
    m = GetCorMethodSym((const unsigned short *)g_1001acc8, name, 3, 0, (tagCORSIG *)sig, 0, (char *)name, 0xc, insert, where);
    target = Tuple::MakeCodeAddr(0x505, m);
    call = Tuple::MakeCall(0x545, dst->type, dst, target);
    if (dst->kind == 1) {
        tagSYM *s = dst->sym;
        tagSYM *p = s->base;
        if (p->field_10 == 0)
            s->definition = call;
        else
            SymSetSyDef(s, call);
    }
    return call;
}
