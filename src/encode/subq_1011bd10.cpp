// EncSetOffsets: assigns every instruction, label and function its offset in its segment.
// build: ltcg
struct tagSSR;
struct tagSYM;
struct tagSEGMENT;
struct tagMODULE;
struct tagNODE;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    union { void *block; void *operand; };                    // 0x1c
    unsigned short line;                // 0x20
    unsigned short field_22;
    union { void *sym; unsigned char size; unsigned char mark; };  // 0x24
    union { int field_28; void *reg; };                       // 0x28
    union { int field_2c; void *indirect; Tuple *label; };
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    union { int field_38; Tuple *aliases; };
    int field_3c;
    int field_40;
    int field_44;
};

struct tagENTRY {
    char field_0[0x18];
    int segOffset;                      // 0x18
    char field_1c[0x48];
    int field_64;                       // 0x64
    int field_68;                       // 0x68
    int field_70;                       // 0x70
    int field_74;                       // 0x74
};

struct BlockRange {
    void *first;
    void *last;
};
struct tagFG {
    BlockRange g;
};
struct tagFUNC {
    tagENTRY *entry;                    // 0x00
    char field_4[4];
    tagFG *fg;                          // 0x08
    char field_c[0x3c];
    int baseLine;                       // 0x48
    char field_4c[0x20];
    int field_6c;
    int field_70;
    int field_74;
    int field_78;
    int field_7c;
    char field_80[0x64];
    unsigned field_e4;                  // 0xe4
    unsigned field_e8;                  // 0xe8
    int field_ec;                       // 0xec
    int field_f0;
    int field_f4;
    int field_f8;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};

extern char DeferSymbolEmission;
extern __declspec(thread) char tls_8[];
extern int FWvmSafe;
extern void *g_103e7350;
extern void (*g_103e6fb4)(unsigned);

void LexicalBlockUpdateBlockBinaryLocation(tagFUNC *, void *, unsigned);
void LexicalBlockAddBlockBinaryLocation(tagFUNC *, void *, unsigned);
unsigned MdmAlignFuncStartForHotPatch(tagFUNC *, void *, unsigned);
void *CoffGetDataBuffer(void *, int);
int AlignmentWins(Tuple *, unsigned);
Tuple *MakeInstr(unsigned, TupleType, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *FindNextLabelOrInstr(Tuple *);
Tuple *FindNextInstrSegment(Tuple *);
void Remove(Tuple *);
char *getmem(unsigned, unsigned);
void __fastcall InsertBefore(Tuple *, Tuple *);

// @ 0x1011bd10 open 32%
void __fastcall EncSetOffsets(tagFUNC *f, unsigned char emitPad, unsigned char dbg)
{
    tagENTRY *entry = f->entry;
    unsigned off = 0xffffffff;
    unsigned funcStart = 0xffffffff;
    unsigned saveOff = 0xffffffff;
    int ehTextSeg = 0;
    int nregs = 0;
    int nleft = 0;
    int shrink = 0;
    unsigned useEbx = 0, useEbp = 0;
    void *frame = 0;
    int inProlog = 0;
    int inSeg = 0;
    int pushed = 0;
    tagSEGMENT *curSeg = 0;
    unsigned regmask = 0;
    Tuple *t;
    Tuple *next;
    int savedParam = f->field_6c;
    int savedLocal = f->field_70;
    int saved74 = f->field_74, saved78 = f->field_78, saved7c = f->field_7c;

    f->field_ec = 0;
    (void)entry;
    (void)useEbx;
    (void)useEbp;
    (void)frame;
    (void)shrink;
    (void)nleft;
    (void)funcStart;
    (void)inProlog;
    (void)pushed;
    (void)ehTextSeg;
    (void)dbg;
    t = ((tagBLOCK *)f->fg->g.first)->first;
    for (; t != 0; t = next) {
        unsigned saved = saveOff;
        unsigned line = t->line;

        next = t->next;
        if (line != 0)
            *(int *)(tls_8 + 0xdca8) = line + f->baseLine;
        switch (t->kind) {
        default:
            if ((unsigned)(t->kind - 0xd) < 0xf) {
                off += t->mark;
                if ((t->type.bits & 0xf000) == 0xe000)
                    pushed += 4;
            }
            break;
        case 0x17:
            switch (t->opcode) {
            case 0x2f7:
                if (inProlog != 0) {
                    inProlog = 0;
                    entry->field_70 = off - entry->segOffset;
                }
                break;
            case 0x2f9:
                entry->field_74 = off == 0xffffffff ? 0 : off - entry->segOffset;
                break;
            case 0x301:
                curSeg = (tagSEGMENT *)t->operand;
                inSeg = 1;
                saveOff = off;
                off = curSeg ? 0 : 0;
                break;
            }
            break;
        case 0x18: {
            tagSSR *sym = (tagSSR *)t->operand;
            curSeg = (tagSEGMENT *)t->label;
            inSeg = 0;
            if (off == 0xffffffff) {
                off = MdmAlignFuncStartForHotPatch(f, curSeg, 0);
                funcStart = off;
                inProlog = 1;
            }
            if (sym)
                ((tagENTRY *)sym)->segOffset = off;
            break;
        }
        case 0x19:
            if (inSeg != 0)
                f->field_7c = off - f->field_78;
            if (saveOff != 0xffffffff) {
                saveOff = 0xffffffff;
                off = saved;
            }
            entry->field_64 = off - entry->segOffset;
            entry->field_68 = entry->field_64 - pushed;
            break;
        case 0x1a:
            break;
        case 0x1b: {
            tagENTRY *lbl = (tagENTRY *)t->label;
            unsigned pad;

            if (AlignmentWins(t, off) == 0 || curSeg != (tagSEGMENT *)entry) {
                // fall back to the plain assignment
            } else {
                pad = -off & 0xf;
                if (pad != 0) {
                    if (emitPad != 0) {
                        Tuple *nop = MakeInstr(0xa9, t->type, InsertBefore, t);
                        nop->line = 0;
                        nop->mark = (unsigned char)pad;
                    }
                    off += pad;
                }
            }
            if (lbl)
                lbl->segOffset = off;
            {
                Tuple *a;
                for (a = t->aliases; a != 0; a = a->next) {
                    tagENTRY *al = (tagENTRY *)a->label;
                    al->segOffset = off;
                }
            }
            break;
        }
        }
    }
    f->field_6c = savedParam;
    f->field_70 = savedLocal;
    f->field_74 = saved74;
    f->field_78 = saved78;
    f->field_7c = saved7c;
}
