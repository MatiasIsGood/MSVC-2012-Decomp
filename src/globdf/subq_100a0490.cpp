// build: /Zc:wchar_t-
// GdfInstrLiveDead from globdf.obj: backward step over one tuple of a block.
// The 2005 body is a goto net (L_post / L_remove / L_equivlive / L_scanned) and the
// 2012 build is 8 KB with the bit-vector helpers inlined; this draft keeps the
// straight-line head only.
#include "gdf.h"

struct tagSYM2 {
    char pad_0[4];
    signed char id;                                // 0x04
    char pad_5[0x20 - 5];
    unsigned flags_20;                             // 0x20
};

unsigned char __fastcall GdfIsSymDead(tagSYM *, tagBV *);
unsigned char __fastcall GdfIsSymLive(tagSYM *, tagBV *);
extern int GoptKillCnt;
extern int GoptIgnoreIncrements;
extern int GdfEquivMemberLive;

#define GF8(t, off) (*(unsigned char *)((char *)(t) + (off)))
#define GF32(t, off) (*(unsigned *)((char *)(t) + (off)))

// @ 0x100a0490 open 1% partial: only the straight-line head is written; the 2005 body is a jump net and the 2012 body is 8 KB with the bit-vector code inlined
void __fastcall GdfInstrLiveDead(Tuple *t, tagBV *live, tagBV *dead, Tuple **nextOut)
{
    Tuple *d;
    unsigned char mark = GF8(t, 0x1d);

    if (mark == 2 || mark == 1)
        return;
    GoptKillCnt++;
    if (GoptIgnoreIncrements && mark == 3)
        return;
    d = t->dst;
    if (!d) {
        unsigned op = t->opcode;
        if (t->kind == 0x5 && (GF32(t, 0x30) != 0 || op == 0x2c6 ||
                              (op > 0x315 && op < 0x477 && op != 0x381 && op != 0x399 && op != 0x408 && op != 0x409)))
            return;
        return;
    }
    if (t->opcode == 0x510 && Tuple::CmpLeafs(d, t->src) == 0)
        return;
    GdfEquivMemberLive = 0;
    if (d->kind == 3) {
        tagSYM *s = d->sym;
        if (GdfIsSymDead(s, dead))
            return;
        if (GdfIsSymLive(s, live)) {
            GdfEquivMemberLive = 1;
            return;
        }
    }
}




