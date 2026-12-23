// @ 0x10155280 open 87%
// CgiBlockIntrin: expands a block memory intrinsic (mov/init and their wide forms).
#include "tuple.h"

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagGLOBALSTATE {
    char field_0[0x394];
    unsigned long flags_394;   // 0x394
    unsigned char flags_398;   // 0x398
};
struct tagSYMBOL {
    char field_0[4];
    const char *name;          // 0x04
};
struct ThreadState {
    char field_0[0x850];
    tagGLOBALSTATE *global;    // 0x850
    char field_854[0xdd08 - 0x854];
    int forSpeed;              // 0xdd08
    char field_dd0c[0xdd24 - 0xdd0c];
    tagSYMBOL *symbol;         // 0xdd24
};

extern const char g_1001b2b0[];
extern const char g_1001b2b8[];

extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
void MscMemCpyWarning(Tuple *, Tuple *, int);
int CgiBestBlockIntrinExpansionMethod(Tuple *, Tuple **, int);
Tuple *CgiUnrollBlockIntrin(Tuple *, Tuple **);
Tuple *CgiUnrollXMMBlockIntrin(Tuple *, Tuple **);
Tuple *CgiEmitStringInstrForBlockIntrin(Tuple *, unsigned char, Tuple **);
Tuple *CgiLoopForBlockIntrin(Tuple *, Tuple **);
Tuple *CgiBlkInitOrMovToCall(Tuple *, unsigned char, Tuple **);

Tuple *__fastcall CgiBlockIntrin(Tuple *instr, Tuple **const args, int *flag)
{
    unsigned short raw = (unsigned short)instr->field_40;
    _ReadWriteBarrier();  // Keep the unsigned load separate from the signed extension.
    MscMemCpyWarning(args[0], args[2], (short)raw);
    int idx = _tls_index;
    *flag = 0;
    _ReadWriteBarrier();
    ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[idx];
    int check = (tls->global->flags_394 & 0x40000) != 0 || (tls->global->flags_398 & 2) != 0;
    unsigned char fill = 0;
    if (instr->field_48 == 0x96) {
        if (check && memcmp(tls->symbol->name, g_1001b2b8, 7) == 0)
            check = 0;
        else
            check = 1;
    } else {
        fill = 1;
        if (check && memcmp(tls->symbol->name, g_1001b2b0, 7) == 0)
            check = 0;
        else
            check = 1;
    }
    if (instr->field_48 == 0x97 && ((unsigned char *)instr)[0x4b] != 0) {
        if (tls->forSpeed)
            check = 0;
    }
    switch (CgiBestBlockIntrinExpansionMethod(instr, args, check)) {
    case 0: return CgiUnrollBlockIntrin(instr, args);
    case 1: return CgiUnrollXMMBlockIntrin(instr, args);
    case 3: return CgiEmitStringInstrForBlockIntrin(instr, fill, args);
    case 4: *flag = 1; return CgiBlkInitOrMovToCall(instr, fill, args);
    default: return CgiLoopForBlockIntrin(instr, args);
    }
}



