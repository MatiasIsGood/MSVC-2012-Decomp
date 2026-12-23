// Prepares a function for the memory-reference alignment analysis (wpatd.obj).

struct tagBLOCK;
struct tagMOD;
struct tagFLOWGRAPH;
struct tagFUNC {
    void *field_0;         // 0x00
    int field_4;           // 0x04
    tagFLOWGRAPH *graph;   // 0x08
};

class Tuple {
public:
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    int opcode;             // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    unsigned char field_e;  // 0x0e
    unsigned char condition;// 0x0f
    unsigned type;          // 0x10
    unsigned field_14;      // 0x14
    Tuple *prev;            // 0x18
    int field_1c;           // 0x1c
    int field_20;           // 0x20
    int field_24;           // 0x24
    int field_28;           // 0x28
    Tuple *field_2c;        // 0x2c
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;          // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;        // 0x00
};

struct ThreadState {
    char field_0[0x850];
    tagMOD *module;         // 0x850
    char field_854[0xd4a0];
    int globalOpt;          // 0xdcf4
    char field_dcf8[0x113e4];
    int paramCount;         // 0x114dc
    char field_114e0[0x84];
    char *alignInfo;        // 0x11564
    char field_11568[0xe8c];
    int field_123f4;        // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

struct tagMOD {
    char field_0[0x398];
    unsigned flags;         // 0x398
};

struct AccessControlled {
    int value;
};
extern AccessControlled FWvmSafe;
extern AccessControlled PogoMasterFlag;
extern const unsigned char RegAttrib[];
extern int NoCodeGenPass;

void *getmem(int, unsigned);
void *memset(void *, int, unsigned);
int WpaEntryMemRefAlignParamInfo(void *);
int WpaWpaParamHasKnownMemRefAlign(int, int, char *);
int WpaCodeGenParamHasKnownMemRefAlign(int, int, char *);

// @ 0x1007b060 open 71% regalloc: parameter-info indexing and the align-flag stores reconstructed in one pass; several block and register choices differ
void __fastcall WpaTDPrepareFuncForMemRefAlignAnalysis(tagFUNC *f)
{
    Tuple *t;
    Tuple *param;
    int entryInfo;
    int base;

    if (tls_0.field_123f4 && !(tls_0.module->flags & 1))
        return;
    tls_0.alignInfo = (char *)getmem(0, tls_0.paramCount + 1);
    if (tls_0.globalOpt != 0 && FWvmSafe.value == 0 && PogoMasterFlag.value != 1)
        memset(tls_0.alignInfo, 0xff, tls_0.paramCount + 1);

    t = f->graph->first->marker;
    while (t && t->kind != 0x17)
        t = t->next;
    base = (f->field_4 != 0) + 1;
    entryInfo = WpaEntryMemRefAlignParamInfo(f->field_0);
    param = t->field_2c;
    if (!param)
        return;
    for (;;) {
        unsigned char kind = param->kind;
        int mask = 1 << kind;
        int idx;
        char known = 0;
        mask &= 6;
        if (!mask) {
            mask = 1 << kind;
            mask &= 0x60;
            if (!mask)
                return;
        }
        if (kind == 1) {
            if (param->field_28 && *(unsigned char *)(param->field_28 + 8) == 1 &&
                (RegAttrib[*(int *)(param->field_28 + 0x20) * 4] & 4))
                return;
        }
        idx = param->field_14 >> 2;
        if (idx) {
            if (NoCodeGenPass)
                known = (char)WpaCodeGenParamHasKnownMemRefAlign((int)param->field_24, base, &known) ? known : 0;
            else if (!WpaWpaParamHasKnownMemRefAlign(base, (int)f->field_0, &known))
                tls_0.alignInfo[idx] = known;
        }
        param = param->next;
        base++;
    }
}



