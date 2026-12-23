// @ 0x100bf0f0 open 12%
// GdfInsertAssertion: inserts the assertion tuples that the global data-flow
// analysis asks for at one instruction, hashing them into the assertion table.

struct tagFUNC;
struct tagBLOCK;
struct tagSYM;
struct tagSYMBOL;
struct TupleType { unsigned bits; TupleType() {} TupleType(const TupleType &o) : bits(o.bits) {} };
class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    char field_14[4];
    Tuple *prev;                    // 0x18
    char field_1c[4];
    unsigned short line;            // 0x20
    unsigned short field_22;
    char field_24;
    unsigned char field_25;         // 0x25
    char field_26[0xa];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    unsigned char field_3c;         // 0x3c
    static Tuple *UseLeaf(Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};
struct tagBLOCK {
    char field_0[0xc];
    int field_c;                    // 0x0c
};
struct tagFUNC {
    char field_0[0x48];
    int field_48;                   // 0x48
};

extern const unsigned char TupCCInverse[];
unsigned long __fastcall MapOpcode(unsigned long);
Tuple *__fastcall HshEnterAssertion(unsigned, TupleType, Tuple *);
void __fastcall HshUpdateKillLists(Tuple *);
void __fastcall AppendSrcInstrMemRefRegs(Tuple *);
void __fastcall HshEnterLocal(Tuple *);
Tuple *__fastcall MakeHshBinary(unsigned, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
enum tagMEMPOOL { MEMPOOL_0 };
void *__fastcall operator new(unsigned, int, tagMEMPOOL);
extern void *SymTuple_vftable;
extern void *OpTuple_vftable;

void __fastcall GdfInsertAssertion(tagFUNC *f, Tuple *t, tagBLOCK *block)
{
    if (t->opcode == 0x58d) {
        // a label: nothing to assert on
        return;
    }
    if (block->field_c == 0)
        return;
    Tuple *leaf = t->src;
    if (((1 << leaf->kind) & 6) != 0 && leaf->field_26[0] != 0)
        return;
    unsigned opcode = 0x544;
    switch (t->type.bits & 0x1f000) {
    case 0x5000:
        opcode = 0x53f;
        break;
    default:
        break;
    }
    // Build the assertion's symbol and operator tuples.
    Tuple *sym = (Tuple *)operator new(0x2c, 0, (tagMEMPOOL)0);
    sym->kind = 2;
    sym->opcode = MapOpcode(0x4fc);
    Tuple *op = (Tuple *)operator new(0x40, 0, (tagMEMPOOL)0);
    op->kind = 0xc;
    op->flags |= 1;
    op->opcode = MapOpcode(opcode);
    op->dst = Tuple::UseLeaf(sym);
    op->src = Tuple::UseLeaf(leaf);
    AppendSrcInstrMemRefRegs(op);
    Tuple::InsertAfter(t, op);
    op->line = t->line;
    op->field_25 = 2;
}
