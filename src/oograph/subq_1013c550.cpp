// @ 0x1013c550 open 67% frame: the original has /GS (security cookie, sub esp,0x6c) but the project builds /GS-; plus profile block order, the IMADI vtable call offsets and the ooAddTypeFull 2nd argument (scope vs imd) are only partly read
// ooBuildInheritanceGraph: enumerates the module's typerefs, typedefs and
// typespecs into the object-oriented inheritance graph (oograph.obj).
struct OOSCOPE;
struct OONODE;
struct GRAPH {
    char field_0[0x34];
    OONODE *root;                   // 0x34
};
struct OOHASH {
    char field_0[0xfa0];
    GRAPH *graph;                   // 0xfa0
};
struct tagMOD {
    char field_0[0x2f4];
    OOSCOPE *metascope;             // 0x2f4
    char field_2f8[0x328 - 0x2f8];
    OOHASH *oograph;                // 0x328
};
struct ASSEMBLY {
    char f00[0xc];
    int f0c;                        // 0x0c
    char f10[0x38];
    ASSEMBLY *next;                 // 0x48
};
struct IMDI;
struct IMDIVtbl {
    char field_0[0xc];
    int (__fastcall *closeEnum)(IMDI *, unsigned long);                                  // 0x0c
    char field_10[8];
    int (__fastcall *enumTypeDefs)(IMDI *, unsigned long *, unsigned *, int, unsigned long *);   // 0x18
    char field_1c[4];
    int (__fastcall *enumTypeRefs)(IMDI *, unsigned long *, unsigned *, int, unsigned long *);   // 0x20
    char field_24[0xa4];
    int (__fastcall *enumTypeSpecs)(IMDI *, unsigned long *, unsigned *, int, unsigned long *);  // 0xc8
};
struct IMDI {
    IMDIVtbl *vtable;               // 0x00
};
struct OOSCOPE {
    char field_0[0x18];
    IMDI *imd;                      // 0x18
};

extern ASSEMBLY *AssemblyList;
OOHASH *__fastcall ooCreateGraph();
void __fastcall ooAddTypeFull(OOHASH *, void *, unsigned long);
void __fastcall ooFixRoots(GRAPH *);
void __fastcall ooPropagateFlags(OONODE *, int, int);
void __fastcall ICE(int);
void __fastcall assert(int);
extern int g_1003abb0;

void __fastcall ooBuildInheritanceGraph(tagMOD *m)
{
    OOSCOPE *scope = m->metascope;
    IMDI *imd = scope->imd;
    ASSEMBLY *a;
    OOHASH *h;
    unsigned long henum;
    unsigned long cnt;
    unsigned toks[20];
    unsigned long i;

    for (a = AssemblyList; a != 0; a = a->next)
        a->f0c = 0;
    h = ooCreateGraph();
    m->oograph = h;
    ooAddTypeFull(h, scope, 0x2000000);
    ooAddTypeFull(h, scope, 0x2000001);

    henum = 0;
    if (imd->vtable->enumTypeRefs(imd, &henum, toks, 20, &cnt) < 0)
        ICE(0x69);
    for (;;) {
        if (cnt == 0)
            break;
        for (i = 0; i < cnt; i++)
            ooAddTypeFull(h, imd, toks[i]);
        if (imd->vtable->enumTypeRefs(imd, &henum, toks, 20, &cnt) < 0)
            ICE(0x76);
    }
    imd->vtable->closeEnum(imd, henum);

    henum = 0;
    if (imd->vtable->enumTypeDefs(imd, &henum, toks, 20, &cnt) < 0)
        ICE(0x76);
    for (;;) {
        if (cnt == 0)
            break;
        for (i = 0; i < cnt; i++)
            ooAddTypeFull(h, scope, toks[i]);
        if (imd->vtable->enumTypeDefs(imd, &henum, toks, 20, &cnt) < 0)
            ICE(0x7c);
    }
    imd->vtable->closeEnum(imd, henum);

    henum = 0;
    if (imd->vtable->enumTypeSpecs(imd, &henum, toks, 20, &cnt) < 0)
        ICE(0x83);
    for (;;) {
        if (cnt == 0)
            break;
        for (i = 0; i < cnt; i++)
            ooAddTypeFull(h, scope, toks[i]);
        if (imd->vtable->enumTypeSpecs(imd, &henum, toks, 20, &cnt) < 0)
            ICE(0x89);
    }
    imd->vtable->closeEnum(imd, henum);

    ooFixRoots(h->graph);
    ooPropagateFlags(h->graph->root, 0, 0);
}
