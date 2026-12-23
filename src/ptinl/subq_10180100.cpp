// Builds the call of the remainder after a function was inlined.

struct tagBV;
struct tagBLOCK;
class Tuple {
public:
    void *vtable;                                   // 0
    Tuple *next;                                    // 4
    int opcode;                                     // 8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    char pad_e[2];
    unsigned type;                                  // 0x10
    char pad_14[4];
    Tuple *prev;                                    // 0x18
    char pad_1c[8];
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char pad_38[0xc];
    int field_44;                                   // 0x44
    int field_48;                                   // 0x48
    int field_4c;                                   // 0x4c
};

struct tagFUNC {
    char pad_0[0x8];
    void *fg;                                       // 8
    char pad_c[0x28 - 0xc];
    void *retSym;                                   // 0x28
};

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;

typedef void (*CgiInsertion)(Tuple *, Tuple *);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
Tuple *__fastcall MakeCall(unsigned long, unsigned, Tuple *, Tuple *, int, CgiInsertion, Tuple *);
extern unsigned g_103fa5c4;

// @ 0x10180100 open 2% other: only the opening MakeCall block is ported from the 2005 source
void __fastcall PtInlGenCall(tagFUNC *f, tagBLOCK *nb, Tuple *call, tagBV *a, tagBV *b,
                            unsigned long pogoCount, unsigned long mask, int idx)
{
    void **tls = (void **)__readfsdword(0x2c);
    int *state = (int *)tls[tls_index];
    if (state[0x1073c / 4] == 2 && (int)pogoCount != -1) {
        // pogo: a probe tuple with the count before the block's end
        (void)g_103fa5c4;
    }
    Tuple *nc = MakeCall(call->opcode, call->type, call->src, (Tuple *)call->field_28, call->field_48,
                         InsertBefore, (Tuple *)((char *)nb + 0x20));
    (void)nc;
    (void)f;
    (void)a;
    (void)b;
    (void)mask;
    (void)idx;
}
