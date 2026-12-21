// Initialise functional units and select the architecture's scheduling callbacks.
struct tagFUNC;
struct tagGLOBALSTATE { char pad[0x398]; unsigned flags_398; };

struct FuncUnit { short first, second, busy, pad; int avail; };
struct tagDAGNODE;
struct tagOPSCHEDINFO;
typedef short (__fastcall *PickUnit)(tagDAGNODE *, tagDAGNODE **, int);

struct Scheduler {
    char pad_0[0x850];
    tagGLOBALSTATE *module;
    char pad_854[0x1140c - 0x854];
    void *table;
    char pad_11410[0x40];
    int preSched;
    char pad_11454[0x11c00 - 0x11454];
    FuncUnit units[5];
    short field_3c, field_3e, count, field_42;
    PickUnit pick;
    volatile short index; // The original reloads the processor index for every table lookup.
    int field_4c;
    char pad_11c50[0x64];
    const tagOPSCHEDINFO *opInfo;
};
extern __declspec(thread) Scheduler tls_0;

extern const short g_1001080c[], g_1000657c[], g_10009fc4[];
extern char g_10006194[], g_10021cac[];

struct Pair16 { short first, second; };
extern const Pair16 g_10016310[];
extern const tagOPSCHEDINFO OpSchedInfoK8[], OpSchedInfoAtom[];
short SchmdGetK8FuncUnit(tagDAGNODE *, tagDAGNODE **, int);
short SchAtomGetFuncUnit(tagDAGNODE *, tagDAGNODE **, int);

// @ 0x10191ec0 forced 0,2,4,5,6,7,8,10,11/1,3,9
void SchmdInitialize(tagFUNC *)
{
    tls_0.index = 0;
    if (tls_0.module->flags_398 & 0x40)
        tls_0.index = 1;
    tls_0.field_3c = g_1001080c[tls_0.index];
    tls_0.field_3e = g_1000657c[tls_0.index];
    tls_0.count = g_10009fc4[tls_0.index];
    tls_0.field_42 = 0;
    tls_0.table = tls_0.preSched ? &g_10021cac[tls_0.index * 0x12] : &g_10006194[tls_0.index * 0x12];
    for (int i = 0; i < tls_0.count; ++i) {
        tls_0.units[i].first = g_10016310[tls_0.index * 5 + i].first;
        tls_0.units[i].second = g_10016310[tls_0.index * 5 + i].second;
        tls_0.units[i].busy = 0;
        tls_0.units[i].avail = 0;
    }
    tls_0.field_4c = 0;
    if (tls_0.module->flags_398 & 0x40) {
        tls_0.opInfo = OpSchedInfoAtom;
        tls_0.pick = SchAtomGetFuncUnit;
    } else {
        tls_0.opInfo = OpSchedInfoK8;
        tls_0.pick = SchmdGetK8FuncUnit;
    }
}
