// @ 0x10112300 open 82% regalloc: no 2005 reference (not in the 2005 tree by name); reconstructed from the listing - pragmas 0x595/0x597 around the block, MakeEntry/MakeExit, the frame fields copied from tls_dccc (0x28, 0xa4, bit 0 of 0x5c), MdmSetFramePointerRegs/MdmCalculateFrameInfo, the MdmInsertEntryExit + RgnMdCleanFunclets path with the volatile stack operands (MakePhysReg 3/5 and 2/5, MakeIndir 0x4fe, MakeUnary 0x13b, operandFlags |= 0x100, Volatilize), LoFinalRunAtEnd, the 0xe4 flag merge (0x1200000 / 0x4000000 / 0x800000) and the funclet scan in the cold piece (0x102df429: region->0x28 from a 0x54a tuple's sym+0x37, a new label + MakeBranch 0x103 + Unlink) - but the original is a profile build with 163 cold bytes and different registers, and the MakeIndir argument order is a guess

struct tagFUNC;
struct tagSYMBOL;
struct tagSYM {
    char field_0[0x37];
    unsigned char field_37;        // 0x37
};
class Tuple;
class TupleType { public: unsigned bits; TupleType() {} TupleType(const TupleType &o) : bits(o.bits) {} };
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char field_4[0x18];
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;           // 0x08
    char field_c[0x1c];
    int field_28;                  // 0x28
    char field_2c[0x30];
    unsigned char field_5c;        // 0x5c
    char field_5d[0x47];
    int field_a4;                  // 0xa4
    char field_a8[0x3c];
    unsigned field_e4;             // 0xe4
};
struct tagREGION {
    int field_0;                   // 0x00
    int field_4;                   // 0x04
    char field_8[4];
    int field_c;                   // 0x0c
    char field_10[0x18];
    int field_28;                  // 0x28
    char field_2c[8];
    int field_34;                  // 0x34
    int field_38;                  // 0x38
    char field_3c[0xc];
    tagFUNC *field_48;             // 0x48
};
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char field_f;         // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    unsigned operandFlags;         // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    tagSYM *sym;                   // 0x24
    union { int field_28; tagSYM *reg; };    // 0x28
    union { int field_2c; tagSYM *indirectSym; };  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    static Tuple *MakePragma(unsigned long opcode);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeEntry(tagFUNC *f);
    static Tuple *MakeExit(tagFUNC *f);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned int n, unsigned char cc);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *Volatilize(Tuple *t, int);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *Unlink(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
};
void __fastcall MdmSetFramePointerRegs(tagFUNC *);
void __fastcall MdmCalculateFrameInfo(tagFUNC *);
void __fastcall MdmInsertEntryExit(tagFUNC *);
void __fastcall RgnMdCleanFunclets(tagFUNC *);
void __fastcall LoFinalRunAtEnd(tagFUNC *);
tagSYMBOL *__fastcall newlabel();

extern TupleType g_103fa848;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct RgnState {
    char field_0[0xdcbc];
    unsigned field_dcbc;           // 0xdcbc
    char field_dcc0[0xc];
    tagFUNC *field_dccc;           // 0xdccc
    char field_dcd0[0x116b8 - 0xdcd0];
    int field_116b8;               // 0x116b8
};
extern __declspec(thread) RgnState tls_0;

// Prepare a funclet region: entry/exit pragmas and tuples, the frame registers, the volatile stack
// operands, and the region's flags.
void __fastcall RgnMdPrepFunclet(tagREGION *region, tagFUNC *func)
{
    tagFUNC *f = region->field_48;
    tls_0.field_dcbc = 0;
    Tuple *pragma = Tuple::MakePragma(0x595);
    Tuple::InsertAfter(f->graph->first->first, pragma);
    pragma = Tuple::MakePragma(0x597);
    Tuple::InsertBefore(f->graph->last->end, pragma);
    Tuple *entryInstr = Tuple::MakeEntry(f);
    Tuple::InsertAfter(f->graph->first->first, entryInstr);
    Tuple *exitInstr = Tuple::MakeExit(f);
    Tuple::InsertBefore(f->graph->last->end, exitInstr);
    f->field_28 = tls_0.field_dccc->field_28;
    f->field_a4 = tls_0.field_dccc->field_a4;
    f->field_5c ^= (tls_0.field_dccc->field_5c ^ f->field_5c) & 1;
    MdmSetFramePointerRegs(f);
    MdmCalculateFrameInfo(f);
    if (region->field_4 == 5) {
        region->field_28 = 0;
        Tuple *start = f->graph->first->first;
        Tuple *end = f->graph->last->end;
        Tuple *found = 0;
        for (Tuple *p = end->prev; p != start; p = p->prev) {
            if (p->opcode == 0x54a) {
                region->field_28 = p->src->sym->field_37;
                if (found != 0) {
                    Tuple *label = Tuple::MakeLabel(newlabel());
                    Tuple::InsertAfter(found, label);
                    Tuple::MakeBranch(0x103, 0, label, 0, 0, Tuple::InsertAfter, p);
                    Tuple::Unlink(p);
                    break;
                }
            } else if (found == 0 && (p->flags & 1) != 0) {
                found = p;
            }
        }
        return;
    }
    if (tls_0.field_116b8 == 0 && region->field_4 != 8) {
        MdmInsertEntryExit(f);
        RgnMdCleanFunclets(f);
        {
            Tuple *r = Tuple::MakePhysReg(3, g_103fa848);
            Tuple *p = Tuple::MakePhysReg(5, g_103fa848);
            Tuple *m = Tuple::MakeIndir(0x4fe, g_103fa848, 0, 0xff, r, p, 1, 0);
            Tuple *u = Tuple::MakeUnary(0x13b, g_103fa848, m, 0, 0, 0);
            u->dst->operandFlags |= 0x100;
            Tuple::Volatilize(u, 0);
        }
        if (tls_0.field_116b8 != 0) {
            Tuple *r = Tuple::MakePhysReg(2, g_103fa848);
            Tuple *p = Tuple::MakePhysReg(5, g_103fa848);
            Tuple *m = Tuple::MakeIndir(0x4fe, g_103fa848, 0, 0xff, r, p, 1, 0);
            Tuple *u = Tuple::MakeUnary(0x13b, g_103fa848, m, 0, 0, 0);
            u->dst->operandFlags |= 0x100;
            Tuple::Volatilize(u, 0);
        }
    }
    if (NoCodeGenPass.value == 0)
        LoFinalRunAtEnd(f);
    if (region->field_c != 0) {
        if (region->field_34 == region->field_38) {
            f->field_e4 |= 0x4000000;
        } else {
            f->field_e4 |= 0x4000000;
        }
    } else {
        unsigned ecx = f->field_e4;
        if ((ecx & 0x800000) == 0) {
            Tuple *p = f->graph->first->first;
            if (p != 0) {
                while (!(p->flags & 1))
                    p = p->next;
                if (p->field_2c != 0)
                    ecx |= 0x1200000;
                f->field_e4 = ecx;
            }
        }
    }
}
