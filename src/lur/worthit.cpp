// Whether the loops of a function are worth unrolling; if so, the unroller's settings are put back to their defaults
// (LurWorthIt).
// build: ltcg
struct tagLOOP;

struct tagFUNC {
    char field_0[0xc];
    tagLOOP *loops;                                 // 0x0c
};

struct ModuleState {
    char field_0[0x394];
    unsigned flags;                                 // 0x394
};

struct ThreadState {
    char field_0[0x850];
    ModuleState *module;                            // 0x850
    char field_854[0xef7c - 0x854];
    int field_ef7c;
    int field_ef80;
    int field_ef84;
    int field_ef88;
    int field_ef8c;
    int field_ef90;
    int field_ef94;
    int field_ef98;
    int field_ef9c;
    int field_efa0;
    int field_efa4;
    int field_efa8;
    int field_efac;
    int field_efb0;
    int field_efb4;
    char field_efb8[0x1073c - 0xefb8];
    int field_1073c;
};
__declspec(thread) ThreadState tls_0;

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

// The first two tests have a return each, not one test with ||: only so is esi saved behind them.
// @ 0x1009b6f0 forced counts entry=1000 fill L2=999/1 L4=998/1 L6=900/98; speed off
int __fastcall LurWorthIt(tagFUNC *func)
{
    if (State()->module->flags & 0x40000000)
        return 0;
    if (State()->field_1073c == 1)
        return 0;
    if (func->loops) {
        State()->field_ef7c = 0;
        State()->field_ef80 = 0;
        State()->field_ef84 = 0;
        State()->field_ef88 = 0;
        State()->field_efa4 = 1;
        State()->field_efac = 1;
        State()->field_ef98 = 1;
        State()->field_ef90 = 0;
        State()->field_efa0 = 0;
        State()->field_ef94 = 0;
        State()->field_efb0 = 1;
        State()->field_efa8 = 1;
        State()->field_ef8c = 0;
        State()->field_efb4 = 1;
        return 1;
    }
    return 0;
}
