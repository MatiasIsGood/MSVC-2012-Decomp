// @ 0x10151120 open 67% regalloc: frame (0x4 vs 0x10) and the case-block order/layout differ; the profile moved most of the switch's return blocks cold
// CgiMMPickBaseType: the base type an MMX/SSE intrinsic works on (cgintrin.obj).
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) { }
    TupleType(const TupleType &t) : bits(t.bits) { }
    static bool EquivType(const TupleType &a, const TupleType &b);
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned field_c;
    TupleType type;              // 0x10
    char field_14[4];
    Tuple *prev;                 // 0x18
    char field_1c[0x14];
    Tuple *src;                  // 0x30
    Tuple *dst;                  // 0x34
    char field_38[0x10];
    unsigned short intrinNum;    // 0x48
};
struct IntrinsicInfo { unsigned flags, field_4, field_8; };
extern const IntrinsicInfo g_102faf5c[];
extern TupleType g_103fa5d4, g_103fa5d8, g_103fa5e0, g_103fa5e4, g_103fa5e8, g_103fa5ec,
    g_103fa5f0, g_103fa5f4, g_103fa5f8, g_103fa5fc;
extern TupleType g_103e7368, g_103e736c, g_103e7370;

TupleType __fastcall CgiMMPickBaseType(Tuple *t, int n, Tuple **const args)
{
    TupleType result;
    switch (t->intrinNum) {
    case 0x323:
    case 0x613:
    case 0x913:
        return g_103fa5d8;
    case 0x326:
    case 0x910:
        return g_103fa5f8;
    case 0x7eb:
    case 0xaf0:
        return g_103fa5e4;
    case 0x7ec:
    case 0xab3:
    case 0xab4:
        return g_103fa5e8;
    case 0x80d:
        return g_103fa5f4;
    case 0x80f:
        return g_103fa5d4;
    case 0x911:
        result = g_103fa5e0;
        return result;
    case 0x813:
        return g_103fa5f0;
    case 0xb04:
    case 0xb05:
        return g_103fa5fc;
    case 0x811: {
        Tuple *s = t->src;
        if (!s)
            return g_103fa5ec;
        unsigned size = 0x10;
        TupleType *pt = &s->type;
        unsigned v = pt->bits;
        unsigned base = (v >> 0xc) & 0x1f;
        do {
            if (base != 0xf && !TupleType::EquivType(*pt, g_103e7370)
                && !TupleType::EquivType(*pt, g_103e736c) && !TupleType::EquivType(*pt, g_103e7368)) {
                unsigned masked = v & 0xfff;
                if ((base == 0xc || base == 0xd || base == 0xe) && masked <= size)
                    return *pt;
            }
            s = s->next;
            if (!s)
                break;
            pt = &s->type;
            v = pt->bits;
            base = (v >> 0xc) & 0x1f;
        } while (s);
        return g_103fa5ec;
    }
    default: {
        const IntrinsicInfo &info = g_102faf5c[t->intrinNum];
        TupleType tt = t->type;
        if (info.flags & 0x2c800)
            result.bits = info.field_4;
        else if (TupleType::EquivType(tt, g_103fa5ec))
            result = tt;
        else
            result = tt;
        return result;
    }
    }
}
