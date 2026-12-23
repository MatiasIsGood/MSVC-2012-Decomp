// @ 0x10163160 open 87% regalloc: the profile build keeps the return slot in ebx and the arguments in edi/esi, hoists no constants (0xfff/0x1f000/0x5000 stay immediates), lays the FPM retry and the both-float size pick out cold, and keeps separate return stores where this build merges them; the EquivType shortcut, FPM guard and Init(&b,...) structure match

enum TyBaseType { TY_BASE_1 = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum FPMOperation { FPM_OP_1C = 0x1c, FPM_OP_24 = 0x24 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)(bits & 0xfff); }
    static bool EquivType(const TupleType &a, const TupleType &b);
    friend TupleType type_aryth(TupleType, TupleType);
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

unsigned char FPMOperationIsAllowed(FPMOperation op);

static __forceinline bool IsFloat(const TupleType &type) { return (type.bits & 0x1f000) == 0x5000; }

extern TupleType g_103ea4d8;

// The thread's block: the reader state sits at offset 8 and holds the module at +0x848.
struct tagMOD { char field_0[0x388]; unsigned char flags_388; };
struct ReaderState { char field_8[0x848]; tagMOD *module; };
struct ThreadBlock { int field_0[2]; ReaderState state; };
extern __declspec(thread) ThreadBlock tls_0;

static __forceinline ReaderState *CurrentState()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

TupleType type_aryth(TupleType a, TupleType b)
{
    if (a.BaseType() == 3 || a.BaseType() == 4) {
        if (b.BaseType() == 3 || b.BaseType() == 4) {
            b.Init(TY_BASE_1, a.size() > b.size() ? a.size() : b.size(), (TyFEAlign)b.size());
            return b;
        }
        return a;
    }
    if (b.BaseType() == 3 || b.BaseType() == 4)
        return b;
    if (!FPMOperationIsAllowed(FPM_OP_1C) && !FPMOperationIsAllowed(FPM_OP_24) &&
        IsFloat(a) && IsFloat(b))
        return g_103ea4d8;
    if (TupleType::EquivType(a, b))
        return a;
    unsigned ca = a.BaseType();
    if (ca == 5) {
        if (!IsFloat(b))
            return a;
        if (a.size() >= b.size())
            return a;
        return b;
    }
    if (IsFloat(b))
        return b;
    unsigned short sa = a.size(), sb = b.size();
    if (sa > sb)
        return a;
    if (sa < sb)
        return b;
    if (ca == 2)
        return a;
    if ((CurrentState()->module->flags_388 & 4) && sa == sb && ca != 6 && ca != 7)
        return a;
    return b;
}
