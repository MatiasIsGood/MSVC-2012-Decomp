// WvmMdAdjustBranchLength: widen a branch opcode to its long form when the displacement no longer fits.
struct initil {
    char field_0[0x24];
    unsigned char field_24;  // 0x24
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x18];
    int field_18;            // 0x18
    char field_1c[0x18];
    unsigned char field_34;  // 0x34
    char field_35[2];
    initil *field_37;        // 0x37
};
#pragma pack(pop)
class Tuple {
public:
    void *vtable;            // 0x00
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    char field_d[0x17];
    union {
        unsigned char field_24;  // 0x24
        tagSYM *sym;
    };
    char field_28[8];
    Tuple *src;              // 0x30
};
unsigned long __fastcall MapOpcode(unsigned long);

// @ 0x101ace70 open 95%
long __fastcall WvmMdAdjustBranchLength(Tuple **pt, long offset, unsigned char cc, long delta)
{
    Tuple *t = *pt;
    Tuple *s = t->src;
    if (s->kind == 4) {
        tagSYM *sym = s->sym;
        if (sym->field_34 == 3) {
            unsigned disp = sym->field_18;
            if (sym->field_37->field_24 != cc)
                disp += delta;
            disp -= offset;
            if ((unsigned long)(disp + 0x80) > 0xff) {
                unsigned long op;
                switch (t->opcode) {
                case 0x6af:
                    op = 0x6af;
                    break;
                case 0x634:
                    op = 0x627;
                    break;
                case 0x635:
                    op = 0x628;
                    break;
                case 0x636:
                    op = 0x62b;
                    break;
                case 0x637:
                    op = 0x633;
                    break;
                case 0x638:
                    op = 0x629;
                    break;
                case 0x639:
                    op = 0x6ae;
                    break;
                case 0x63a:
                    op = 0x62a;
                    break;
                case 0x63b:
                    op = 0x62f;
                    break;
                case 0x63c:
                    op = 0x62c;
                    break;
                case 0x63d:
                    op = 0x630;
                    break;
                case 0x63e:
                    op = 0x62d;
                    break;
                case 0x63f:
                    op = 0x631;
                    break;
                case 0x640:
                    op = 0x62e;
                    break;
                case 0x641:
                    op = 0x632;
                    break;
                default:
                    return 0;
                }
                t->opcode = MapOpcode(op);
                t->field_24 += 3;
                return 3;
            }
        }
    }
    return 0;
}
