// @ 0x10155030 open 67% regalloc: the switch tuple lives in edi instead of ebx, the frame is pushes instead of sub esp, and the two jump-table variants' bookkeeping differs
// Lowers a switch tuple into jump tables (lower.obj).
struct tagSYM;
struct tagSYMBOL;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    char field_e[2];
    TupleType type;                // 0x10
    char field_14[4];
    Tuple *prev;                   // 0x18
    unsigned field_1c;             // 0x1c
    char field_20[4];
    tagSYM *sym;                   // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    char field_38[0xc];            // 0x38
    Tuple *field_44;               // 0x44
    Tuple *field_48;               // 0x48
    unsigned field_4c;             // 0x4c
    unsigned field_50;             // 0x50
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeLabel(tagSYMBOL *);
    static void ReplaceSrc(Tuple *, Tuple *, Tuple *);
};
struct tagSYM {
    char field_0[0x35];
    unsigned char field_35;       // 0x35
    char field_36[0x11];
    unsigned short field_47;      // 0x47
};
struct tagSYMBOL {
    char field_0[0x10];
    Tuple *field_10;              // 0x10
};
extern TupleType g_103fa7b8, g_103fa7c0, g_103fa7ac;
extern void *ImageBaseSsr;
Tuple *LoForceOprToType(Tuple *, TupleType);
Tuple *LoMakeTmpVarReg(TupleType);
tagSYM *SymMakeUserVar(void *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *MakeDataAddr(unsigned long, tagSYM *);
tagSYMBOL *newlabel();
int SwMdTwoLevelJumpTable(Tuple *);
void SwMdLowerSubSwitch(Tuple *);

Tuple *__fastcall LoSwitch(Tuple *t)
{
    Tuple *v = t->src;
    Tuple *tmp;
    if (v->kind != 6 && v->kind != 7)
        v = LoForceOprToType(v, g_103fa7b8);
    Tuple *save = v;
    if (!(t->field_50 & 1)) {
        tmp = LoMakeTmpVarReg(g_103fa7b8);
        Tuple *addr = MakeDataAddr(0x4fd, SymMakeUserVar(ImageBaseSsr, Tuple::InsertBefore, t));
        Tuple *x = Tuple::MakeUnary(0x13b, g_103fa7b8, tmp, addr, Tuple::InsertBefore, t);
        if (SwMdTwoLevelJumpTable(t) != 0) {
            Tuple *label = Tuple::MakeLabel(newlabel());
            t->field_48 = label;
            label->sym->field_35 = 2;
            label->sym->field_47 |= 1;
            if (save->kind != 6) {
                Tuple *r = LoMakeTmpVarReg(g_103fa7b8);
                Tuple *ind = Tuple::MakeIndir(0x4ff, g_103fa7c0, SymMakeUserVar(label->sym, Tuple::InsertBefore, t), 0, r, tmp, 0xff, 6);
                ind->field_1c = (ind->field_1c & ~0x0d) | 2;
                Tuple::MakeUnary(0x161, g_103fa7b8, r, ind, Tuple::InsertBefore, t);
                t->field_4c = 0;
                Tuple::MakeBinary(3, g_103fa7b8, tmp, r, r, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, t->src, r);
            }
        } else {
            x = Tuple::MakeUnary(0x13b, g_103fa7b8, LoMakeTmpVarReg(g_103fa7b8), v, Tuple::InsertBefore, t);
        }
    } else {
        SwMdLowerSubSwitch(t);
        Tuple *label = Tuple::MakeLabel(newlabel());
        t->field_44 = label;
        label->sym->field_35 = 2;
        label->sym->field_47 |= 1;
        if (save->kind != 6) {
            tmp = LoMakeTmpVarReg(g_103fa7b8);
            Tuple *ind = Tuple::MakeIndir(0x4ff, g_103fa7ac, SymMakeUserVar(label->sym, Tuple::InsertBefore, t), 0, tmp, save, 0xff, 6);
            Tuple::MakeUnary(0x160, g_103fa7b8, tmp, ind, Tuple::InsertBefore, t);
        }
    }
    return t;
}
