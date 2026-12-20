#include <stdio.h>
#include "fleet/pogo_s021.h"

// Finish a module's profile processing.
// @ 0x10205600 forced shrinkwrap off
void __fastcall PogoModuleDone(int finish)
{
    volatile int *flagp = (volatile int *)&PogoMasterFlag.value;
    int flag = *flagp;
    if (flag == 1 && !finish) {
        PogoCgWriteCallGraph();
        flag = *flagp;
    }
    if (flag == 2 && finish)
        PogoDbCloseFunction();
    if (PogoLogFile.value) {
        void *f = PogoLogFile.value;
        fclose((FILE *)f);
    }
    PogoCloseDatabase();
}

// Allocate and fill in the profile data for a switch case.
struct CaseAnnotation {
    __int64 a;
    __int64 b;
    __int64 c;
};

// @ 0x10201ca0 exact
void __fastcall PogoAnnotateCase(Tuple *t, __int64 a, __int64 b, __int64 c)
{
    CaseAnnotation *ann = (CaseAnnotation *)*(int *)((char *)t + 0x20);
    if (!ann) {
        ann = (CaseAnnotation *)getmem(0, 0x20);
        *(int *)((char *)t + 0x20) = (int)ann;
    }
    ann->a = a;
    ann->b = b;
    ann->c = c;
}

// @ 0x10204c10 open frame: the original uses a push ebp/leave frame and a movzx word test, the build narrows it to a byte test
int __fastcall PogoLabelNeedsExceptProbe(Tuple *t)
{
    Tuple *info = *(Tuple **)&t->field_2c;
    if (*(int *)((char *)info + 4) == 0 ||
        !((*(unsigned short *)((char *)info + 0x47)) & 1))
        return 0;
    for (Tuple *u = t->src; u; u = u->next) {
        Tuple *v = *(Tuple **)&u->type;
        if (*(unsigned char *)((char *)v + 0xc) == 0x1d) {
            Tuple *w = *(Tuple **)((char *)v + 0x1c);
            if (w && *(int *)((char *)w + 8) == 0x551)
                return 1;
        }
    }
    return 0;
}
