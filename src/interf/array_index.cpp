// Associate a small array index with an equivalent reaching definition set.
struct tagBV;
struct tagBLOCK;
struct IndexInfo {
    char pad_0[0x24];
    unsigned char index;
};
struct tagSYM {
    char pad_0[0x18];
    IndexInfo *info;
};
struct tagPASRDLIST {
    tagPASRDLIST *next;
    unsigned char index;
};

extern __declspec(thread) tagPASRDLIST **tls_ec78;
int __fastcall GetUserVars(tagSYM *, tagBV *, tagSYM **, tagBV **, int *);
unsigned long __fastcall SbvCount(tagBV *);
int __fastcall ItfSameValue(tagPASRDLIST *, tagBLOCK *, tagBV *, int);
tagPASRDLIST *__fastcall NewIndexDefsPair(unsigned, tagBV *, tagBLOCK *, tagPASRDLIST *, int);
void __fastcall SbvFree(tagBV *);

// @ 0x10180d60 open 84% layout: existing-value and capacity branches, definition-set spills
void __fastcall ComputeArrayIndexValue(tagSYM *sym, unsigned pas, tagBV *bv, tagBLOCK *block)
{
    tagBV *defs = 0;
    tagSYM *var;
    if (GetUserVars(sym, bv, &var, &defs, 0) <= 0) {
        sym->info->index = 0;
        if (defs)
            SbvFree(defs);
        return;
    }
    unsigned char index = 1;
    int multiple = SbvCount(defs) > 1;
    tagPASRDLIST *entry;
    for (entry = tls_ec78[pas]; entry; entry = entry->next) {
        if (ItfSameValue(entry, block, defs, multiple))
            break;
        ++index;
    }
    if (entry) {
        index = entry->index;
        SbvFree(defs);
    } else if (index < 255) {
        tls_ec78[pas] = NewIndexDefsPair(index, defs, block, tls_ec78[pas], 0);
    } else {
        index = 0;
    }
    sym->info->index = index;
}
