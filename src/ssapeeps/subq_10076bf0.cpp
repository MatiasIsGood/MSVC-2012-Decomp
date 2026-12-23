// Runs the SSA peephole patterns over a function, repeating while something changed.

class Tuple;

class Tuple {
public:
    Tuple *prev;              // 0x00
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    unsigned char iflags;     // 0x0d
    char field_0e[2];
    unsigned field_10;        // 0x10
    char field_14[8];
    unsigned char field_1c;   // 0x1c
    char field_1d[3];
    unsigned short field_20;  // 0x20
    char field_22[2];
    struct tagSYM *sym;       // 0x24
    char field_28[8];
    Tuple *src;               // 0x30
    Tuple *field_34;          // 0x34
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;             // 0x1c
    Tuple *end;               // 0x20
};

struct tagFGRAPH {
    tagBLOCK *first;          // 0x00
    tagBLOCK *last;           // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFGRAPH *fg;            // 0x08
    char field_c[0x34];
    int field_40;             // 0x40
};

struct tagSYM {
    char field_0[0x10];
    unsigned field_10;        // 0x10
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];

int __fastcall PpSsaForwardHighZero(Tuple *t, Tuple **out);
int __fastcall PpSsaLea(Tuple *t, Tuple **out);
int __fastcall PpSsaTryRewriteLea(Tuple *t, Tuple **out);
int __fastcall PpSsaSplitComplexLea(Tuple *t, Tuple **out);
int __fastcall PpSsaRetargetAddImmed(Tuple *t, Tuple **out);
int __fastcall PpSsaHoistAddImmed(Tuple *t, Tuple **out);
int __fastcall PpSsaMov(Tuple *t, Tuple **out);
int __fastcall PpSsaMovIndir(Tuple *t, Tuple **out);
int __fastcall PpSsaTryRemoveMOV(Tuple *t, Tuple **out);
int __fastcall PpSsaMoveUseUp(Tuple *t, Tuple **out);
int __fastcall PpSsaMovMinusOne(Tuple *t, Tuple **out);
int __fastcall PpSsaMovZero(Tuple *t, Tuple **out);
int __fastcall PpSsaALUToLea(Tuple *t, Tuple **out);
int __fastcall PpSsaSwapMovs(Tuple *t);
int __fastcall PpSsaRegCopy(Tuple *t, Tuple **out);
int __fastcall PpSsaIndirLoad(Tuple *t, Tuple **out);
int __fastcall PpSsaIndirStore(Tuple *t, Tuple **out);
int __fastcall PpSsaCmp(Tuple *t, Tuple **out);
int __fastcall PpSsaExtraCompare(Tuple *t, Tuple **out);
int __fastcall PpSsaLengthenCompare(Tuple *t, Tuple **out);
int __fastcall PpSsaAddReg(Tuple *t, Tuple **out);
int __fastcall PpSsaAddImmed(Tuple *t, Tuple **out);
int __fastcall PpSsaMovAddToLea(Tuple *t, Tuple **out);
int __fastcall PpSsaTest(Tuple *t, Tuple **out);
int __fastcall PpSsaSrcTest(Tuple *t, Tuple **out);
int __fastcall PpSsaSubToCmp(Tuple *t, Tuple **out);
int __fastcall PpSsaSignZeroExtendProp(Tuple *t, Tuple **out);
int __fastcall PpSsaTrySignExtendA(Tuple *t, Tuple **out);
int __fastcall PpSsaSignExtend(Tuple *t, Tuple **out);
int __fastcall PpSsaExtendByteToWord(Tuple *t, Tuple **out);
int __fastcall PpSsaMovzxd(Tuple *t, Tuple **out);
int __fastcall PpSsaMOVZX(Tuple *t, Tuple **out);
int __fastcall PpSsaSar(Tuple *t, Tuple **out);
int __fastcall PpSsaShl(Tuple *t, Tuple **out);
int __fastcall PpSsaFoldShl(Tuple *t, Tuple **out);
int __fastcall PpSsaXOR(Tuple *t, Tuple **out);
int __fastcall PpSsaXADD(Tuple *t, Tuple **out);
int __fastcall PpSsaExtract(Tuple *t, Tuple **out);
int __fastcall PpSsaFoldMemOpEq(Tuple *t, Tuple **out);
int __fastcall PpSsaVmread(Tuple *t, Tuple **out);
int __fastcall PpSsaVM(Tuple *t, Tuple **out);
int __fastcall EquivType(unsigned *a, unsigned *b);

// @ 0x10076bf0 open 13% partial: skeleton only (block/tuple walk, per-opcode dispatch, a few PpSsa* calls); the hundreds of peephole cases and the jump-table dispatch are not reconstructed 13%
void __fastcall SsaPeepIterations(tagFUNC *f)
{
    int iter = 0;

    for (;;) {
        tagBLOCK *firstBlk = f->fg->first;
        Tuple *start = firstBlk->first;
        Tuple *t = f->fg->last->end->next;
        int changed = 0;

        for (; t != start; t = t->next) {
            Tuple *out = 0;
            int r = 0;

            if ((t->iflags & 1) == 0)
                continue;
            *(unsigned *)(tls_0 + 0xdcbc) = t->field_20;
            if (t->field_20 != 0)
                *(unsigned *)(tls_0 + 0xdcb0) = t->field_20 + f->field_40;
            switch (t->opcode) {
            case 0x13b:
                r = PpSsaMov(t, &out);
                if (!r)
                    r = PpSsaMovIndir(t, &out);
                if (!r)
                    r = PpSsaTryRemoveMOV(t, &out);
                if (!r)
                    r = PpSsaMoveUseUp(t, &out);
                if (!r)
                    r = PpSsaMovMinusOne(t, &out);
                if (!r)
                    r = PpSsaMovZero(t, &out);
                if (!r)
                    r = PpSsaALUToLea(t, &out);
                if (!r)
                    PpSsaSwapMovs(t);
                break;
            case 0x345:
                if ((t->field_10 & 0xfff) < 0x10 && t->field_34->kind == 1 && t->src->kind == 1)
                    changed = PpSsaRegCopy(t, &out);
                break;
            case 0x160:
            case 0x161:
            case 0x162:
            case 0x15b:
            case 0x15c:
            case 0x15d:
                r = PpSsaSignZeroExtendProp(t, &out);
                if (!r) {
                    r = PpSsaTrySignExtendA(t, &out);
                    if (!r)
                        r = PpSsaSignExtend(t, &out);
                }
                if (r && out != 0) {
                    changed = 1;
                    t = out;
                }
                break;
            case 0x1b2:
                if (PpSsaForwardHighZero(t, &out))
                    r = 1;
                break;
            case 0x15:
                break;
            default:
                if (t->opcode >= 0x77 && t->opcode <= 0x165)
                    r = PpSsaLea(t, &out);
                else if (t->opcode >= 0x13c && t->opcode <= 0x15f)
                    r = PpSsaCmp(t, &out);
                break;
            }
            if (r)
                changed = 1;
        }
        iter++;
        if (changed == 0 || iter >= 4)
            return;
    }
}
