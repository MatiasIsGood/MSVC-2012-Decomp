// Filling the reference/instruction opcode tables from the metadata table.
struct RefOpcodeEntry {
    int opcode;
    unsigned char ref[3];
    unsigned char std[3];
    unsigned char pad[2];
};
struct tagENCODEW {
    unsigned char b[3];
};
extern const RefOpcodeEntry g_10004410[];
extern tagENCODEW WvmInstrEncodeRef[];
extern tagENCODEW WvmInstrEncodeStd[];

// @ 0x10197490 forced order 0 3 < 2
void __fastcall WvmSetReferenceOpcodes()
{
    const RefOpcodeEntry *p = g_10004410;
    int i = 0x126;
    do {
        int index = p->opcode - 0x5bb;
        WvmInstrEncodeRef[index].b[0] = p->ref[0];
        WvmInstrEncodeRef[index].b[1] = p->ref[1];
        WvmInstrEncodeRef[index].b[2] = p->ref[2];
        WvmInstrEncodeStd[index].b[0] = p->std[0];
        WvmInstrEncodeStd[index].b[1] = p->std[1];
        WvmInstrEncodeStd[index].b[2] = p->std[2];
        ++p;
    } while (--i);
}
