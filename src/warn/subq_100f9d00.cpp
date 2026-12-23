// @ 0x100f9d00 open 90% regalloc: the body is the 2005 reconstruction adapted to the 2012 listing (0x5a3/0x5a4 catch markers, TLS fields 0xdcb0/0xdcbc/0xdce0 and WrnAutoSyms at 0x11558 read with __readfsdword(0x2c), flags2 bit 0x4000, warning/und_namew/GetWarnLevel/SetUserWarningLevel/ResetUserWarningLevel path) and every call target matches; c2 keeps the loop in rotated form, homes b/f/t/inCatch in other slots, and does not sink the WrnAutoSyms load into the body as the original does; the profile's cold-block split is not reproduced
#include <intrin.h>

// Thread state fields this function writes, at the offsets the original code shows.
struct ThreadState {
    char pad_0[0xdcb0];
    int lineBase;               // 0xdcb0
    char pad_dcb4[8];
    int line;                   // 0xdcbc
    char pad_dcc0[0x20];
    int rtcUninit;              // 0xdce0
    char pad_dce4[0x3874];
    struct tagSYM **wrnAutoSyms;    // 0x11558
};
extern "C" unsigned long _tls_index;
static __forceinline ThreadState *Tls()
{
    return *(ThreadState **)((char *)__readfsdword(0x2c) + _tls_index * 4);
}

struct tagBV { void *head; };
struct tagSYMBOL;
struct tagSYM {
    char pad_0[0xa];
    unsigned char fl6;          // 0xa
    tagSYMBOL *field_c;         // 0xc: base
    struct tagSYM *equivNext;   // 0x10
    char pad_14[0x24];
    unsigned field_38;          // 0x38: index in WrnAutoSyms
};
struct tagSYMBOL {
    char pad_0[4];
    tagSYMBOL *ssr;             // 4
};
class Tuple;
struct TupleList {
    void *field_0;
    Tuple *first;               // 4
};
struct tagBLOCK {
    char pad_0[0x1c];
    TupleList *tuples;          // 0x1c
    Tuple *end;                 // 0x20
};
struct tagFUNC {
    char pad_0[0x48];
    int field_48;               // 0x48
    char pad_4c[0x9c];
    int flags2;                 // 0xe8
};
class Tuple {
public:
    void *vtable;               // 0
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;         // c
    unsigned char flags;        // d
    char pad_e[0x12];            // e..1f
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union { tagSYM *sym; unsigned char field_24b; };  // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
};

unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
int __fastcall False4700(tagFUNC *, tagBLOCK *, unsigned long);
int __fastcall ApparentlyLegalUseBeforeDef(Tuple *, Tuple *);
void __fastcall RtcUninitAddSym(tagSYM *);
unsigned short *__fastcall und_namew(tagSYMBOL *, int);
void __cdecl warning(unsigned, int, ...);
int __fastcall GetWarnLevel(int);
void __fastcall SetUserWarningLevel(short, short);
void __fastcall ResetUserWarningLevel(short, short);

// Walk a block's instructions; for each src sym still in use: when the use is not a
// false positive (False4700 / ApparentlyLegalUseBeforeDef) emit C4700 and clear the
// sym (and its chain) from both sets.
void __fastcall WalkBlockAndEmit4700(tagFUNC *f, tagBLOCK *b, tagBV *use, tagBV *bv, int x)
{
    Tuple *t;
    int inCatch = 0;
    tagSYM **tab = Tls()->wrnAutoSyms;
    for (t = b->tuples->first; t != b->end; t = t->next) {
        Tuple *l;
        if (t->opcode == 0x5a3) {
            inCatch = 1;
            continue;
        }
        if (t->opcode == 0x5a4)
            inCatch = 0;
        else if (inCatch > 0)
            continue;
        if (!(t->flags & 1) || t->field_24b == 0)
            continue;
        Tls()->line = t->line;
        if (t->line != 0)
            Tls()->lineBase = t->line + f->field_48;
        for (l = t->src; l != 0; l = l->next) {
            unsigned idx;
            if ((l->kind == 2 || l->kind == 3) && (idx = l->sym->field_38) != 0 &&
                SbvTestBit(use, idx)) {
                if (False4700(f, b, idx) || ApparentlyLegalUseBeforeDef(t, l)) {
                    SbvClrBit(use, idx);
                } else {
                    tagSYM *m;
                    if (Tls()->rtcUninit != 0) {
                        RtcUninitAddSym(tab[idx]);
                        tab = Tls()->wrnAutoSyms;
                    }
                    if ((l->sym->fl6 & 0x40) && !(f->flags2 & 0x4000)) {
                        int lvl = GetWarnLevel(0x2bc);
                        SetUserWarningLevel(0x2bc, 14);
                        warning(1, 0x2bc, und_namew(tab[idx]->field_c->ssr, 1));
                        ResetUserWarningLevel(0x2bc, (short)lvl);
                    } else {
                        warning((f->flags2 & 0x4000) ? 4 : 1, 0x2bc,
                                und_namew(tab[idx]->field_c->ssr, 1));
                    }
                    tab = Tls()->wrnAutoSyms;
                    for (m = (tagSYM *)tab[idx]->field_c; m != 0; m = m->equivNext) {
                        SbvClrBit(use, m->field_38);
                        SbvClrBit(bv, m->field_38);
                    }
                }
            }
        }
        if (use->head == 0)
            return;
    }
}


