// build: /O2
// Check each allocatable physical register once, using its canonical XMM mapping.
struct tagSYM {
    char pad_0[0x20];
    unsigned index;
    char pad_24[0x40];
};
extern const unsigned long RegAttrib[];
struct State {
    char pad_0[0xdd08];
    int field_dd08;
    char pad_dd0c[0xf6d0 - 0xdd0c];
    int *costs;
    char pad_f6d4[0x113f4 - 0xf6d4];
    tagSYM *registers;
};
extern __declspec(thread) State tls_0;

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
void NColSpillAllocatedReg(tagSYM *);

// @ 0x1006cfa0 forced 0,1,10,11,2,3,4,5,6,8,9,7; frame align on; reg _limit$1 ecx; reg t244 edi
void NColPostspill()
{
    for (unsigned i = 1; i < 364; ++i) {
        if (!(RegAttrib[i] & 1))
            continue;
        tagSYM *reg = &tls_0.registers[i];
        if (MscGetCorrespondingXMMRegister(reg, 0) != reg)
            continue;
        int cost = tls_0.costs[i];
        if (!cost || cost == 0x7fffffff)
            continue;
        int limit = tls_0.field_dd08 ? 3 : (reg->index < 0x70 ? 10 : 12);
        if (cost < limit)
            NColSpillAllocatedReg(reg);
    }
}
