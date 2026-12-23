// @ 0x101139a0 open 62%

struct tagFUNC;
struct tagWRAPRGN;
struct tagWRAPLST;
struct Handler {
    unsigned field_0;
    int kind;                // 0x04
    char field_8[0x40];
    tagFUNC *func;           // 0x48
};
struct HandlerList {
    Handler *handler;
    HandlerList *next;
};
struct RegionList {
    RegionList *next;
    tagWRAPRGN *region;
};
struct tagWRAPRGN {
    char field_0[0x14];
    tagWRAPLST *children;    // 0x14
};
struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};
struct tagFUNC {
    char field_0[0x30];
    HandlerList *handlers;   // 0x30
    char field_34[0x78];
    unsigned field_ac;       // 0xac
    char field_b0[0xc];
    RegionList *regions;     // 0xbc
};

extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_1074c;

void UWExtendProlog(tagFUNC *);
void UWSetRunningCodeSize(tagFUNC *);
void UWBuildUnwindInfo(tagFUNC *);
void UWAttachPogoSeparatedCodeChain(tagFUNC *);
int UWBuildEpilogUnwindCodes(tagFUNC *, tagWRAPRGN *);
void UWBuildEpilogUnwindInfo(tagFUNC *, tagWRAPLST *);
void UWVerifyUnwindInfo(tagFUNC *);
void UWCleanup(tagFUNC *);
void FgBuildFlowGraphMinimal();
void FgNumberBlocksHelper(void *, void *, int);
void UWHandleShrinkWrapping(tagFUNC *);

// Walks the handler chain of the call graph node, as CreateEHTables does
// (src/symbolemission/unwind.cpp). Returns the next function to process.
static __forceinline tagFUNC *NextUnwindFunc(tagFUNC *root, HandlerList **entryp)
{
    HandlerList *entry = *entryp;
    tagFUNC *func = root;
    do {
        if (func == root)
            func = 0;
        else
            entry = entry->next;
        if (tls_123f4 || !entry)
            break;
        int kind = entry->handler->kind;
        if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
            break;
    } while (true);
    *entryp = entry;
    return entry && !tls_123f4 ? entry->handler->func : 0;
}

void __fastcall UWCreateUnwindInfo(tagFUNC *root)
{
    HandlerList *entry = root->handlers;
    tagFUNC *saved = root;
    UWExtendProlog(root);
    UWSetRunningCodeSize(root);
    tagFUNC *old = tls_dccc;
    tagFUNC *func = root;
    do {
        tls_dccc = func;
        UWBuildUnwindInfo(func);
        func = NextUnwindFunc(saved, &entry);
    } while (func);

    tls_dccc = old;
    if (root->field_ac) {
        int saved1074c = tls_1074c;
        tls_1074c = 1;
        FgBuildFlowGraphMinimal();
        FgNumberBlocksHelper((void *)root->field_0, (void *)root->handlers, 1);
        UWHandleShrinkWrapping(root);
        tls_1074c = saved1074c;
    } else {
        UWAttachPogoSeparatedCodeChain(root);
    }
    for (RegionList *p = root->regions; p; p = p->next) {
        UWBuildEpilogUnwindCodes(root, p->region);
        UWBuildEpilogUnwindInfo(root, p->region->children);
    }

    old = tls_dccc;
    tls_dccc = root;
    UWVerifyUnwindInfo(root);
    UWCleanup(root);
    tls_dccc = old;
    entry = root->handlers;
    func = root;
    do {
        tls_dccc = func;
        func = NextUnwindFunc(saved, &entry);
    } while (func);
}
