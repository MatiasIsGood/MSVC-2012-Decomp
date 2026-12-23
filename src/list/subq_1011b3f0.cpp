// @ 0x1011b3f0 open 25%
struct tagFUNC;
struct tagTuple;
struct tagBlock;
struct tagSSR;

extern void LiDumpFuncOpts();
extern void LiMdFuncInit();
extern void LiInitLineNumberList(tagFUNC *);
extern void FgBuildFlowGraphMinimal(tagFUNC *);
extern void FgMergeBlock(tagFUNC *, tagBlock *, tagBlock *);
extern void FgNumberBlocksHelper(void *fg, tagSSR *entry, int one);
extern void FgFreeExistingGraph(tagFUNC *);
extern unsigned long LinVirtualToPhysicalExtended(unsigned long line, void *file, void **hash);
extern int LiFSetNewFile();
extern void LiPrintBlock(tagBlock *, int);
extern tagTuple *LiPrintInstr(tagTuple *, long *codePos);
extern void LiPrintLineNum(unsigned long);
extern void LiPrintAssocSrcLines(unsigned long, unsigned long);
extern void LiPrintLabel(tagFUNC *, tagTuple *, long *, int *);
extern void LiPrintSegEnd();
extern void LiPrint(const char *, ...);
extern void LiStartComment();
extern void LiPrintFeSym(void *);
extern void LiPrintBeSym(void *);
extern void WvmMdFuncBegin(tagFUNC *);
extern void LiMdFuncBegin(tagFUNC *);
extern void PogoGetProfileCount(void *, void *, void *);
extern void freemem(void *);
extern tagTuple *FindNextLabelOrInstrBB(tagTuple *);

extern __declspec(thread) char tls_0[];

struct tagTuple {
    char pad_0[4];
    tagTuple *next;      // +4
    int opcode;          // +8
    unsigned char kind;  // +0xc
    unsigned char flags; // +0xd
    char pad_e[0xe];
    void *field_1c;      // +0x1c
    unsigned short line; // +0x20
    char pad_22[2];
    void *field_24;      // +0x24
    void *field_28;      // +0x28
    char pad_2c[8];
    tagTuple *dst;       // +0x34
};

struct tagBlock {
    char pad_0[4];
    tagBlock *next;      // +4
    char pad_8[0x14];
    tagTuple *first;     // +0x1c
    tagTuple *end;       // +0x20
};

struct tagFUNC {
    char pad_0[8];
    tagBlock *firstBlock;  // +8
    char pad_c[0x68];
    void *field_74;        // +0x74
    void *field_78;        // +0x78
    void *field_7c;        // +0x7c
    char pad_80[0x28];
    unsigned field_a8;     // +0xa8
    char pad_ac[0x38];
    unsigned field_e4;     // +0xe4
};

struct tagSSR {
    char pad_0[0x18];
    unsigned attr;         // +0x18
};

struct tagModule {
    char pad_0[0x394];
    unsigned flags_394;    // +0x394
};

struct TlsState {
    char pad_0[0x850];
    tagModule *module;     // +0x850
};

// A tuple list node with the fields the graph code reads.
struct GNode {
    char pad_0[4];
    GNode *prev;           // +4
    char pad_8[0x10];
    GNode *next;           // +0x18
};

void LiListFunction(tagFUNC *f)
{
    if (!(((tagModule *)((TlsState *)tls_0)->module)->flags_394 & 1))
        return;
    LiDumpFuncOpts();
    LiMdFuncInit();
    if (((tagModule *)((TlsState *)tls_0)->module)->flags_394 & 0x10)
        LiInitLineNumberList(f);
    if (((tagModule *)((TlsState *)tls_0)->module)->flags_394 & 0x20) {
        FgBuildFlowGraphMinimal(f);
        for (tagBlock *b = (tagBlock *)f->firstBlock; b; b = b->next) {
            if (!b->next)
                break;
            if (b->next->first->kind != 0x18) {
                FgMergeBlock(f, b, b->next);
                b = b->next;
            }
        }
        FgNumberBlocksHelper(f->firstBlock, (tagSSR *)f->firstBlock, 1);
    }
    long codePos = -1;
    unsigned long fileLine = 0;
    for (tagTuple *t = (tagTuple *)f->firstBlock->first; t; t = t->next) {
        if (t->flags & 1) {
            if (t->line != 0) {
                void *hash;
                unsigned long line =
                    LinVirtualToPhysicalExtended(t->line + f->field_a8, 0, &hash);
                if (LiFSetNewFile())
                    fileLine = 0;
                if (fileLine != line) {
                    fileLine = line;
                    LiPrintLineNum(line);
                }
            }
            t = LiPrintInstr(t, &codePos);
            continue;
        }
        switch (t->kind) {
        case 0x19: {
            tagBlock *b = (tagBlock *)t->field_28;
            if (b->end > 0)
                LiPrintBlock(b, 0);
            break;
        }
        case 0x16:
            LiPrintSegEnd();
            break;
        case 0x17:
        case 0x1a:
        case 0x1b:
            LiPrintLabel(f, t, &codePos, 0);
            break;
        }
    }
}
