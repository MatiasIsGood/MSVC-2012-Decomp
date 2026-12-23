// GdfUpdateDeadKillForAliasedSyms: recompute the dead/kill vectors for aliased symbols.
// build: ltcg
struct tagSYM;
struct PASNODE;

struct SBV {
    SBV *next;                          // 0x00
    SBV *field_4;
    unsigned field_8;
    SBV *field_c;
};
struct SBVITER {
    SBV *sbv;                           // 0x00
    unsigned index;                     // 0x04
    unsigned word;                      // 0x08
    unsigned bits;                      // 0x0c
};
struct tagSYM {
    char field_0[4];
    int key;                            // 0x04
    char field_8[4];
    char field_c[0xc];
    tagSYM *equivNext;                  // 0x18
    void *ssr;                          // 0x1c
};
struct PASNODE {
    PASNODE *next;
    tagSYM *sym;
};

extern __declspec(thread) char tls_8[];
extern SBV *PasAliasedSyms;
extern PASNODE **PASLists;
extern SBV **HshAliasSymDeadKillVector;

SBV *BvAllocPbv(int);
unsigned SbvNextEx(SBV *, SBVITER *);
void SbvFreeList(SBV *);
void SbvSetBit(SBV *, unsigned);
void SbvOr(SBV *, SBV *);
tagSYM *GdfSymKeyToSym(unsigned);

// @ 0x1014c640 open 13%
void __fastcall GdfUpdateDeadKillForAliasedSyms(void)
{
    char *state = tls_8;
    __assume(state != 0);
    SBV *v = BvAllocPbv(9);
    SBVITER it;
    unsigned k;

    v->field_4 = (SBV *)9;
    for (k = SbvNextEx(*(SBV **)(state + 0xec14), &it); k != (unsigned)-1;
         k = SbvNextEx(*(SBV **)(state + 0xec14), &it)) {
        tagSYM *s = GdfSymKeyToSym(k);
        SbvFreeList(v);
        for (tagSYM *m = s; m; m = m->equivNext)
            SbvSetBit(v, m->key);
        for (PASNODE *pn = PASLists[*(int *)((char *)s->ssr + 0x5f)]; pn; pn = pn->next)
            if (HshAliasSymDeadKillVector[pn->sym->key])
                SbvOr(v, HshAliasSymDeadKillVector[pn->sym->key]);
    }
    SbvFreeList(v);
}
