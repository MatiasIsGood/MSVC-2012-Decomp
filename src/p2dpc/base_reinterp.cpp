#include "fleet/p2dpc_s016.h"

extern char g_1003d9bc[];
extern char g_1003d9c4[];
extern char g_1003d9cc[];
extern char g_1003d9d4[];

// @ 0x1022d470 forced 0,3,5,7,6,4,1,2,8; headmerge L4#1 off
void DPCCodeEmitter::GenBaseTypeReinterpreter(BASE_TYPE_ID_TYPE type)
{
    if (type == 0)
        text.Append(g_1003d9c4);
    else if (type == 1)
        text.Append(g_1003d9bc);
    else {
        TextBuffer *out = &text;
        __assume(out != 0);
        if ((unsigned)type <= 4)
            out->Append(g_1003d9cc);
        else
            out->Append(g_1003d9d4);
    }
}
