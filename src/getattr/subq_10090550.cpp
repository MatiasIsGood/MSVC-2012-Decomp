// @ 0x10090550 open 79% type: the 2012 class values beyond the 2005 switch are guessed; the jump-table symbol is $LN30, not g_100905cc
// getattr.obj: the front end's type number of a TupleType word, iltype(TupleType).
// The jump table is indexed by the type class, (bits >> 12) & 0x1f.
class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return bits & 0xfff; }
};

__declspec(noreturn) void __fastcall assert(void *context, unsigned line);
extern void *g_10016780;

int __fastcall iltype(TupleType ty)
{
    switch (ty.BaseType()) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 0xe;
    case 8: return 7;
    case 9: return ty.size() == 0x20 ? 0x14 : 0x13;
    case 0xc:
    case 0xd: return 0xd;
    case 0xe: return ty.size() == 0x20 ? 0x15 : 0x12;
    case 0xf: return ty.size() == 0x20 ? 0x16 : 0x11;
    default: assert(g_10016780, 0x30a);
    }
}
