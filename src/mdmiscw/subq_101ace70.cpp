// @ 0x101ace70 open 83%
// partial: guard, offset/bias and range check reconstructed; the opcode switch's case-to-short-opcode mapping is guessed from the 2005 pairs (+0xd) and an extra saved register differs
// WvmMdAdjustBranchLength from mdmiscw.obj: a short branch whose target is out of the
// signed-byte range becomes the long form (3 bytes longer); returns 3 when it changed.
// Adapted from the 2005 reference (c2/mdmiscw.c:768) to the 2012 opcode range.
class Tuple;

struct SSR_LABEL {
    char field_0[0x18];
    long offset;                                // +0x18
    char field_1c[0x18];
    unsigned char cls;                          // +0x34
    char field_35[2];
    char *tuplePtr;                             // +0x37 (unaligned pointer)
};

class Tuple {
public:
    char field_0[8];
    unsigned long opcode;                       // +8
    char field_c[0x18];
    unsigned char field_24;                     // +0x24
    char field_25[0xb];
    Tuple *src;                                 // +0x30
    union {
        struct { unsigned long kind; } h;
        struct { void *ssr; } sym;
    } u;
};

unsigned MapOpcode(unsigned opcode);

long __fastcall WvmMdAdjustBranchLength(Tuple **pt, long pos, unsigned char pass, long bias)
{
    Tuple *t = *pt;

    if (t->src->u.h.kind != 4)
        return 0;
    SSR_LABEL *ls = (SSR_LABEL *)t->src->u.sym.ssr;
    if (ls->cls == 3) {
        long off = ls->offset;

        if (ls->tuplePtr[0x24] != pass)
            off += bias;
        if ((unsigned)(off - pos + 0x80) > 0xff) {
            unsigned n;

            switch (t->opcode) {
            case 0x634: n = 0x627; break;
            case 0x635: n = 0x628; break;
            case 0x636: n = 0x629; break;
            case 0x637: n = 0x62a; break;
            case 0x638: n = 0x62b; break;
            case 0x639: n = 0x62c; break;
            case 0x63a: n = 0x62d; break;
            case 0x63b: n = 0x62e; break;
            case 0x63c: n = 0x62f; break;
            case 0x63d: n = 0x630; break;
            case 0x63e: n = 0x631; break;
            case 0x63f: n = 0x632; break;
            case 0x640: n = 0x633; break;
            case 0x6af: n = 0x6ae; break;
            default: return 0;
            }
            t->field_24 += 3;
            t->opcode = MapOpcode(n);
            return 3;
        }
    }
    return 0;
}
