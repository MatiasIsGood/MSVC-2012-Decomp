// @ 0x10107420 open 10% partial: only the entry guards (PogoMasterFlag, sym, Ltcg, WpaEntryMightBeTrackable, MscCanReorderParams, param counts, flags2) are decoded; the constant-parameter table walk is not written yet
// build: ltcg
// WpaCollectCallConstParamInfo: at a call, collects which parameters are
// constant into the callee's table.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *prev;                    // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { unsigned field_24; void *sym; };
    __int64 ival;                   // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagSYMBOL {
    char field_0[0x58];
    void *cg;                       // 0x58
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;                 // 0xe4
    unsigned flags2;                // 0xe8
};

extern int PogoMasterFlag;
extern int Ltcg;

int __fastcall WpaEntryMightBeTrackable(tagSYMBOL *);
int __fastcall MscCanReorderParams(void);
int __fastcall MscNumActualParameters(Tuple *);
int __fastcall MscNumFormalParameters(tagSYMBOL *);
void *__fastcall WpaEntryConstParamInfo(tagSYMBOL *);

void __fastcall WpaCollectCallConstParamInfo(tagFUNC *f, Tuple *call, tagSYMBOL *sym)
{
    Tuple *tg;
    void *cg;
    int nformal, nact;

    if (PogoMasterFlag == 1)
        return;
    if (sym == 0)
        return;
    if (Ltcg == 0)
        return;
    if (WpaEntryMightBeTrackable(sym) == 0)
        return;
    if (MscCanReorderParams() == 0)
        return;
    nact = MscNumActualParameters(call);
    nformal = MscNumFormalParameters(sym);
    cg = sym->cg;
    if (nact != nformal) {
        if (cg != 0)
            *(void **)cg = 0;                        // the constant-parameter table slot
        return;
    }
    if (f->flags2 & 0x800000) {
        if (cg != 0)
            *(void **)cg = 0;
        return;
    }
    if (WpaEntryConstParamInfo(sym) == 0)
        return;
    tg = call->src->next;
    (void)tg;
}
