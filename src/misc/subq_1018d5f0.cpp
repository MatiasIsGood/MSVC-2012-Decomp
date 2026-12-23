// The return type of an intrinsic.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
};
struct INTRINATTR {
    __int64 flags;
    TupleType type;
    int field_10;
    int field_14;
    int field_18;
};
struct DIFFARG {
    short intrin;
    unsigned short pad;
    TupleType ret;
    TupleType args[8];
};
extern const INTRINATTR Intrin_attrs[];
extern const DIFFARG Diff_arg_intrinsics[];
extern TupleType g_103e8170;
extern __declspec(thread) int tls_123f4;
extern const unsigned short g_10028858[];
__declspec(noreturn) void assert(const unsigned short *file, int line);

// @ 0x1018d5f0 open 72%
TupleType __fastcall MscGetIntrinReturnType(int intrin)
{
    if (intrin == 0x17c)
        return g_103e8170;
    if (tls_123f4 != 0 || intrin == 0x21b || intrin == 0x220)
        return TupleType();
    if (!(Intrin_attrs[intrin].flags & 0x20))
        return Intrin_attrs[intrin].type;
    int i = 0;
    while (Diff_arg_intrinsics[i].intrin && Diff_arg_intrinsics[i].intrin != intrin)
        i++;
    if (Diff_arg_intrinsics[i].intrin != intrin)
        assert(g_10028858, 0x18ef);
    return Diff_arg_intrinsics[i].ret;
}
