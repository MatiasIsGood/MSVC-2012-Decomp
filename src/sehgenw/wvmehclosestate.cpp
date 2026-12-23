// build: ltcg
// Closes an exception state at the instruction before a tuple by inserting the fault that ends its try.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    unsigned short line;
    short field_22;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    struct EhLink *link;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *FindPrevLabelOrInstr(Tuple *);
};
#include "accessors.h"
CHECKED_READ(line)
struct tagFUNC { char field_0[0x48]; int field_48; };
struct _eh_info {
    char field_0[0x10];
    unsigned flags;
    int field_14;
    int state;
    char field_1c[0x18];
    tagFUNC *func;
};
struct TRYNEST { TRYNEST *next; Tuple *tryTuple; };
// The standalone LTCG link places this part of the thread block at +0x60.
struct TLS0 {
    char field_60[0xdcb0 - 0x60];
    int line0;
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;
    char field_dcc0[0xdccc - 0xdcc0];
    tagFUNC *func;
    char field_dcd0[0x12994 - 0xdcd0];
    int *open;
    int field_12998;
    TRYNEST *nest;
};
extern __declspec(thread) TLS0 tls_60;
_eh_info *get_ehinfo(int);
Tuple *WvmEhMakeFault(tagFUNC *, Tuple *);
int WvmTCState();
Tuple *WvmEhSetDtorFlag(_eh_info *, int, void (*)(Tuple *, Tuple *), Tuple *);
__declspec(noinline) void WvmPopTryNest()
{
    tls_60.nest = tls_60.nest->next;
}

static __forceinline TLS0 *State()
{
    TLS0 *state = &tls_60;
    __assume(state != 0);
    return state;
}
// @ 0x10182ef0 forced 0,1,2,3,4,5,8,9,10/6,7
int WvmEhCloseState(int state, Tuple *t)
{
    _eh_info *info = get_ehinfo(state);
    if (info->func && !(info->flags & 0x400)) {
        do
            t = Tuple::FindPrevLabelOrInstr(t);
        while (t->kind == 0x1a);
        State()->line = t->line;
        unsigned short line = t->line;
        if (line)
            tls_60.line0 = line + tls_60.func->field_48;
        if ((info->flags & 0x2000) && info->state < WvmTCState())
            WvmEhSetDtorFlag(info, 1, Tuple::InsertAfter, t);
        else {
            Tuple *tryTuple = tls_60.nest->tryTuple;
            WvmPopTryNest();
            Tuple::InsertAfter(t, WvmEhMakeFault(info->func, tryTuple));
            tls_60.open[state] = 0;
        }
    }
    return info->state;
}
