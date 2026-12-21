struct tagMOD {
    tagMOD *next;
    void *context;
    char field_8[0x390];
    int flags;
};
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) void *tls_854;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
typedef void (__fastcall *EndCallback)();
extern AccessControlled<EndCallback, ValidateNoWorkerWrite> pdb_end, pob_end;
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void EmitGlobalSymbols(int, int);
};
void CoffProcessSections();
void CoffCloseMetaData();
void EmitResetEmitLists();
enum tagMEMPOOL { ObjectPool = 31 };
void freemem(tagMEMPOOL);

// @ 0x100f3630 forced 0,1,2,3,4,5,8,9,10,11,6,7; shrinkwrap off
void obj_end()
{
    if (!SymbolEmission::DeferSymbolEmission.value)
        CoffProcessSections();
    SymbolEmission::EmitGlobalSymbols(1, 1);
    if (!CilToObjPass.value) {
        for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
            tls_854 = tls_850->context;
            int flags = tls_850->flags;
            if ((flags & 2) || ((flags & 8) && flags >= 0))
                CoffCloseMetaData();
        }
        if (!CilToObjPass.value)
            pdb_end.value();
    }
    pob_end.value();
    EmitResetEmitLists();
    freemem(ObjectPool);
}
