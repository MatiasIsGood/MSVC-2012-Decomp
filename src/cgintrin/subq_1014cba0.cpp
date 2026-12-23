// Combine the arguments of an MM intrinsic using the unpack form (cgintrin.obj).
// @ 0x1014cba0 open 3%
struct TupleType {
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
    static bool __fastcall EquivType(TupleType *a, TupleType *b);
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;             // +0x10
    char field_14[0x34];
    unsigned short intrinNum;   // +0x48
};
extern TupleType g_103fa5f4;
extern TupleType g_103fa5f8;
extern TupleType g_103fa5fc;
extern unsigned char g_102faf5c[];

void __fastcall CgiMMCombineArgsUsingUnpack(Tuple *t, Tuple *t2, int op, Tuple **const args)
{
    TupleType type = t->type;
    unsigned short intrin = t2->intrinNum;
    if (TupleType::EquivType(&type, &g_103fa5f4))
        return;
    if (TupleType::EquivType(&type, &g_103fa5f8))
        return;
    if (TupleType::EquivType(&type, &g_103fa5fc))
        return;
    int count = 0;
    int kind = 0;
    (void)kind;
    if (intrin == 0x317) {
        // ...
    } else if (intrin > 0x1ff) {
        if (intrin <= 0x2ae) {
            // ...
        } else if (intrin == 0x30d) {
            int kind = 0x1fa;
            unsigned char *tbl = g_102faf5c;
            count = 4;
            if (*(unsigned *)(tbl + intrin * 0xc) & 0x400)
                return;
        }
    }
    (void)op;
    (void)args;
    (void)kind;
    (void)count;
}
