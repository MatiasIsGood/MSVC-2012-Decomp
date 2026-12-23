// Orders two symbols for emission.
struct tagSYMBOL {
    char field_0[8];
    unsigned field_8;       // 0x08
    char field_c[0x28];
    unsigned char storage;  // 0x34
};
class SymbolEmission {
private:
    static int __fastcall CompareSymOrderInternal(tagSYMBOL *a, tagSYMBOL *b);
};

// @ 0x1011c720 open 7%
int __fastcall SymbolEmission::CompareSymOrderInternal(tagSYMBOL *a, tagSYMBOL *b)
{
    if (a->field_8 != b->field_8)
        return a->field_8 < b->field_8 ? -1 : 1;
    if (a->storage == 9 || b->storage == 9)
        return a->storage < b->storage ? -1 : 1;
    return 0;
}
