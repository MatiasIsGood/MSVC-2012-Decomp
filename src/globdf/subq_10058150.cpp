// build: /Zc:wchar_t-
// GdfUpdateGenKillForAvail from globdf.obj: effect of t on the available-expression sets.
#include "gdf.h"

struct tagSymHdr;

struct tagSYM {
    char pad_0[4];
    signed char id;                                // 0x04
    char pad_5[0x20 - 5];
    unsigned flags_20;                             // 0x20
    tagSymHdr *hsh;                                // 0x24
    char pad_24[0x2c - 0x24];
    unsigned key;                                  // 0x2c
};

struct tagSymHdr {
    char pad_0[4];
    tagSymHdr *hsh;                                // 0x04
    char pad_8[0x24 - 8];
    tagSYM *sym;                                   // 0x24
};

extern tagBV *GdfAvailGen, *GdfAvailKill, *GdfAvailAltered;
extern tagBV *HshTmps;
extern int GoptKillCnt;
extern tagBV **HshAliasIndirKillVector;
void __fastcall HshCleanupTypedKillVectors(unsigned pas, tagBV *v);
void __fastcall GdfKillExpr(tagSYM *s, int a);
void __fastcall GdfKillAssigns(tagSYM *s, int a);
void __fastcall GdfKillAliasesSym(tagSYM *s);
void __fastcall GdfGenExprSym(tagSymHdr *hsh);
void __fastcall SbvSetBitGInl(unsigned long bit, tagBV *bv);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall ICE(int code);

#define LEAF_IS_SYM(l) ((l)->kind == 3)
#define LEAF_SYM(l) ((l)->sym)
#define GF32(t, off) (*(unsigned *)((char *)(t) + (off)))
#define GF8(t, off) (*(unsigned char *)((char *)(t) + (off)))

// @ 0x10058150 open 14% regalloc: 2005 body ported with 2012 field offsets guessed (Tuple 0x1d mark, hshVar); the original inlines the Sbv helpers and the profile moved blocks
void __fastcall GdfUpdateGenKillForAvail(Tuple *t)
{
    Tuple *l, *base;
    tagSYM *dbase = 0, *sbase = 0;
    char dgen, dalt, sgen, salt;
    char ok = 1;

    if (GF8(t, 0x1d) == 0x12)
        return;
    GoptKillCnt++;
    if (t->opcode == 0x510) { // assign
        if (t->dst->kind == 0x11) { // indirect
            base = (Tuple *)t->dst->field_2c;
            if (!LEAF_IS_SYM(base) || !LEAF_SYM(base)->hsh) {
                dbase = LEAF_SYM(base);
                dgen = SbvTestBit(GdfAvailGen, dbase->key);
                dalt = SbvTestBit(GdfAvailAltered, dbase->key);
                SbvSetBitGInl(dbase->key, GdfAvailGen);
            }
        }
        if (t->src->kind == 0x11) {
            base = (Tuple *)t->src->field_2c;
            if (!LEAF_IS_SYM(base) || !LEAF_SYM(base)->hsh) {
                sbase = LEAF_SYM(base);
                sgen = SbvTestBit(GdfAvailGen, sbase->key);
                salt = SbvTestBit(GdfAvailAltered, sbase->key);
                SbvSetBitGInl(sbase->key, GdfAvailGen);
            }
        }
    }
    for (l = t->dst; l; l = l->next) {
        switch (l->kind) {
        case 2: // reg
        case 3: // sym
            if (GF8(t, 0x1d) != 1) {
                tagSYM *s = LEAF_SYM(l);
                if (!s->flags_20 || (s->flags_20 & 1) || GF8(t, 0x1d) == 0xe)
                    GdfKillExpr(s, 0);
                else
                    GdfKillAssigns(s, 0);
                if (s->id == 7 || s->id == 8 || (GF8(s, 5) & 2))
                    GdfKillAliasesSym(s);
            }
            break;
        case 0x11: { // indirect
            tagBV *v = HshAliasIndirKillVector[GF32(l, 0x2c)];
            HshCleanupTypedKillVectors(GF32(l, 0x2c), v);
            SbvOr(v, GdfAvailAltered);
            SbvOr(v, GdfAvailKill);
            SbvMinus(v, GdfAvailGen);
            SbvSetBitGInl(*(unsigned *)((char *)l + 0x24), GdfAvailGen);
            SbvClrBit(GdfAvailKill, *(unsigned *)((char *)l + 0x24));
            break;
        }
        case 0x13: { // symset
            tagBV *v = HshAliasIndirKillVector[GF32(l, 0x18)];
            HshCleanupTypedKillVectors(GF32(l, 0x18), v);
            SbvOr(v, GdfAvailAltered);
            SbvOr(v, GdfAvailKill);
            SbvMinus(v, GdfAvailGen);
            break;
        }
        case 0x12: // regset
            ICE(0x13ef);
            break;
        }
    }
    l = t->dst;
    if (l) {
        if (!LEAF_IS_SYM(l) || !LEAF_SYM(l)->hsh) {
            if (dbase) {
                ok = SbvTestBit(GdfAvailGen, dbase->key);
                if (!dgen && ok)
                    SbvClrBit(GdfAvailGen, dbase->key);
                if (!dalt && SbvTestBit(GdfAvailAltered, dbase->key))
                    SbvClrBit(GdfAvailAltered, dbase->key);
            }
        } else if (!(LEAF_SYM(l)->flags_20 & 1)) {
            GdfGenExprSym((tagSymHdr *)LEAF_SYM(l)->hsh);
        }
    }
    if (t->src && sbase) {
        char r = SbvTestBit(GdfAvailGen, sbase->key);
        if (!r)
            ok = 0;
        if (!sgen && r)
            SbvClrBit(GdfAvailGen, sbase->key);
        if (!salt && SbvTestBit(GdfAvailAltered, sbase->key))
            SbvClrBit(GdfAvailAltered, sbase->key);
    }
    if (t->opcode == 0x510 && ok && GF32(t, 0x24)) {
        tagSYM *h = (tagSYM *)GF32(t, 0x24);
        SbvSetBitGInl(h->key, GdfAvailGen);
        SbvClrBit(GdfAvailKill, h->key);
    }
    if (t->kind == 0xe || t->opcode == 0x2c1) {
        switch (t->opcode) {
        case 0x2c1: case 0x2d1: case 0x2d2: case 0x2d3: case 0x2d5: case 0x2d7: case 0x2d8:
        case 0x2e0: case 0x2e8: case 0x2e9: case 0x2eb:
            SbvOr(HshTmps, GdfAvailAltered);
            SbvOr(HshTmps, GdfAvailKill);
            SbvMinus(HshTmps, GdfAvailGen);
        }
    }
}




