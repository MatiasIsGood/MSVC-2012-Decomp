// @ 0x1018d5f0 open 75% regalloc: sret/esi/edi assignment and block order differ from the profiled original (2005 source shape reproduced; TLS split matched with tls_8 + 8) 75%
// TupleType MscGetIntrinReturnType(int) from misc.obj.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) { }
    TupleType(const TupleType &t) : bits(t.bits) { }
};
struct INTRINSIC {
    __int64 flags;
    TupleType type;
    int field_c;
    int field_10;
    int field_14;
};
struct INTRINSICTYPES {
    short number;
    TupleType ret;
    TupleType args[8];
};
extern INTRINSIC g_102e7678[];
extern INTRINSICTYPES g_102e3028[];
extern TupleType g_103e8170;
extern __declspec(thread) char tls_8[];
extern const unsigned short g_10028858[];
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

TupleType __fastcall MscGetIntrinReturnType(int intrin)
{
    if (intrin != 0x17c)
        {
        char *state = tls_8 + 8;
        __assume(state != 0);
        if (*(int *)(state + 0x123ec) != 0 || intrin == 0x21b || intrin == 0x220)
            return TupleType();
        if ((g_102e7678[intrin].flags & 0x20) == 0)
            return g_102e7678[intrin].type;
        int k = 0;
        while (g_102e3028[k].number && g_102e3028[k].number != intrin)
            k++;
        if (g_102e3028[k].number != intrin)
            assert(g_10028858, 0x18ef);
        return g_102e3028[k].ret;
        }
    return g_103e8170;
}
