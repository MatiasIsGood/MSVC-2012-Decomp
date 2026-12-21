struct tagMOD { tagMOD *next; unsigned id; };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> LtcgModuleCount;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) unsigned tls_854;
namespace TypeSystem {
class Builder {
public:
    void BuildTypesForModule(tagMOD *);
    void TypeAllGlobalSymbols();
    void DestroyTypes();
    static void BuildTypesIfNeeded();
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
int DoTypeOptimizations();

// @ 0x10135350 forced 0,9,11,1,2,6,3,4,5,7,8,10; shrinkwrap off
void Builder::BuildTypesIfNeeded()
{
    if (DoTypeOptimizations() && LtcgModuleCount.value <= 1750) {
        for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
            tls_854 = tls_850->id;
            if (DoTypeOptimizations())
                builder.value->BuildTypesForModule(tls_850);
        }
        if (DoTypeOptimizations())
            builder.value->TypeAllGlobalSymbols();
    } else {
        if (builder.value)
            builder.value->DestroyTypes();
    }
}
}
