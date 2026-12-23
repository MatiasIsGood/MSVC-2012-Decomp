// build: /O2
// Saving register-argument information into the caller's array.
extern const unsigned long RegAttrib[];

// One of the 0x64-byte slots of the register table.
struct RegTableEntry {
    unsigned char field_0[9];
    unsigned char used;
    unsigned char field_a[90];
};
extern __declspec(thread) RegTableEntry *tls_113f4;

struct tagSYM {
    unsigned char field_0[0x20];
    int field_20;
};
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int n);

// @ 0x1006cef0 exact
void __fastcall MdmRegArgInfoClear()
{
    for (unsigned i = 320; i <= 335; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            RegTableEntry *table = tls_113f4;
            table[MscGetCorrespondingXMMRegister((tagSYM *)(table + i), 1)->field_20].used &= ~0x10;
        }
    }
    for (unsigned i = 1; i <= 16; i++) {
        if ((RegAttrib[i] & 3) == 1)
            tls_113f4[i].used &= ~0x10;
    }
}

// @ 0x1006caa0 open 76% layout: profiled placement of the two rare store blocks; induction variables stay in edi/ebx
void __fastcall MdmRegArgInfoSave(unsigned long *regs)
{
    int count = 0;

    for (unsigned i = 320; i <= 335; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            RegTableEntry *table = tls_113f4;
            int reg = MscGetCorrespondingXMMRegister((tagSYM *)(table + i), 1)->field_20;
            if (table[reg].used & 0x10)
                regs[count++] = reg;
        }
    }

    for (unsigned i = 1; i <= 16; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            if (tls_113f4[i].used & 0x10)
                regs[count++] = i;
        }
    }
    regs[count] = 0;
}
