// The PAS index for dereferencing a symbol, keyed by its reaching definitions.
struct tagSYMBOL;
struct tagBV;
struct tagBLOCK;
struct tagBVNODE {
    tagBVNODE *next;        // 0x00
    unsigned field_4;       // 0x04
    unsigned field_8;       // 0x08
};
struct tagSBVNEXTPOS { int field_0[4]; };
struct tagPASRDLIST {
    tagPASRDLIST *next;     // 0x00
    unsigned pas;           // 0x04
    tagBV *defs;            // 0x08
    tagBLOCK *blk;          // 0x0c
    char pad_10[4];
    unsigned flags;         // 0x14
};
struct tagPASINFO {
    char pad_0[8];
    tagPASRDLIST *pairs;    // 0x08
};
struct tagSYM {
    unsigned field_0;       // 0x00
    tagSYMBOL *fe;          // 0x04
    unsigned char kind;     // 0x08
    unsigned char flags;    // 0x09
    char pad_a[2];
    struct tagSYM *def;     // 0x0c
    char pad_10[0x24];
    struct tagSYM *next;    // 0x34
    tagPASINFO *info;       // 0x38
};
struct InterfState {
    char pad_0[0x5c8];
    tagBV *freeLists[16];          // 0x5c8
    char pad_608[0xebd8 - 0x608];
    unsigned worstPasIndex;        // 0xebd8
    char pad_ebdc[0xec40 - 0xebdc];
    unsigned nextPasIndex;         // 0xec40
    char pad_ec44[0x10];
    tagSYM *genericTmpSym;         // 0xec54
    char pad_ec58[0x98];
    tagBV *pasNodes;               // 0xecf0
};
extern __declspec(thread) InterfState tls_0;

tagBV *__fastcall SymReachingDefs(tagSYM *, tagBV *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void __fastcall SbvFreeList(tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
tagBVNODE *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
int __fastcall ItfSameValue(tagPASRDLIST *, tagBLOCK *, tagBV *, int);
tagBV *__fastcall GetCopy(tagSYM **, int);
unsigned __fastcall WpaSymIsUserRestrict(tagSYM *);
unsigned __fastcall WpaSymCanBeRestrict(tagSYM *);
unsigned __fastcall SSGetIsWpaNoRestrict(tagSYMBOL *);
char *__fastcall getmem(unsigned pool, unsigned size);
extern unsigned BIT_masks[];
extern unsigned g_100013b4[];

tagPASRDLIST *__fastcall NewIndexDefsPair(unsigned, tagBV *, tagBLOCK *, tagPASRDLIST *, int);

// A pointer parameter marked restrict by the user or the whole-program pass.
static __forceinline int ItfIsRestrict(tagSYM *s)
{
    if (WpaSymIsUserRestrict(s))
        return 1;
    if (!WpaSymCanBeRestrict(s))
        return 0;
    return !SSGetIsWpaNoRestrict(s->fe);
}

// @ 0x100d3340 open 69% inline: SymReachingDefs and the SBV create/free helpers are inlined in the original (LTCG) but called in ours, so the body is ~270 bytes short; registers and block order differ too
unsigned __fastcall GetDerefIndex(tagSYM *s, tagBV *rd, tagBV *bv, tagBLOCK *blk, int flag, int *isNew)
{
    unsigned def = -1;
    int multi = 0;
    tagSBVNEXTPOS it;
    unsigned n;
    tagPASRDLIST *p;
    unsigned pas;
    tagBV *copy;

    if (isNew)
        *isNew = 0;
    if (!rd)
        rd = SymReachingDefs(s, bv);
    for (n = SbvNextEx(rd, &it); n != -1; n = SbvNextEx(0, &it)) {
        if (def != -1) {
            multi = 1;
            break;
        }
        def = n;
    }
    if (def == -1)
        return 6;
    for (p = s->info->pairs; p; p = p->next)
        if (ItfSameValue(p, blk, rd, multi))
            break;
    if (p) {
        if (rd)
            SbvFreeList(rd);
        return p->pas;
    }
    if (multi || s == tls_0.genericTmpSym || ItfIsRestrict(s) || (copy = GetCopy((tagSYM **)&def, def)) == 0) {
        if (tls_0.nextPasIndex < 0x17b8) {
            if (isNew)
                *isNew = 1;
            pas = tls_0.nextPasIndex++;
        } else {
            pas = 1;
            tls_0.worstPasIndex = 1;
        }
    } else {
        tagSYM *from;
        unsigned last = -1;
        int multi2 = 0;
        for (n = SbvNextEx(copy, &it); n != -1; n = SbvNextEx(0, &it)) {
            if (last != -1) {
                multi2 = 1;
                break;
            }
            last = n;
        }
        if (last == -1)
            return 6;
        from = (tagSYM *)def;
        for (p = from->info->pairs; p; p = p->next)
            if (ItfSameValue(p, blk, copy, multi2))
                break;
        if (p)
            pas = p->pas;
        else {
            if (isNew)
                *isNew = 1;
            pas = tls_0.nextPasIndex++;
            copy = SbvCreateFrom(copy);
            p = NewIndexDefsPair(pas, copy, blk, from->info->pairs, flag);
            from->info->pairs = p;
        }
    }
    {
        tagPASRDLIST *head = s->info->pairs;
        p = (tagPASRDLIST *)getmem(8, 0x18);
        p->next = head;
        p->pas = pas;
        p->defs = rd;
        p->blk = blk;
        if (flag)
            p->flags |= 1;
        s->info->pairs = p;
    }
    tagBVNODE *node = SbvGetOrAddNode(tls_0.pasNodes, pas);
    node->field_4 |= BIT_masks[pas & 0x3f];
    node->field_8 |= g_100013b4[pas & 0x3f];
    return pas;
}
