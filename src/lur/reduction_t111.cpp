// Recording a reduction a loop unroller found (lur.obj).
#include "lur.h"

struct Reduction {
    Tuple *c;                                  // 0
    Tuple *a;                                  // 4
    Tuple *b;                                  // 8
    Reduction *next;                           // 0xc
};

struct LurState {
    char pad_0[0x58];
    Reduction *reductions;                     // 0x58
};

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x101b09d0 forced 0,2,1; shrinkwrap off; reg lur ebx; reg a edi; reg b esi
void __fastcall LurPushReduction(Tuple *a, Tuple *b, Tuple *c, tagLOOP *loop)
{
    LurState *lur = (LurState *)loop->lur;
    Reduction *r = (Reduction *)getmem(0x16, sizeof(Reduction));
    r->next = 0;
    r->b = b;
    r->a = a;
    r->c = c;
    Reduction *old = lur->reductions;
    lur->reductions = r;
    if (old)
        r->next = old;
}
