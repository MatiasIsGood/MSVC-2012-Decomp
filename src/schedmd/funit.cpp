// Reset the functional-unit bookkeeping before scheduling a new region.
struct FuncUnit {
    int avail;
    char rest[8];               // 0xc bytes per functional unit
};

struct SchedState {
    char pad_0[0x11c08];
    FuncUnit units[4];          // 0x11c08
    char pad_1[8];
    short unitCount;            // 0x11c40
    char pad_2[10];
    int field_11c4c;            // 0x11c4c
};

extern __declspec(thread) SchedState tls_0;

// @ 0x100e5f30 exact
void __fastcall SchmdResetFuncUnit()
{
    for (int i = 0; i < tls_0.unitCount; ++i)
        tls_0.units[i].avail = 0;
    tls_0.field_11c4c = 0;
}
