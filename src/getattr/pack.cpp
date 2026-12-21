// getattr.obj: parse a packed length into a TupleType.

enum TyBaseType { PackedBase = 6 };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
    friend TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
public:
    unsigned bits;
    ~TupleType() {}
};

extern const TupleType g_103e7378;
extern const TupleType g_103e737c;
extern const TupleType g_103e7380;
extern const TupleType g_103e7384;
extern const TupleType g_103e7388;
extern const TupleType g_103e738c;
extern const TupleType g_103e7390;

// @ 0x101c2b90 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
TupleType ParsePackLength(unsigned long n, unsigned short b, unsigned short c)
{
    TupleType init;
    TupleType result = g_103e7378;
    switch (n) {
    case 16: result = g_103e737c; break;
    case 17: result = g_103e7380; break;
    case 18: result = g_103e7384; break;
    case 29: result = g_103e7388; break;
    case 30: result = g_103e738c; break;
    case 31: result = g_103e7390; break;
    case 8:
        init.Init(PackedBase, 8, DefaultAlign);
        result = init;
        break;
    }
    (void)b; (void)c;
    return result;
}
