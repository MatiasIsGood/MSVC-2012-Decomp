// Emits the epilogue of a machine-mode function.

struct tagFUNC {
    char pad_0[0x28];
    int field_28;
};

// @ 0x100af9f0 open 0%
void __fastcall MdmGenEpilog(tagFUNC *f, unsigned long flags)
{
    (void)f;
    (void)flags;
}
