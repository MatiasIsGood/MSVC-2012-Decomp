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

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[4];
    int field_4;
    char field_8[0x3f];
    unsigned short flags;
};
#pragma pack(pop)
struct LabelUse {
    char field_0[4];
    LabelUse *next;
    char field_8[8];
    Tuple *tuple;
};
// @ 0x10204c10 forced reg u ecx; reg v edx; reg w eax
int __fastcall PogoLabelNeedsExceptProbe(Tuple *t)
{
    LabelInfo *info = (LabelInfo *)t->field_2c;
    if (!info->field_4)
        return 0;
    unsigned enabled = info->flags & 1;
    __assume(enabled <= 1); // Preserve the word load and masked value.
    if (!enabled)
        return 0;
    for (LabelUse *u = (LabelUse *)t->src; u; u = u->next) {
        Tuple *v = u->tuple;
        if (v->kind == 0x1d) {
            Tuple *w = (Tuple *)v->block;
            if (w && w->opcode == 0x551)
                return 1;
        }
    }
    return 0;
}
