// Global optimiser loop-optimiser state functions: LoptInit resets the
// per-loop state, normalises add/multiply of region constants and starts the
// scratch tuples; LoptCountedLoop turns an induction variable into a counted
// loop. The offsets and opcodes are read off the disassembly of 17.00.61030.

struct tagLOOP;
struct tagSYM;
struct tagFUNC;
struct tagBV;
class Tuple;
class TupleType;

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    void *field_4;                  // 0x04
    void *field_8;                  // 0x08
    void *field_c;                  // 0x0c
    void *field_10;                 // 0x10
    void *field_14;                 // 0x14
    void *field_18;                 // 0x18
    Tuple *firstInstr;              // 0x1c
    Tuple *lastInstr;               // 0x20
};

struct tagLOOP {
    char pad_0[0x14];
    tagBLOCK *firstBlock;           // 0x14 first block of the loop
    tagBLOCK *lastBlock;            // 0x18 last block of the loop
    char pad_1c[0xc];
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    int field_30;                   // 0x30
};

struct tagFUNC {
    char pad_0[8];
    tagBLOCK **field_8;            // 0x08
    char pad_c[0x3c];
    int field_48;                   // 0x48
};

struct tagSYM {
    char pad_0[0x20];
    unsigned field_20;              // 0x20
    char pad_24[0x38];
    void *field_5c;                 // 0x5c
    void *field_60;                 // 0x60
};

enum TyBaseType { TBT_UNKNOWN };
enum TyFEAlign { TY_ALIGN_DEFAULT };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
    friend void __fastcall LoptInit(tagLOOP *);
};

class Tuple {
public:
    void *vtable;                              // 0x00
    Tuple *next;                               // 0x04
    int opcode;                                // 0x08
    unsigned char kind;                        // 0x0c
    unsigned char flags;                       // 0x0d
    unsigned char field_e;                     // 0x0e
    unsigned char condition;                   // 0x0f
    TupleType type;                            // 0x10
    int field_14;                              // 0x14
    Tuple *prev;                               // 0x18
    void *block;                               // 0x1c
    unsigned short line;                       // 0x20
    unsigned short field_22;                   // 0x22
    union { int field_24; tagSYM *sym; };       // 0x24
    int field_28;                              // 0x28
    int field_2c;                              // 0x2c
    Tuple *src;                                // 0x30
    Tuple *dst;                                // 0x34
    char pad_38[0x24];
    void *field_5c;                            // 0x5c
    void *field_60;                            // 0x60

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void InsertBefore(Tuple *where, Tuple *t);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char a);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *FindUse(Tuple *t, Tuple **out);
};

extern __declspec(thread) unsigned char tls_dde0;
extern __declspec(thread) int tls_ddfc;
extern __declspec(thread) int tls_de00;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) tagBV *tls_dd8c;
extern __declspec(thread) int tls_1073c;

void __fastcall GoptListInit();
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char a);
void *__fastcall GoptListPush(void *list, void *item);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
Tuple *__fastcall LoptMakeLoopCountTemp(tagLOOP *loop, tagFUNC *func);
Tuple *__fastcall LoptFindIncrementAddSub(tagSYM *sym);
tagSYM *__fastcall HshEnter(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
int __fastcall LoptDeadStores(tagLOOP *loop, int flags);
void __fastcall PogoFixCBranch(Tuple *t, int kind);
void __fastcall GdfInsertAssertion(tagFUNC *func, Tuple *t);

// The second byte of Tuple::field_24 is the use kind (7, 8, 0xa, 0xb are the
// ones the loop optimiser clears here).
inline unsigned char UseKind(Tuple *t) { return *(unsigned char *)((char *)t + 0x25); }
inline void SetUseKind(Tuple *t, unsigned char v) { *(unsigned char *)((char *)t + 0x25) = v; }

void __fastcall LoptCountedLoop(tagLOOP *loop, tagFUNC *func);

// @ 0x100c0280 open 15% partial: only the tuple walk and the operand search are written; the assertion insertion after the interference check is not
void __fastcall GdfInsertAssertions(tagFUNC *func)
{
    Tuple *t = (*func->field_8)->firstInstr;
    int line = 0;
    while (t) {
        if (t->kind == 0x19)
            line = t->field_28;
        if (t->opcode == 0x53d || t->opcode == 0x58d) {
            GdfInsertAssertion(func, t);
        } else if (t->flags & 1) {
            Tuple *operand = t->src;
            int pass = 0;
            for (;;) {
                if (!operand) {
                    if (pass++)
                        break;
                    operand = t->dst;
                    if (!operand)
                        break;
                }
                if (operand->kind == 6)
                    break;
                operand = operand->next;
            }
        }
        t = t->next;
    }
}




