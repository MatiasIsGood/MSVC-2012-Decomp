// Updates the kill vectors of a symbol's expression entries.

struct tagSYM;

struct tagExprEntry {
    char field_0[0xc];
    void *field_c;            // 0x0c
};

struct tagExprSet {
    char field_0[0x48];
    void *field_48;           // 0x48
};

// @ 0x10138eb0 open 0% partial: only the entry field loads are sketched; the 2661-byte kill-vector update is not reconstructed 0%
void __fastcall HshUpdateKillVectors(tagSYM *sym)
{
    tagExprEntry *entry = *(tagExprEntry **)((char *)sym + 0x40);

    if (entry != 0) {
        void *expr = entry->field_c;
        void *set = *(void **)((char *)sym + 0x48);

        (void)expr;
        (void)set;
    }
}
