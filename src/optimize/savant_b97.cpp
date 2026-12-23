// Functions of the whole-program alias analysis and the expression optimizer (wpabu.obj, optimize.obj).

struct tagSYM;
struct tagSYMBOL;
struct TagModule;
struct initil;

// A tuple of the instruction list: a leaf (an operand) or an instruction.
class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c: 1 register, 2 temporary, 5/6 memory, 7 integer constant, 11 pas,
                                    // 0xf a return, 0x17 a parameter list
    unsigned char flags;            // +0x0d: bit 0 set for an instruction
    unsigned char field_e;
    unsigned char condition;
    unsigned type_bits;             // +0x10
    int field_14;
    Tuple *prev;                    // +0x18
    unsigned operandFlags;          // +0x1c
    unsigned short line;            // +0x20
    unsigned short field_22;
    union {
        tagSYM *sym;                // +0x24 of a leaf
        unsigned char mode;         // +0x24 of an instruction: 2 for a pure expression
    };
    tagSYM *reg;                    // +0x28
    union {
        int field_2c;
        Tuple *parameters;          // +0x2c of a parameter list: its parameters
    };
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34

    static Tuple *FindNext(Tuple *t, unsigned char kind);
};

// A symbol of the SSA form. Its base is the root of its equivalence class (itself when it stands alone).
struct tagSYM {
    int type;                       // +0x00
    tagSYMBOL *symbol;              // +0x04: the symbol of the symbol table
    int field_8;
    tagSYM *base;                   // +0x0c
    tagSYM *nextEquiv;              // +0x10: the next member of the class
    int field_14;
    Tuple *definition;              // +0x18: the single tuple that defines it, when it has one
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    TagModule *module;              // +0x08
    char field_c[0x34 - 0xc];
    unsigned char kind;             // +0x34
    char field_35[2];
    initil *init;                   // +0x37: the initializer of the symbol
};
#pragma pack(pop)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                  // +0x1c: the first tuple of the block
};

struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;                // +0x08
};

#define IS_REG(t)  ((1 << (t)->kind) & 0x6)     // kinds 1 and 2: register or temporary
#define IS_MEM(t)  ((1 << (t)->kind) & 0x60)    // kinds 5 and 6: memory through a base and an index
#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)   // kinds 1 to 11
#define HAS_DEF(t) (IS_REG(t) && (t)->sym->definition)
