// Functions of lur.obj that derive and compare induction-variable steps. Each function declares only what it
// reads; offsets are read off 17.00.61030.
#include "tuple.h"

// ---- 0x10089be0 ---------------------------------------------------------------------------------------------

// A cell of a tuple list: an element and the next cell.
struct tagCONS_CELL {
    Tuple *tuple;                   // 0
    int field_4;                    // 4
    tagCONS_CELL *next;             // 8
};

// The thread's block from offset 8 on.
struct LurTls {
    char pad_0[0xf5a7];
    unsigned char flag;             // 0xf5af of the thread's block
};
extern __declspec(thread) unsigned char tls_0[];

int __fastcall LurAdmissibleConstIvInc(Tuple *t);
__int64 __fastcall LurObtainConstIvInc(Tuple *t, Tuple **out);
Tuple *__fastcall LurNegate(Tuple *t);
