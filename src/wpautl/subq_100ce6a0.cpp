// @ 0x100ce6a0 open 81% layout: profile moved 107 bytes cold; frame 0x1c vs 0x20 and the formals loop registers differ
// WpaGenRangeParamInfoUse(tagFUNC *) from wpautl.obj: for the entry and each formal
// parameter that has range info, generate the range assumes. Shape from the 2005
// source (c2/wpautl.c), helper names and offsets from the 2012 listing.
struct tagFUNC;
struct TUPLE;
struct SSR;

struct WPARANGEDESC {
    WPARANGEDESC *next;         // 0x00
    char field_4[4];            // 0x04
    unsigned char kind;         // 0x08
    char field_9[7];            // 0x09
    union { float fval; void *ssr; } low;   // 0x10
    char field_14[0xc];         // 0x14
    int low_ival;               // 0x20
    int high_ival;              // 0x24
    unsigned char cc;           // 0x28
    unsigned char flags;        // 0x29
};

struct WPARANGEPARAMINFO {
    unsigned char pos;          // 0x00
    char field_1[3];
    WPARANGEDESC *list;         // 0x04
};

struct tagFUNC {
    SSR *entry;                 // 0x00
    TUPLE *retSym;              // 0x04
    void *cg;                   // 0x08
};

extern int PogoMasterFlag;
extern unsigned char TupCCInverse[];

WPARANGEPARAMINFO *__fastcall WpaEntryRangeParamInfo(SSR *);
TUPLE *__fastcall FindNext(TUPLE *, unsigned char kind);
int __fastcall WpaWpaParamHasRange(unsigned pos, SSR *, unsigned char *idx);
void __fastcall WpaClearRangeParamInfo(unsigned char idx, WPARANGEPARAMINFO *info);
TUPLE *__fastcall MakeIntConst(void *ty, int value, TUPLE *);
TUPLE *__fastcall MakeFloatConst(void *ty, float value, TUPLE *);
TUPLE *__fastcall MakeUserVar(void *ssr);
TUPLE *__fastcall MakeUserAddr(void *ssr);
TUPLE *__fastcall WpaGenRangeAssume(TUPLE *formal, TUPLE *c, void *ty, unsigned char cc);
void __fastcall InsertAfter(TUPLE *where, TUPLE *t);

void __fastcall WpaGenRangeParamInfoUse(tagFUNC *f)
{
    SSR *e;
    WPARANGEPARAMINFO *info;
    unsigned char pos = 1;
    if (PogoMasterFlag == 1)
        return;
    e = f->entry;
    info = WpaEntryRangeParamInfo(e);
    if (info != 0 && info[0].pos != 0) {
        TUPLE *entry = FindNext(*(TUPLE **)((char *)f->cg + 0x1c), 0x17);
        TUPLE *formal;
        unsigned char idx;
        if (f->retSym == 0) {
            pos = 1;
        } else {
            if (WpaWpaParamHasRange(1, e, &idx))
                WpaClearRangeParamInfo(idx, info);
            pos = 2;
        }
        for (formal = *(TUPLE **)((char *)entry + 0x2c); formal != 0;
             formal = *(TUPLE **)((char *)formal + 4), pos++) {
            if (WpaWpaParamHasRange(pos, e, &idx)) {
                void *ty = 0;
                WPARANGEDESC *d;
                for (d = info[idx].list; d != 0; d = d->next) {
                    unsigned char cc = d->cc;
                    if (cc != 0) {
                        TUPLE *c;
                        unsigned char cc2;
                        TUPLE *a;
                        switch (d->kind) {
                        case 1:
                            c = MakeIntConst(ty,
                                (cc == 4 || cc == 6) ? d->low_ival : d->high_ival, (TUPLE *)formal);
                            break;
                        case 2:
                            c = MakeFloatConst(ty,
                                (cc == 4 || cc == 6) ? d->low.fval : d->low.fval, (TUPLE *)formal);
                            break;
                        case 5: {
                            c = MakeUserVar(d->low.ssr);
                            break;
                        }
                        default:
                            c = MakeUserAddr(d->low.ssr);
                            break;
                        }
                        cc2 = (d->flags & 1) != 0 ? d->cc : TupCCInverse[d->cc];
                        a = WpaGenRangeAssume(formal, c, ty, cc2);
                        InsertAfter(entry, a);
                    }
                }
            }
            if (pos + 1 == 0xfe)
                return;
        }
    }
}
