// gz: RtcReallocateLocal - a local that can be reached through a pointer gets
// its frame descriptor entry.
// build: ltcg
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    void *field_4;                  // 0x04
    char field_8[0x10];
    long offset, size;
    unsigned flags, field_24, hash;
    char field_2c[8];
    unsigned char kind;             // 0x34
    char field_35[6];
    unsigned baseType;              // 0x3b
    char field_3f;
    unsigned char alignment, field_41, flags42;
};
struct tagSYM {
    unsigned type;                  // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind, flags, field_a, field_b;
    tagSYM *equiv;                  // 0x0c
    char field_10[0x14];
    long size;
};
struct RTCFRAMEDESC {
    tagSYMBOL *symbol;
    void *name;
    int isAlloca;                   // 0x08
    RTCFRAMEDESC *next;
};
struct tagFUNC {
    char field_0[8];
    void *graph;
    char field_c[0x3c];
    unsigned lineBase;
    long stackAlignment;
    char field_50[0xc];
    unsigned char frameFlags;       // 0x5c
};
struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
#pragma pack(pop)
struct StackState {
    // 16 bytes of the block come before the compiler's state in this build.
    char field_0[0x848];
    BeSymEntry *buckets[0x400];      // 0x858
    char field_1858[0xdccc - 0x1858];
    tagFUNC *function;              // 0xdccc
    char field_dcd0[0xe0ec - 0xdcd0];
    tagSYMBOL *allocaListHead;      // 0xe0ec
};
extern __declspec(thread) StackState tls_0;

// The whole-program link knows this leaves ecx (its argument) alone.
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    StackState *map = &tls_0;
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}
RTCFRAMEDESC *RtcFindOrCreateSymDesc(tagSYMBOL *);

static __forceinline bool needsAddress(tagSYMBOL *sym)
{
    if (sym->field_4 &&
        (!(tls_0.function->frameFlags & 1) || sym->kind != 1 || !(sym->flags42 & 0x80))) {
        if (SSGetBESym(sym)) {
            if (SSGetBESym(sym)->equiv->symbol &&
                ((SSGetBESym(sym)->flags & 2) || (SSGetBESym(sym)->type & 0x1f000) == 0x6000 ||
                 (SSGetBESym(sym)->type & 0x1f000) == 0x7000))
                return true;
        } else if ((sym->flags & 0x2000) || (sym->baseType & 0x1f) == 6) {
            return true;
        }
    }
    return false;
}

// @ 0x10047ed0 forced 0,1,2,5,6,7,13,14,8,3,4/9,10,11,12
void __fastcall RtcReallocateLocal(tagSYMBOL *s)
{
    if (s == tls_0.allocaListHead || needsAddress(s))
        RtcFindOrCreateSymDesc(s)->isAlloca = 1;
}
