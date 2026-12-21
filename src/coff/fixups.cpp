// build: /Ob1
struct C2State {
    char field_0[0x398];
    unsigned char flags;
};
extern __declspec(thread) C2State *tls_850;
struct tagSYMBOL;
unsigned long coff_fixup_helper(tagSYMBOL *, unsigned short, unsigned char);

void CoffEmitRelocation(tagSYMBOL *, unsigned long, unsigned long, unsigned short);
struct DATABUF {
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
    void CoffEmitRelocation(tagSYMBOL *, unsigned long, unsigned long, unsigned short);
};

// Both module modes use IMAGE_REL_AMD64_TOKEN in this build.
// @ 0x1011e540 exact
unsigned short coff_tokenFixupType()
{
    if (tls_850->flags & 2)
        return 0xd;
    return 0xd;
}

// @ 0x100c4060 open regalloc: the original keeps type in dx across coff_tokenFixupType; this build saves esi instead
int coff_isTokenFixup(unsigned short type)
{
    return type == coff_tokenFixupType();
}

// @ 0x100c3fc0 exact
void DATABUF::Fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type)
{
    CoffEmitRelocation(sym, offset, coff_fixup_helper(sym, type, 0), type);
}

// @ 0x100c4130 forced frame align pad
void coff_fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type)
{
    CoffEmitRelocation(sym, offset, coff_fixup_helper(sym, type, 0), type);
}

// @ 0x100c45c0 forced frame align pad
void coff_fixTokenOffset(unsigned long offset, tagSYMBOL *sym, unsigned char useCurrent)
{
    unsigned short type = coff_tokenFixupType();
    CoffEmitRelocation(sym, offset, coff_fixup_helper(sym, type, useCurrent), type);
}

// @ 0x100c4b20 exact
void coff_fixfaroffset48(unsigned long offset, tagSYMBOL *sym)
{
    if (tls_850) {
        coff_fixup(offset, sym, 0xb);     // SECREL: 32-bit section-relative offset
        coff_fixup(offset + 4, sym, 0xa); // SECTION: 16-bit section number
    } else {
        coff_fixup(offset, sym, 0xb);
        coff_fixup(offset + 4, sym, 0xa);
    }
}
