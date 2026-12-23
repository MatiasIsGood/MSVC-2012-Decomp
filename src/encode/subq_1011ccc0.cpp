// Writes the contents of a function's symbols into the object's symbol tables.

struct tagFUNC {
    char pad_0[0x28];
    void *symbols;                                  // 0x28
};

// @ 0x1011ccc0 open 0% other: stub with the right signature only
void __fastcall EncProcessSymbols(tagFUNC *f)
{
    (void)f;
}
