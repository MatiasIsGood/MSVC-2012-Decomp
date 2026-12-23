// @ 0x1007b220 open 88%
// wpatd.obj: the value ranges the call graph recorded for the formals, indexed by SSA name.

struct tagWPARANGEDESC;
struct tagCALLGRAPHNODE;
struct tagSYM;

struct tagWPARANGEPARAMINFO {
    unsigned char param;            // 0x00
    tagWPARANGEDESC *range;         // 0x04
};

struct tagCALLGRAPHNODE {
    char field_0[0xb2];
    unsigned char flags;            // 0xb2
};

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *cg;           // 0x58
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    int field_24;                   // 0x24
    tagSYM *reg;                    // 0x28
    Tuple *parameters;              // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *FindNext(Tuple *t, unsigned char kind);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                  // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
};

struct tagFUNC {
    tagSYMBOL *entry;               // 0x00
    Tuple *retSym;                  // 0x04
    tagFLOWGRAPH *fg;               // 0x08
};

struct FuncState {
    char field_0[0x114dc];
    int ssaDefOrdinal;              // 0x114dc
};
extern __declspec(thread) FuncState tls_0;

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[0x17];
    unsigned number;                // 0x20
};

extern tagWPARANGEDESC **g_103f9860;         // WpaSSARangeTab
extern const unsigned long RegAttrib[];
char *__fastcall getmem(unsigned pool, unsigned size);
tagWPARANGEPARAMINFO *__fastcall WpaEntryRangeParamInfo(tagSYMBOL *);
tagWPARANGEDESC *__fastcall WpaGetRangeParameterInfo(tagWPARANGEPARAMINFO *, int);

void __fastcall WpaTDPrepareFuncForRangePropAnalysis(tagFUNC *f)
{
    tagWPARANGEDESC **tab = (tagWPARANGEDESC **)getmem(0, tls_0.ssaDefOrdinal * 4 + 4);
    g_103f9860 = tab;
    tagSYMBOL *entry = f->entry;
    tagWPARANGEPARAMINFO *info = WpaEntryRangeParamInfo(entry);
    if (!info || !info->param)
        return;
    if (entry) {
        tagCALLGRAPHNODE *cg = entry->cg;
        if (cg) {
            unsigned char flags = cg->flags;
            if (flags & 3)
                return;
        }
    }
    int pos = f->retSym != 0;
    for (Tuple *formal = Tuple::FindNext(f->fg->first->marker, 0x17)->parameters; formal;
         formal = formal->next) {
        ++pos;
        unsigned char kind = formal->kind;
        if (!((1 << kind) & 0x66))
            continue;
        if (kind == 1) {
            tagSYM *reg = formal->reg;
            if (reg && reg->kind == 1 && (RegAttrib[reg->number] & 4))
                continue;
        }
        unsigned ssa = formal->field_14 >> 2;
        if (!ssa)
            continue;
        g_103f9860[ssa] = WpaGetRangeParameterInfo(info, pos);
    }
}


