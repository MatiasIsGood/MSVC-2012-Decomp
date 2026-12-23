// build: ltcg
// WpaFinalizeRestrictParamInfo (wpatd.obj). The callees' bodies stand in this file because the whole-program link
// knows which registers they leave alone: entry stays in ecx and the second set in edx across all of them.
struct tagBV;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

struct tagCALLGRAPHNODE {
    char field_0[0x38];
    tagBV *restrictParams;          // 0x38
    tagBV *almostRestrictParams;    // 0x3c
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char kind;             // 0x34
    char field_35[6];
    unsigned attributes;            // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;        // 0x58
    char field_5c[0x4e];
    tagSYMBOL *original;            // 0xaa
    unsigned flags_ae;              // 0xae
};
#pragma pack(pop)
void SbvAnd(tagBV *dst, tagBV *src);

// As in wpautl/entries.cpp, wpautl/params.cpp, wpautl/symbols.cpp and misc/queries.cpp.
__declspec(noinline) int WpaEntryIsInWPAScope(tagSYMBOL *sym)
{
    if (!Ltcg.value || !sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    unsigned storage = (sym->attributes >> 5) & 15;
    if (storage != 5 && storage != 3)
        return 0;
    return 1;
}

__declspec(noinline) tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *sym)
{
    if (Ltcg.value && WpaEntryIsInWPAScope(sym))
        return sym->entry;
    return 0;
}

__declspec(noinline) tagBV *WpaEntryAlmostRestrictParamInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = WpaChkEntryCG(sym);
    return entry ? entry->almostRestrictParams : 0;
}

__declspec(noinline) tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 || !sym->entry)
        return 0;
    return sym->entry->restrictParams;
}

__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}

__declspec(noinline) int WpaEntryIsTrackable(tagSYMBOL *entry)
{
    if (Ltcg.value)
        return WpaEntryMightBeTrackable(entry);
    return 0;
}

__declspec(noinline) int MscCanReorderParams(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 && (sym->flags_ae & 0x400))
        sym = sym->original;
    return !(sym->flags & 0x2440);
}

// @ 0x101384e0 forced 0,5,1,2,3,4
void WpaFinalizeRestrictParamInfo(tagSYMBOL *entry)
{
    tagBV *params = WpaEntryRestrictParamInfo(entry);
    tagBV *almost = WpaEntryAlmostRestrictParamInfo(entry);
    if (almost && WpaEntryIsTrackable(entry) && MscCanReorderParams(entry) && params)
        SbvAnd(params, almost);
}
