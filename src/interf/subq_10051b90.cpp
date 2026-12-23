// Flags the formal parameters of a function that go global: parameters whose
// reaching definitions flow into something global get a bit in the call-graph node.
struct tagBV {
    int head;               // 0x00
    unsigned char field_4;  // 0x04
};

struct tagSBVITER {
    int field_0[3];
};

struct SsaDefInfo {
    char field_0[8];
    tagBV *srcDefs;         // 0x08
    char field_c[8];
    unsigned goesGlobal;    // 0x14
};

struct tagSYM {
    char field_0[4];
    struct tagSYMSYM *symbol;   // 0x04
    unsigned char flags_8;
    unsigned char flags_9;      // 0x09
    char field_a[2];
    struct tagSYM *base;        // 0x0c
    char field_10[0x28];
    struct tagSYM2 *field_38;   // 0x38
};

struct tagSYMSYM {
    char field_0[0x3b];
    unsigned char typeInfo;     // 0x3b
};

struct tagSYM2 {
    char field_0[4];
    unsigned index;             // 0x04
};

struct tagTuple {
    char pad_00[4];
    tagTuple *next;             // 0x04
    char pad_08[4];
    unsigned char kind;         // 0x0c
    char pad_0d[0x17];
    tagSYM *sym;                // 0x24
    char pad_28[4];
    tagTuple *formals;          // 0x2c
};

struct tagFLOWGRAPH {
    struct tagBLOCK *first;
    struct tagBLOCK *last;
};
struct tagBLOCK {
    char pad_00[0x1c];
    tagTuple *marker;           // 0x1c
};
struct tagFUNC {
    char pad_00[4];
    tagSYM *retSym;             // 0x04
    tagFLOWGRAPH *graph;        // 0x08
};

struct ThreadState {
    char field_0[0xec20];
    struct DefTableEntry { char field_0[0x14]; int field_14; } **field_ec20;  // 0xec20
    SsaDefInfo *defInfo;        // 0xec28
    char field_ec2c[0x5c];
    tagBV *returnDefs;          // 0xec88
};
extern __declspec(thread) ThreadState tls_8;

tagBV *__fastcall BvAllocPbv(int size);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
int __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVITER *it);
int __fastcall SbvOrWithChange(tagBV *a, tagBV *b);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvCopy(tagBV *from, tagBV *to);
int __fastcall CanWriteRealValue();
void __fastcall ItfRecordParamsGoingGlobal(tagFUNC *f, tagBV *result);

// A formal parameter ItfFlagParamsGoingGlobal tracks: not address-taken, alone in its
// equivalence class, of pointer type, and with no definition in the table.
static __forceinline int ItfParamIsTracked(tagSYM *sym)
{
    if (sym->flags_9 & 2)
        return 0;
    if (sym->base->field_38 != 0)
        return 0;
    if ((sym->symbol->typeInfo & 0x1f) != 3)
        return 0;
    ThreadState *state = &tls_8;
    if (state->field_ec20[sym->field_38->index]->field_14 != 0)
        return 0;
    return 1;
}

// @ 0x10051b90 open 81%
void __fastcall ItfFlagParamsGoingGlobal(tagFUNC *f, unsigned defLo, unsigned defHi)
{
    tagTuple *entryTup;
    for (entryTup = f->graph->first->marker; entryTup->kind != 0x17; entryTup = entryTup->next)
        ;
    tagTuple *p;
    for (p = entryTup->formals; p; p = p->next)
        if (ItfParamIsTracked(p->sym))
            break;
    ThreadState *state = &tls_8;
    if (!p) {
        if (!f->retSym)
            return;
        tagBV *result = BvAllocPbv(4);
        result->head |= 1;
        ItfRecordParamsGoingGlobal(f, result);
        return;
    }
    int changed;
    do {
        changed = 0;
        for (unsigned i = defLo; i < defHi; i++)
            if (SbvTestBit(state->returnDefs, i) && state->defInfo[i].srcDefs)
                changed |= SbvOrWithChange(state->defInfo[i].srcDefs, state->returnDefs);
    } while (changed);
    tagBV *work = BvAllocPbv(9);
    work->field_4 = 9;
    for (unsigned i = defLo; i < defHi; i++) {
        if (state->defInfo[i].goesGlobal && state->defInfo[i].srcDefs) {
            tagSBVITER it;
            for (unsigned j = SbvNextEx(state->defInfo[i].srcDefs, &it); j != (unsigned)-1; j = SbvNextEx(0, &it)) {
                if (!state->defInfo[j].goesGlobal) {
                    SbvSetBit(work, j);
                    state->defInfo[j].goesGlobal = 1;
                }
            }
        }
    }
    tagBV *next = BvAllocPbv(9);
    next->field_4 = 9;
    while (work->head) {
        SbvFreeList(next);
        tagSBVITER itw;
        for (unsigned i = SbvNextEx(work, &itw); i != (unsigned)-1; i = SbvNextEx(0, &itw)) {
            if (state->defInfo[i].srcDefs) {
                tagSBVITER it;
                for (unsigned j = SbvNextEx(state->defInfo[i].srcDefs, &it); j != (unsigned)-1; j = SbvNextEx(0, &it)) {
                    if (!state->defInfo[j].goesGlobal) {
                        SbvSetBit(next, j);
                        state->defInfo[j].goesGlobal = 1;
                    }
                }
            }
        }
        SbvCopy(next, work);
    }
    SbvFree(work);
    SbvFree(next);
    tagBV *result = BvAllocPbv(5);
    result->field_4 = 5;
    unsigned bit;
    if (!f->retSym) {
        bit = 0;
    } else {
        bit = 1;
        result->head |= 1;
    }
    for (p = entryTup->formals; p; p = p->next, bit++)
        if (ItfParamIsTracked(p->sym))
            SbvSetBit(result, bit);
    if (CanWriteRealValue())
        ItfRecordParamsGoingGlobal(f, result);
}
