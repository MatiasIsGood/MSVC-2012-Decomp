// build: ltcg
// cgintrin.obj: lowering of the alloca intrinsic.

class TupleType {
public:
    unsigned bits;
};

struct tagSYMBOL;
struct tagSYM;

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    TupleType type;                                     // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { void *block; unsigned operandFlags; void *region; };  // 0x1c
    unsigned short line, field_22;                       // 0x20
    union { int field_24; void *sym; };                  // 0x24
    union { int field_28; void *reg; __int64 value; };   // 0x28
    union { int field_2c; void *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                        void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
    static Tuple *__fastcall MakeTmpCompare(TupleType type, Tuple *a, Tuple *b,
                                            void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b,
                                        Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
    static Tuple *__fastcall MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset,
                                    Tuple *a, Tuple *b);
    static Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
};

extern TupleType g_103fa5bc;
extern TupleType g_103fa5e8;

Tuple *__fastcall LoForceOprToType(Tuple *opr, Tuple *where, TupleType type);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall MdmGenChkstk(Tuple *a, Tuple *b);
int __fastcall MdmNeedChkstk(int low, int high);
void __fastcall CgiAllocaTouch(Tuple *instr, Tuple *base);

// @ 0x100e86c0 open 59% layout: profile block order and the whole-program frame alignment (`and esp,-8` is an LTCG link decision this standalone build does not make); the middle Make* argument interleaving is approximate
Tuple *__fastcall CgiAlloca(Tuple *t, Tuple **dest)
{
    TupleType type = g_103fa5bc;
    Tuple *forced = LoForceOprToType(*dest, t, type);
    if (forced->kind != 7) {
        Tuple *tmp = LoMakeTmpVarReg(type);
        Tuple *bin = Tuple::MakeBinary(3, type, forced, Tuple::MakeIntConst(type, 0xf), Tuple::InsertBefore, t);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(t, label);
        Tuple *cmp = Tuple::MakeTmpCompare(g_103fa5e8, bin->dst, label, Tuple::InsertBefore, t);
        Tuple::MakeBranch(0x546, 4, label, cmp->dst, cmp, Tuple::InsertAfter, cmp);
        Tuple *load = Tuple::MakeUnary(0x510, type, bin->dst, Tuple::MakeIntConst(type, 0xfffffff), Tuple::InsertBefore, label);
        Tuple *adj = Tuple::MakeBinary(0xa, type, tmp, Tuple::MakeIntConst(type, -1), Tuple::InsertBefore, load);
        Tuple *chk = MdmGenChkstk(adj, tmp);
        if (t->dst) {
            Tuple::MakeUnary(0x114, type,
                             Tuple::MakeEa(0x4fe, type, 0, 0, Tuple::MakePhysReg(5, type), 0),
                             t->dst, Tuple::InsertBefore, t);
        }
        return chk;
    }
    int low = forced->field_28;
    int high = forced->field_2c;
    int aligned = (low + 0xf) & ~0xf;
    int carry = high + ((low + 0xf) < low);
    if ((low | high) != 0 && (aligned | carry) == 0) {
        forced->field_28 = -0x10;
        forced->field_2c = -1;
        if (MdmNeedChkstk(-0x10, -1)) {
            CgiAllocaTouch(t, 0);
        } else {
            CgiAllocaTouch(t, forced);
        }
    } else
        CgiAllocaTouch(t, forced);
    return 0;
}
