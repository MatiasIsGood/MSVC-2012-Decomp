// Rewritten-def determination for the SSA alias pass.
// Tuple layout read off c2.dll 17.00.61030; matches ssa_alias/ssa.h but this file is self-contained.
struct tagSYM;

struct TupleType {
    unsigned bits;          // 0x10 in Tuple
};

enum tagMEMPOOL { MEMPOOL_14 = 0x14, MEMPOOL_17 = 0x17, MEMPOOL_18 = 0x18, MEMPOOL_1a = 0x1a };

class Tuple {
public:
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    unsigned opcode;        // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    unsigned char field_e;  // 0x0e
    unsigned char condition;// 0x0f
    TupleType type;         // 0x10
    unsigned field_14;      // 0x14
    Tuple *prev;            // 0x18
    void *block;            // 0x1c
    unsigned field_20;      // 0x20
    unsigned field_22;      // 0x22
    unsigned field_24;      // 0x24
    int field_28;           // 0x28
    unsigned field_2c;      // 0x2c
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
    unsigned field_38, field_3c, field_40, field_44;

    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    void __thiscall set_ssa_DefNo(unsigned value);
};

extern __declspec(thread) tagSYM **tls_11488;
