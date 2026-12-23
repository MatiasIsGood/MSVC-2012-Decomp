// build: ltcg
// Marks what the instructions of an exception handler read and write as having its address taken (interf.obj).

struct tagBV;

struct SymInfo {
    unsigned char field_0[0x34];
    unsigned char storage;          // 0x34
};

struct SymBase {
    unsigned char field_0[4];
    SymInfo *symbol;                // 0x04
    unsigned char field_8[2];
    unsigned char flags;            // 0x0a
    unsigned char field_b[5];
    SymBase *outer;                 // 0x10
    unsigned char field_14[0x20 - 0x14];
    unsigned index;                 // 0x20
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char flags;            // 0x09
    unsigned char field_a[2];
    SymBase *base;                  // 0x0c
};

struct tagUSERSCOPELIST {
    void *field_0;
    tagUSERSCOPELIST *outer;        // 0x04
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08: 0x598 a scope begins, 0x599 it ends
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[0x24 - 0xe];
    tagSYM *sym;                    // 0x24
    void *locals;                   // 0x28: a scope marker's
    tagSYM *indirSym;               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

tagUSERSCOPELIST *ItfPushNestedLocals(tagUSERSCOPELIST *scopes, Tuple *scope);
int ItfSymIsInScopes(tagUSERSCOPELIST *scopes, tagSYM *sym);
void SymSetAddrTaken(tagSYM *sym);
void SbvSetBit(tagBV *bv, unsigned long bit);

// The thread's block: the compiler's state starts 8 bytes into it.
struct ThreadState {
    unsigned char field_0[0xec10];
    tagBV *field_ec10;
};
struct ThreadBlock {
    unsigned char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_block;
