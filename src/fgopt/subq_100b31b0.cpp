// FgSimpleFoldCmps (fgopt.obj): folds a compare of two constants into its jcc - the jcc
// becomes a goto or is deleted - and drops a goto whose target is the next label.
// Shape from the 2005 reference source (c2/fgopt.c: FgSimpleFoldCmps); opcodes,
// offsets and callees from the 17.00.61030 disassembly.
// build: /Oy
class Tuple;
struct tagBLOCK;
struct tagFUNC;

#pragma pack(push, 1)
// The branch chain: t->field_30->field_4->field_24->field_18 is the compare tuple.
struct Cbr2 { char pad_18[0x18]; Tuple *field_18; };
struct Cbr1 { char pad_24[0x24]; Cbr2 *field_24; };
struct Cbr0 { char pad_4[4]; Cbr1 *field_4; };
// The target chain: t->field_30->field_24->field_37 is the branch target.
struct Tgt1 { char pad_37[0x37]; Tuple *field_37; };
struct Tgt0 { char pad_24[0x24]; Tgt1 *field_24; };
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                          // 0x00
    Tuple *next;                           // 0x04
    unsigned long opcode;                  // 0x08
    unsigned char kind;                    // 0x0c
    unsigned char flags;                   // 0x0d
    unsigned char field_e;                 // 0x0e
    unsigned char condition;               // 0x0f
    unsigned bits;                         // 0x10
    int field_14;                          // 0x14
    Tuple *prev;                           // 0x18
    void *field_1c;                        // 0x1c
    unsigned short line;                   // 0x20
    unsigned short field_22;               // 0x22
    void *field_24;                        // 0x24
    union {
        struct { int field_28; int field_2c; };
        __int64 icon_value;                // 0x28
    };
    union {
        Cbr0 *field_30;                    // 0x30
        Tgt0 *target;
        Tuple *src;
    };
    void *field_34;                        // 0x34
    int field_38;                          // 0x38
    int field_3c;                          // 0x3c
    static int __fastcall HasBranchLabel(Tuple *t);
    static void __fastcall Remove(Tuple *t, int flags = 0);
    static void __fastcall Free(Tuple *t);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall FindOrMakeAnAdjacentLabel(Tuple *t);
    static Tuple *__fastcall MakeBranch(unsigned opcode, unsigned char cc, Tuple *a, Tuple *b,
                                        Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                          // 0x1c
    Tuple *end;                            // 0x20
};
struct tagBLOCKS {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char pad_0[8];
    tagBLOCKS *blocks;                     // 0x08
    char pad_c[0x48 - 0xc];
    int baseLine;                          // 0x48
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;    // PogoFlag
extern __declspec(thread) int tls_10770;    // FPogoHasScaledInlinee
extern __declspec(thread) int tls_dcb0;     // LineNumber
extern __declspec(thread) int tls_dcbc;     // LineOffset
void __fastcall RemoveFromCondSetterList(Tuple *t, Tuple *a);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int c, unsigned short d, unsigned char e);
unsigned __fastcall MapOpcode(unsigned op);

#define K(t) ((t)->kind)
#define NEXT(t) ((t)->next)
#define PREV(t) ((t)->prev)
#define SRC(t) ((t)->src)
#define OPC(t) ((t)->opcode)
#define LINE(t) ((t)->line)
#define IS_NONLOCAL(t) ((t)->flags & 8)
#define IS_CBRANCH(t) ((t)->field_3c != 0)
#define IS_INSTR(t) ((t)->flags & 1)

// @ 0x100b31b0 open 82% layout: profile block order (hot/cold split, extra jmps) and regalloc; the and esp,-8 frame comes from an align(8) local, frame 0x1c vs 0x14
void __fastcall FgSimpleFoldCmps(tagFUNC *f)
{
    Tuple *end = f->blocks->last->end;
    Tuple *t = NEXT(f->blocks->first->first);
    Tuple *next;

    for (; t != end; t = next) {
        next = NEXT(t);
        if (K(t) != 0x11)
            continue;
        if (IS_NONLOCAL(t))
            continue;
        tls_dcbc = LINE(t);
        if (LINE(t) != 0)
            tls_dcb0 = f->baseLine + LINE(t);
        if (!IS_CBRANCH(t)) {
            unsigned long op = OPC(t);
            if (op == 0x54d ||
                (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af))
                continue;
            if (!Tuple::HasBranchLabel(t))
                continue;
            Tuple *s = t->next;
            while (s && !IS_INSTR(s) && s->kind != 0x1a)
                s = s->next;
            if (t->target->field_24->field_37 == s) {
                t->prev->next = t->next;
                t->next->prev = t->prev;
                Tuple::Free(t);
            }
            next = PREV(next);
        } else {
            Tuple *cmp = t->field_30->field_4->field_24->field_18;
            Tuple *ops = (Tuple *)cmp->src;
            if (OPC(cmp) == 0x53d && K(ops) == 7 && (unsigned char)NEXT(ops)->kind == 7 &&
                (tls_1073c != 2 || t->field_28 == 0 ||
                 (((unsigned short *)t->field_28)[0xb] & 0x1000) == 0)) {
                __declspec(align(8)) int taken = GoptIntCmpEval(ops->icon_value, NEXT(ops)->icon_value,
                                           (cmp->bits & 0x1f000) == 0x1000, cmp->bits & 0xfff,
                                           t->condition & 0x1f);
                if (tls_1073c)
                    PogoTupCondToUncondBranch(t, taken);
                RemoveFromCondSetterList(t, cmp);
                Tuple::Remove(cmp, 0);
                if (!taken) {
                    Tuple::Remove(t, 0);
                    next = PREV(next);
                } else {
                    if (tls_1073c == 2 && tls_10770) {
                        Tuple *g = Tuple::MakeBranch(0x54d, 0, Tuple::FindOrMakeAnAdjacentLabel(t),
                                                     0, 0, Tuple::InsertBefore, t);
                        g->flags &= ~8;
                    }
                    OPC(t) = MapOpcode(0x547);
                    Tuple::RemoveSrc(t, NEXT(SRC(t)));
                    t->condition &= 0xe0;
                }
            }
        }
    }
    tls_dcbc = 0;
}
