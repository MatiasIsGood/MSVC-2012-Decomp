// @ 0x10143220 open 32% partial: only the dispatch skeleton and the typecheck/cond-compare prologue of each instruction were adapted from the 2005 source (MSVC-2005-Decomp/c2/sizeopt.c:95); the 0x28d / 0x2aa / 0x2b0 rewrite cases, the tmp-unary/volatile replacement path, the sign-extension flags and the profiled cold blocks are not reconstructed; registers and Tuple field offsets differ
// Forward pass of the size peephole: known-zero high bits of every result, compare shrinking and
// redundant converts (sizeopt.obj).
struct tagBLOCK;
class Tuple;

class Tuple {
public:
    void *vtable;            // +0
    Tuple *next;             // +4
    int opcode;              // +8
    unsigned char kind;      // +c
    unsigned char flags;     // +d
    unsigned char field_e;   // +e
    unsigned char condition; // +f
    int f10, f14;            // +10 +14
    Tuple *prev;             // +18
    int f1c, f20;            // +1c +20
    int f24, f28, f2c;        // +24 +28 +2c
    Tuple *src;              // +30
    Tuple *dst;              // +34
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;            // +0x1c
    Tuple *end;              // +0x20
};

int __fastcall SzoResizeCmp(Tuple *, Tuple *);
int __fastcall SzoInstrHiZero(Tuple *);
int __fastcall SzoInstrHiSignExtensionOfLo16(Tuple *);
int __fastcall SzoInstrHiSignExtensionOfLo8(Tuple *);
int __fastcall SzoUnnecessaryConvert(Tuple *);
void __fastcall SzoSetHiZero(Tuple *, int);
void __fastcall SzoRemoveOp(Tuple *);
void __fastcall SmdDoI64MulPeep(Tuple *);

int __fastcall SzoHiZero(tagBLOCK *b)
{
    int changed = 0;
    Tuple *end = b->end;
    Tuple *t = b->first->next;
    Tuple *nxt;

    while (t != end) {
        Tuple *src;
        Tuple *dst;
        int typechecks = 1;
        int skip = 0;

        nxt = t->next;
        switch (t->kind) {
        case 0xe:                                  // TK_CALL: only calls with a result
            if (t->dst == 0)
                skip = 1;
            break;
        case 0xf:                                  // TK_QUESTION
            break;
        case 0x10:                                 // TK_BRANCH
            if (t->flags & 8)
                skip = 1;
            typechecks = 0;
            break;
        default:
            skip = 1;
            break;
        }
        if (!skip && typechecks) {
            if ((t->f10 & 0x7000) == 0x5000) {
                skip = 1;
            } else {
                if (t->opcode == 0x2a7 && (t->f10 & 0xfff) == 8)
                    SmdDoI64MulPeep(t);
                if ((t->f10 & 0xfff) > 4) {
                    skip = 1;
                } else {
                    src = t->src;
                    if (src != 0 && ((src->f10 & 0xfff) > 4 || (src->f10 & 0x7000) == 0x5000))
                        skip = 1;
                }
            }
        }
        if (!skip && (t->kind == 0x10 || t->kind == 0xf)) {
            Tuple *cond;
            if (t->kind == 0x10) {
                if (!(t->f10 & 0x1000))
                    skip = 1;
                else
                    cond = t->src->next;
            } else {
                cond = t->src;
            }
            if (!skip && cond != 0) {
                if (SzoResizeCmp(t, cond))
                    changed = 1;
                skip = 1;
            }
        }
        if (!skip) {
            int op = t->opcode;

            dst = t->dst;
            src = t->src;
            if (op == 0x28d) {
                // memory-to-temporary assign of a narrow value into a memory-class symbol
            }
            if (dst != 0 && (dst->f10 & 0xfff) != 0) {
                SzoSetHiZero(t, SzoInstrHiZero(t));
                if (SzoInstrHiSignExtensionOfLo16(t))
                    dst->f1c |= 1;
                if (SzoInstrHiSignExtensionOfLo8(t))
                    dst->f1c |= 2;
            }
            if (t->opcode == 0x291 && SzoUnnecessaryConvert(t)) {
                SzoRemoveOp(t);
                changed = 1;
            }
        }
        t = nxt;
    }
    return changed;
}
